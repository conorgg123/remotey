#ifndef BENCHMARKWIDGET_H
#define BENCHMARKWIDGET_H

#include <QWidget>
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

struct BenchmarkResult {
    QString model;
    qint64 evalTime;
    qint64 loadTime;
    qint32 throughput;
    qint32 contextSize;
    qint32 threads;
    qint32 gpuLayers;
};

class BenchmarkWidget : public QWidget
{
    Q_OBJECT

public:
    explicit BenchmarkWidget(QWidget *parent = nullptr);
    ~BenchmarkWidget();

    void startBenchmark(const QString& modelPath);
    void stopBenchmarkUI();
    bool isRunning() const;

public slots:
    void setThreads(int threads);
    void setGpuLayers(int layers);
    void setContextSize(int ctxSize);
    QList<BenchmarkResult> getResults() const;
    void stopBenchmark();

private slots:
    void setColors(const QString& background, const QString& foreground,
                   const QString& accent, const QString& success);
    void clearResults();

signals:
    void benchmarkStarted();
    void benchmarkProgress(int progress, const QString& message);
    void benchmarkComplete(const QList<BenchmarkResult>& results);
    void benchmarkError(const QString& error);

private slots:
    void onStartBenchmarkClicked();
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void onProcessError(QProcess::ProcessError error);
    void onReadyReadStandardOutput();
    void onReadyReadStandardError();
    void parseBenchmarkOutput();

private:
    void setupUI();
    void parseLine(const QString& line);
    void addResult(const BenchmarkResult& result);

    QWidget* m_mainLayout;
    QLabel* m_statusLabel;
    QProgressBar* m_progressBar;
    QTableWidget* m_resultsTable;
    QPushButton* m_startButton;
    QPushButton* m_stopButton;
    QPushButton* m_clearButton;
    QHBoxLayout* m_buttonLayout;
    QHBoxLayout* m_topLayout;
    QVBoxLayout* m_mainVBoxLayout;

    QProcess* m_process;
    QTimer* m_outputTimer;
    QString m_currentOutput;
    QList<BenchmarkResult> m_results;
    QAtomicInt m_running;

    int m_threads;
    int m_gpuLayers;
    int m_contextSize;
    QString m_modelPath;
};

#endif // BENCHMARKWIDGET_H