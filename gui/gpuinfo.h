#ifndef GPUINFO_H
#define GPUINFO_H

#include <QObject>
#include <QList>
#include <QString>
#include <QJsonObject>
#include <QThread>
#include <QProcess>
#include <QRegularExpression>
#include <QAtomicInt>
#include <QTimer>

struct GpuInfo {
    QString name;
    qint64 totalMemory;
    qint64 usedMemory;
    qint64 freeMemory;
    qint32 utilization;
    qint32 temperature;
    qint32 powerUsage;
    qint32 powerLimit;
    bool isNvidia;
    bool isAmd;
    bool isIntel;
};

class GpuInfoManager : public QObject
{
    Q_OBJECT

public:
    explicit GpuInfoManager(QObject *parent = nullptr);
    ~GpuInfoManager();

    QList<GpuInfo> detectGpus();
    GpuInfo getGpuInfo(int index);
    bool hasGpu() const;
    bool hasNvidia() const;
    bool hasAmd() const;
    bool hasIntel() const;

    qint64 getTotalVram() const;
    qint64 getUsedVram() const;
    qint64 getFreeVram() const;
    qint32 getOverallUtilization() const;

signals:
    void gpusDetected(const QList<GpuInfo>& gpus);
    void gpuInfoUpdated(int index, const GpuInfo& info);
    void detectionError(const QString& error);

private slots:
    void refreshGpuInfo();

private:
    QList<GpuInfo> detectNvidiaGpus();
    QList<GpuInfo> detectAmdGpus();
    QList<GpuInfo> detectIntelGpus();
    GpuInfo parseNvidiaGpu(const QString& output, int index);
    GpuInfo parseAmdGpu(const QString& output, int index);

    QTimer* m_refreshTimer;
    QList<GpuInfo> m_gpus;
    QAtomicInt m_refreshing;
};

#endif // GPUINFO_H