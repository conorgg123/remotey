#include "benchmarkwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QProgressBar>
#include <QTableWidget>
#include <QHeaderView>
#include <QTimer>
#include <QProcess>
#include <QMap>
#include <QStringList>
#include <QAtomicInt>
#include <QFont>
#include <QMessageBox>
#include <QFileDialog>
#include <QDir>

BenchmarkWidget::BenchmarkWidget(QWidget *parent)
    : QWidget(parent)
    , m_threads(4)
    , m_gpuLayers(35)
    , m_contextSize(4096)
    , m_running(0)
{
    setStyleSheet("background-color: rgb(15, 23, 42); color: rgb(241, 245, 249);");
    setupUI();
}

BenchmarkWidget::~BenchmarkWidget() {
    if (m_process) {
        m_process->deleteLater();
    }
}

void BenchmarkWidget::onStartBenchmarkClicked() {
    startBenchmark(m_modelPath);
}

void BenchmarkWidget::setupUI() {
    m_mainLayout = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(m_mainLayout);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(16);

    // Title
    QLabel* titleLabel = new QLabel("📊 Model Benchmark");
    titleLabel->setStyleSheet("font-size: 18pt; font-weight: 600; color: rgb(241, 245, 249);");
    mainLayout->addWidget(titleLabel);

    // Top controls
    m_topLayout = new QHBoxLayout();
    m_topLayout->setSpacing(12);

    QLabel* threadsLabel = new QLabel("Threads:");
    threadsLabel->setStyleSheet("color: rgb(148, 163, 184);");
    m_topLayout->addWidget(threadsLabel);

    QLabel* threadsValue = new QLabel(QString::number(m_threads));
    threadsValue->setStyleSheet("color: rgb(241, 245, 249); font-weight: 500;");
    m_topLayout->addWidget(threadsValue);

    m_topLayout->addStretch();

    m_startButton = new QPushButton("▶ Start Benchmark");
    m_startButton->setStyleSheet(
        "QPushButton { "
        "    background-color: rgb(16, 185, 129); "
        "    color: rgb(255, 255, 255); "
        "    border: none; "
        "    padding: 10px 20px; "
        "    border-radius: 6px; "
        "    font-weight: 500; "
        "    font-size: 11pt;"
        "} "
        "QPushButton:hover { background-color: rgb(5, 150, 105); } "
        "QPushButton:disabled { background-color: rgb(75, 85, 99); }"
    );
    connect(m_startButton, SIGNAL(clicked()), this, SLOT(onStartBenchmarkClicked()));
    m_topLayout->addWidget(m_startButton);

    m_stopButton = new QPushButton("⏹ Stop");
    m_stopButton->setStyleSheet(
        "QPushButton { "
        "    background-color: rgb(239, 68, 68); "
        "    color: rgb(255, 255, 255); "
        "    border: none; "
        "    padding: 10px 20px; "
        "    border-radius: 6px; "
        "    font-weight: 500; "
        "    font-size: 11pt;"
        "} "
        "QPushButton:hover { background-color: rgb(220, 38, 38); } "
        "QPushButton:disabled { background-color: rgb(75, 85, 99); }"
    );
    m_stopButton->setEnabled(false);
    connect(m_stopButton, SIGNAL(clicked()), this, SLOT(stopBenchmark()));
    m_topLayout->addWidget(m_stopButton);

    m_clearButton = new QPushButton("🗑 Clear Results");
    m_clearButton->setStyleSheet(
        "QPushButton { "
        "    background-color: rgb(51, 65, 85); "
        "    color: rgb(241, 245, 249); "
        "    border: none; "
        "    padding: 10px 20px; "
        "    border-radius: 6px; "
        "    font-weight: 500; "
        "    font-size: 11pt;"
        "} "
        "QPushButton:hover { background-color: rgb(71, 85, 105); }"
    );
    connect(m_clearButton, SIGNAL(clicked()), this, SLOT(clearResults()));
    m_topLayout->addWidget(m_clearButton);

    mainLayout->addLayout(m_topLayout);

    // Status and progress
    m_statusLabel = new QLabel("Ready to benchmark");
    m_statusLabel->setStyleSheet("color: rgb(148, 163, 184); font-size: 11pt;");
    mainLayout->addWidget(m_statusLabel);

    m_progressBar = new QProgressBar();
    m_progressBar->setStyleSheet(
        "QProgressBar { "
        "    background-color: rgb(30, 41, 59); "
        "    border: none; "
        "    border-radius: 4px; "
        "    text-align: center; "
        "    color: rgb(241, 245, 249);"
        "} "
        "QProgressBar::chunk { "
        "    background-color: rgb(59, 130, 246); "
        "    border-radius: 4px;"
        "}"
    );
    m_progressBar->setRange(0, 0);
    m_progressBar->setVisible(false);
    mainLayout->addWidget(m_progressBar);

    // Results table
    m_resultsTable = new QTableWidget();
    m_resultsTable->setStyleSheet(
        "QTableWidget { "
        "    background-color: rgb(30, 41, 59); "
        "    border: 1px solid rgb(51, 65, 85); "
        "    border-radius: 8px; "
        "    color: rgb(241, 245, 249);"
        "} "
        "QTableWidget::item { "
        "    padding: 12px; "
        "    border-bottom: 1px solid rgb(51, 65, 85);"
        "} "
        "QTableWidget::item:selected { "
        "    background-color: rgb(59, 130, 246);"
        "} "
        "QHeaderView::section { "
        "    background-color: rgb(51, 65, 85); "
        "    color: rgb(241, 245, 249); "
        "    padding: 12px; "
        "    border: none; "
        "    font-weight: 600;"
        "}"
    );
    m_resultsTable->setColumnCount(8);
    m_resultsTable->setHorizontalHeaderLabels({
        "Model", "Load Time", "Eval Time", "Throughput", "Context", "Threads", "GPU Layers", "Status"
    });
    m_resultsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_resultsTable->setAlternatingRowColors(true);
    mainLayout->addWidget(m_resultsTable);

    m_process = new QProcess(this);
    connect(m_process, SIGNAL(finished(int, QProcess::ExitStatus)), this, SLOT(onProcessFinished(int, QProcess::ExitStatus)));
    connect(m_process, SIGNAL(errorOccurred(QProcess::ProcessError)), this, SLOT(onProcessError(QProcess::ProcessError)));
    connect(m_process, SIGNAL(readyReadStandardOutput()), this, SLOT(onReadyReadStandardOutput()));
    connect(m_process, SIGNAL(readyReadStandardError()), this, SLOT(onReadyReadStandardError()));

    m_outputTimer = new QTimer(this);
    m_outputTimer->setSingleShot(true);
    connect(m_outputTimer, &QTimer::timeout, this, &BenchmarkWidget::parseBenchmarkOutput);
}

