#include "servermanager.h"
#include <QCoreApplication>
#include <QUrlQuery>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QDateTime>
#include <QDebug>

ServerManager::ServerManager(QObject *parent)
    : QObject(parent)
    , m_process(nullptr)
    , m_networkManager(nullptr)
    , m_healthTimer(nullptr)
    , m_statsTimer(nullptr)
    , m_tailscaleEnabled(false)
    , m_apiKey("")
    , m_tailscaleIp("")
    , m_logs("")
{
    qDebug() << "ServerManager created";
}

ServerManager::~ServerManager() {
    stopServer();
}

bool ServerManager::startServer(const QString& modelPath, int nGpuLayers, int ctxSize, int threads) {
    if (m_running) {
        emit serverError("Server is already running");
        return false;
    }

    if (modelPath.isEmpty()) {
        emit serverError("No model path specified");
        return false;
    }

    // Create process (no separate thread needed)
    m_process = new QProcess(this);

    // Connect signals
    connect(m_process, SIGNAL(finished(int, QProcess::ExitStatus)), this, SLOT(onProcessFinished(int, QProcess::ExitStatus)));
    connect(m_process, SIGNAL(errorOccurred(QProcess::ProcessError)), this, SLOT(onProcessError(QProcess::ProcessError)));
    connect(m_process, SIGNAL(readyReadStandardOutput()), this, SLOT(onReadyReadStandardOutput()));
    connect(m_process, SIGNAL(readyReadStandardError()), this, SLOT(onReadyReadStandardError()));

    // Build command
    QStringList args;
    args << "-m" << modelPath;
    args << "-ngl" << QString::number(nGpuLayers);
    args << "-c" << QString::number(ctxSize);
    args << "-t" << QString::number(threads);
    args << "--host" << "127.0.0.1";
    args << "--port" << "8080";

    if (!m_apiKey.isEmpty()) {
        args << "--api-key" << m_apiKey;
    }

    // Start process
    m_process->start("llama-server", args);

    if (!m_process->waitForStarted(5000)) {
        emit serverError("Failed to start llama-server: " + m_process->errorString());
        return false;
    }

    m_running = true;
    m_serverUrl = "http://127.0.0.1:8080";

    // Start health check timer
    m_healthTimer = new QTimer(this);
    connect(m_healthTimer, &QTimer::timeout, this, &ServerManager::checkServerHealth);
    m_healthTimer->start(5000);

    // Start stats timer
    m_statsTimer = new QTimer(this);
    connect(m_statsTimer, &QTimer::timeout, this, &ServerManager::updateStats);
    m_statsTimer->start(10000);

    // Wait for server to be ready (non-blocking)
    QTimer::singleShot(30000, this, [this]() {
        if (m_running) {
            if (!waitForServerReady(5000)) {
                emit serverError("Server failed to start within timeout");
                stopServer();
            }
        }
    });

    return true;
}

void ServerManager::stopServer() {
    if (!m_running) {
        return;
    }

    m_running = false;

    // Kill process if running
    if (m_process && m_process->state() == QProcess::Running) {
        m_process->kill();
    }

    // Stop timers
    if (m_healthTimer) {
        m_healthTimer->stop();
        m_healthTimer->deleteLater();
        m_healthTimer = nullptr;
    }

    if (m_statsTimer) {
        m_statsTimer->stop();
        m_statsTimer->deleteLater();
        m_statsTimer = nullptr;
    }

    // Wait for process to finish
    if (m_process) {
        m_process->waitForFinished(5000);
    }

    emit serverStopped();
}

bool ServerManager::isRunning() const {
    return m_running;
}

QString ServerManager::getServerUrl() const {
    return m_serverUrl;
}

QString ServerManager::getLogs() const {
    const_cast<QMutex*>(&m_logsMutex)->lock();
    QString logs = m_logs;
    const_cast<QMutex*>(&m_logsMutex)->unlock();
    return logs;
}

void ServerManager::setApiKey(const QString& key) {
    m_apiKey = key;
}

QString ServerManager::getApiKey() const {
    return m_apiKey;
}

void ServerManager::setTailscaleEnabled(bool enabled) {
    m_tailscaleEnabled = enabled;
}

void ServerManager::setTailscaleIp(const QString& ip) {
    m_tailscaleIp = ip;
}

bool ServerManager::waitForServerReady(int timeout) {
    m_networkManager = new QNetworkAccessManager(this);

    QUrl url(m_serverUrl + "/v1/models");
    QNetworkRequest request(url);

    QEventLoop loop;
    QTimer timer;
    timer.setSingleShot(true);
    timer.start(timeout);
    connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);

    auto* reply = m_networkManager->get(request);
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);

    loop.exec();

    if (reply->error() == QNetworkReply::NoError) {
        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        reply->deleteLater();
        return !doc.isNull();
    }

    reply->deleteLater();
    return false;
}

QJsonObject ServerManager::fetchStats() {
    QJsonObject stats;
    if (!m_networkManager) {
        return stats;
    }

    QUrl url(m_serverUrl + "/metrics");
    QNetworkRequest request(url);

    QEventLoop loop;
    auto* reply = m_networkManager->get(request);
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    if (reply->error() == QNetworkReply::NoError) {
        QByteArray data = reply->readAll();
        stats = QJsonDocument::fromJson(data).object();
    }

    reply->deleteLater();
    return stats;
}

void ServerManager::parseLogs(const QString& output) {
    m_logsMutex.lock();
    m_logs += output;

    // Keep only last 1000 lines
    QStringList lines = m_logs.split('\n');
    if (lines.size() > 1000) {
        m_logs = lines.mid(lines.size() - 1000).join('\n');
    }
    m_logsMutex.unlock();
}

void ServerManager::onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus) {
    Q_UNUSED(exitCode);
    Q_UNUSED(exitStatus);
    qDebug() << "Server process finished";
    m_running = false;
    emit serverStopped();
}

void ServerManager::onProcessError(QProcess::ProcessError error) {
    QString errorMsg;
    switch (error) {
        case QProcess::FailedToStart:
            errorMsg = "Failed to start server";
            break;
        case QProcess::Crashed:
            errorMsg = "Server crashed";
            break;
        case QProcess::Timedout:
            errorMsg = "Server operation timed out";
            break;
        case QProcess::WriteError:
            errorMsg = "Write error";
            break;
        case QProcess::ReadError:
            errorMsg = "Read error";
            break;
        case QProcess::UnknownError:
        default:
            errorMsg = "Unknown server error";
            break;
    }
    emit serverError(errorMsg + ": " + m_process->errorString());
}

void ServerManager::onReadyReadStandardOutput() {
    QString output = QString::fromUtf8(m_process->readAllStandardOutput());
    parseLogs(output);
    emit logsUpdated(output);
}

void ServerManager::onReadyReadStandardError() {
    QString output = QString::fromUtf8(m_process->readAllStandardError());
    parseLogs(output);
    emit logsUpdated(output);
}

void ServerManager::checkServerHealth() {
    if (!m_networkManager) {
        return;
    }

    QUrl url(m_serverUrl + "/v1/health");
    QNetworkRequest request(url);

    auto* reply = m_networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        if (reply->error() == QNetworkReply::NoError) {
            // Server is healthy
        } else {
            // Server might be down
            qDebug() << "Server health check failed:" << reply->errorString();
        }
        reply->deleteLater();
    });
}

void ServerManager::updateStats() {
    QJsonObject stats = fetchStats();
    emit statsUpdated(stats);
}