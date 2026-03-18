#ifndef SERVERMANAGER_H
#define SERVERMANAGER_H

#include <QObject>
#include <QProcess>
#include <QThread>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonObject>
#include <QJsonDocument>
#include <QTimer>
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <QDateTime>
#include <QMutex>
#include <QQueue>
#include <QAtomicInt>

class ServerManager : public QObject
{
    Q_OBJECT

public:
    explicit ServerManager(QObject *parent = nullptr);
    ~ServerManager();

    bool startServer(const QString& modelPath, int nGpuLayers, int ctxSize, int threads);
    void stopServer();
    bool isRunning() const;
    QString getServerUrl() const;
    QString getLogs() const;
    void setApiKey(const QString& key);
    QString getApiKey() const;

    void setTailscaleEnabled(bool enabled);
    void setTailscaleIp(const QString& ip);

signals:
    void serverStarted();
    void serverStopped();
    void serverError(const QString& error);
    void logsUpdated(const QString& logs);
    void statsUpdated(const QJsonObject& stats);

private slots:
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void onProcessError(QProcess::ProcessError error);
    void onReadyReadStandardOutput();
    void onReadyReadStandardError();
    void checkServerHealth();
    void updateStats();

private:
    bool waitForServerReady(int timeout = 10000);
    QJsonObject fetchStats();
    void parseLogs(const QString& output);

    QProcess* m_process;
    QNetworkAccessManager* m_networkManager;
    QTimer* m_healthTimer;
    QTimer* m_statsTimer;
    QString m_serverUrl;
    QString m_apiKey;
    bool m_tailscaleEnabled;
    QString m_tailscaleIp;
    QString m_logs;
    QMutex m_logsMutex;
    QAtomicInt m_running;
};

#endif // SERVERMANAGER_H