void BenchmarkWidget::startBenchmark(const QString& modelPath) {
    if (m_running) return;

    if (modelPath.isEmpty()) {
        QMessageBox::warning(this, "No Model", "Please select a model file to benchmark.");
        return;
    }

    m_modelPath = modelPath;
    m_results.clear();
    m_currentOutput.clear();
    m_resultsTable->setRowCount(0);

    m_startButton->setEnabled(false);
    m_stopButton->setEnabled(true);
    m_clearButton->setEnabled(false);

    emit benchmarkStarted();

    // Build benchmark command
    QString cmd = "llama-bench";
    QStringList args;
    args << "-m" << modelPath;
    args << "-t" << QString::number(m_threads);
    args << "-ngl" << QString::number(m_gpuLayers);
    args << "-c" << QString::number(m_contextSize);
    args << "-b" << "1";  // batch size
    args << "-n" << "512";  // n_predict

    m_process->start(cmd, args);
    if (!m_process->waitForStarted(5000)) {
        emit benchmarkError("Failed to start llama-bench. Make sure it's installed and in PATH.");
        stopBenchmark();
    }
}

void BenchmarkWidget::stopBenchmark() {
    if (!m_running) return;

    m_running = 0;
    if (m_process && m_process->state() == QProcess::Running) {
        m_process->kill();
    }

    emit benchmarkError("Benchmark stopped by user.");
    stopBenchmarkUI();
}

void BenchmarkWidget::stopBenchmarkUI() {
    m_startButton->setEnabled(true);
    m_stopButton->setEnabled(false);
    m_clearButton->setEnabled(true);
    m_progressBar->setVisible(false);
    m_statusLabel->setText("Benchmark complete");
}

bool BenchmarkWidget::isRunning() const {
    return m_running;
}

void BenchmarkWidget::setThreads(int threads) {
    m_threads = threads;
}

void BenchmarkWidget::setGpuLayers(int layers) {
    m_gpuLayers = layers;
}

void BenchmarkWidget::setContextSize(int ctxSize) {
    m_contextSize = ctxSize;
}

QList<BenchmarkResult> BenchmarkWidget::getResults() const {
    return m_results;
}

void BenchmarkWidget::clearResults() {
    m_results.clear();
    m_resultsTable->setRowCount(0);
    m_statusLabel->setText("Results cleared");
}

void BenchmarkWidget::setColors(const QString& background, const QString& foreground,
                                 const QString& accent, const QString& success) {
    Q_UNUSED(background);
    Q_UNUSED(foreground);
    Q_UNUSED(accent);
    Q_UNUSED(success);
    // Could update stylesheets here
}

void BenchmarkWidget::onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus) {
    Q_UNUSED(exitCode);
    Q_UNUSED(exitStatus);
    m_running = 0;
    parseBenchmarkOutput();
    stopBenchmarkUI();
    emit benchmarkComplete(m_results);
}

void BenchmarkWidget::onProcessError(QProcess::ProcessError error) {
    Q_UNUSED(error);
    emit benchmarkError(m_process->errorString());
    stopBenchmarkUI();
}

void BenchmarkWidget::onReadyReadStandardOutput() {
    m_currentOutput += QString::fromUtf8(m_process->readAllStandardOutput());
}

void BenchmarkWidget::onReadyReadStandardError() {
    m_currentOutput += QString::fromUtf8(m_process->readAllStandardError());
}

void BenchmarkWidget::parseBenchmarkOutput() {
    // Parse llama-bench output format
    // Example output:
    // llama_bench: info: llama-bench compiled with CC=clang
    // llama_bench: info: running with parameters:
    // llama_bench: info: model: ./models/model.gguf
    // llama_bench: info: n_threads: 8
    // llama_bench: info: n_gpu_layers: 35
    // llama_bench: info: n_ctx: 4096
    // llama_bench: info: n_batch: 512
    // llama_bench: info: n_ubatch: 512
    // llama_bench: info: timing for n_predict = 512
    // llama_bench: info: model warmup took 1234.567 ms
    // llama_bench: info: n_predict     = 512
    // llama_bench: info: sampling pass  = no
    // llama_bench: info: --------------------------
    // llama_bench: info: n_ctx        = 4096
    // llama_bench: info: n_batch      = 512
    // llama_bench: info: n_ubatch     = 512
    // llama_bench: info: freq_stop    = 1024
    // llama_bench: info: freq_train   = 1024
    // llama_bench: info: --------------------------
    // llama_bench: info: n_tokens_per_seq: 512
    // llama_bench: info: n_tokens_per_batch: 512
    // llama_bench: info: --------------------------
    // llama_bench: info: total time: 2345.678 ms
    // llama_bench: info: token generation: 4.567 tokens/s
    // llama_bench: info: eval time: 2345.678 ms
    // llama_bench: info: eval rate: 218.456 tokens/s

    QList<BenchmarkResult> results;
    QString lines = m_currentOutput;
    QStringList lineList = lines.split('\n');

    BenchmarkResult currentResult;
    currentResult.model = m_modelPath.section('/', -1);
    currentResult.threads = m_threads;
    currentResult.gpuLayers = m_gpuLayers;
    currentResult.contextSize = m_contextSize;
    currentResult.loadTime = 0;
    currentResult.evalTime = 0;
    currentResult.throughput = 0;

    qint64 totalMs = 0;
    bool foundThroughput = false;

    for (const QString& line : lineList) {
        if (line.contains("model warmup took")) {
            QString value = line.split(':')[1].trimmed();
            value.remove(" ms");
            currentResult.loadTime = value.toLongLong();
        } else if (line.contains("total time:")) {
            QString value = line.split(':')[1].trimmed();
            value.remove(" ms");
            totalMs = value.toLongLong();
        } else if (line.contains("token generation:")) {
            QString value = line.split(':')[1].trimmed();
            value.remove(" tokens/s");
            currentResult.throughput = value.toInt();
            foundThroughput = true;
        } else if (line.contains("eval time:")) {
            QString value = line.split(':')[1].trimmed();
            value.remove(" ms");
            currentResult.evalTime = value.toLongLong();
        }
    }

    if (totalMs > 0 && !foundThroughput) {
        currentResult.throughput = (512 * 1000) / totalMs;
    }

    if (currentResult.throughput > 0) {
        results.append(currentResult);
        addResult(currentResult);
    }

    m_results = results;
    m_currentOutput.clear();
}

void BenchmarkWidget::parseLine(const QString& line) {
    Q_UNUSED(line);
    // Could parse individual lines if needed
}

void BenchmarkWidget::addResult(const BenchmarkResult& result) {
    int row = m_resultsTable->rowCount();
    m_resultsTable->insertRow(row);

    m_resultsTable->setItem(row, 0, new QTableWidgetItem(result.model));
    m_resultsTable->setItem(row, 1, new QTableWidgetItem(QString("%1 ms").arg(result.loadTime)));
    m_resultsTable->setItem(row, 2, new QTableWidgetItem(QString("%1 ms").arg(result.evalTime)));
    m_resultsTable->setItem(row, 3, new QTableWidgetItem(QString("%1 tokens/s").arg(result.throughput)));
    m_resultsTable->setItem(row, 4, new QTableWidgetItem(QString("%1").arg(result.contextSize)));
    m_resultsTable->setItem(row, 5, new QTableWidgetItem(QString("%1").arg(result.threads)));
    m_resultsTable->setItem(row, 6, new QTableWidgetItem(QString("%1").arg(result.gpuLayers)));

    QTableWidgetItem* statusItem = new QTableWidgetItem("Complete");
    statusItem->setTextAlignment(Qt::AlignCenter);
    m_resultsTable->setItem(row, 7, statusItem);
}