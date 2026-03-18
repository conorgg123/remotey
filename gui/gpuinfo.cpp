#include "gpuinfo.h"
#include <QProcess>
#include <QRegularExpression>
#include <QThread>
#include <QAtomicInt>
#include <QDebug>

GpuInfoManager::GpuInfoManager(QObject *parent)
    : QObject(parent)
    , m_refreshing(0)
{
    m_refreshTimer = new QTimer(this);
    connect(m_refreshTimer, SIGNAL(timeout()), this, SLOT(refreshGpuInfo()));
    m_refreshTimer->start(5000);
    
    // Initial GPU detection
    detectGpus();
}

GpuInfoManager::~GpuInfoManager() {
    m_refreshTimer->stop();
}

QList<GpuInfo> GpuInfoManager::detectGpus() {
    if (m_refreshing) return m_gpus;
    m_refreshing = 1;

    m_gpus.clear();

    // Try NVIDIA first
    QList<GpuInfo> nvidiaGpus = detectNvidiaGpus();
    if (!nvidiaGpus.isEmpty()) {
        m_gpus = nvidiaGpus;
        m_refreshing = 0;
        emit gpusDetected(m_gpus);
        return m_gpus;
    }

    // Try AMD
    QList<GpuInfo> amdGpus = detectAmdGpus();
    if (!amdGpus.isEmpty()) {
        m_gpus = amdGpus;
        m_refreshing = 0;
        emit gpusDetected(m_gpus);
        return m_gpus;
    }

    // Try Intel
    QList<GpuInfo> intelGpus = detectIntelGpus();
    if (!intelGpus.isEmpty()) {
        m_gpus = intelGpus;
        m_refreshing = 0;
        emit gpusDetected(m_gpus);
        return m_gpus;
    }

    m_refreshing = 0;
    return m_gpus;
}

GpuInfo GpuInfoManager::getGpuInfo(int index) {
    if (index >= 0 && index < m_gpus.size()) {
        return m_gpus[index];
    }
    return GpuInfo{};
}

bool GpuInfoManager::hasGpu() const {
    return !m_gpus.isEmpty();
}

bool GpuInfoManager::hasNvidia() const {
    for (const GpuInfo& gpu : m_gpus) {
        if (gpu.isNvidia) return true;
    }
    return false;
}

bool GpuInfoManager::hasAmd() const {
    for (const GpuInfo& gpu : m_gpus) {
        if (gpu.isAmd) return true;
    }
    return false;
}

bool GpuInfoManager::hasIntel() const {
    for (const GpuInfo& gpu : m_gpus) {
        if (gpu.isIntel) return true;
    }
    return false;
}

qint64 GpuInfoManager::getTotalVram() const {
    qint64 total = 0;
    for (const GpuInfo& gpu : m_gpus) {
        total += gpu.totalMemory;
    }
    return total;
}

qint64 GpuInfoManager::getUsedVram() const {
    qint64 used = 0;
    for (const GpuInfo& gpu : m_gpus) {
        used += gpu.usedMemory;
    }
    return used;
}

qint64 GpuInfoManager::getFreeVram() const {
    qint64 free = 0;
    for (const GpuInfo& gpu : m_gpus) {
        free += gpu.freeMemory;
    }
    return free;
}

qint32 GpuInfoManager::getOverallUtilization() const {
    if (m_gpus.isEmpty()) return 0;
    qint32 total = 0;
    for (const GpuInfo& gpu : m_gpus) {
        total += gpu.utilization;
    }
    return total / m_gpus.size();
}

QList<GpuInfo> GpuInfoManager::detectNvidiaGpus() {
    QList<GpuInfo> gpus;

    QProcess process;
    process.start("nvidia-smi", {"--query-gpu=index,name,utilization.gpu,memory.total,memory.used,temperature.gpu,power.draw,power.limit", "--format=csv,noheader,nounits"});

    if (!process.waitForFinished(5000)) {
        return gpus;
    }

    QString output = QString::fromUtf8(process.readAllStandardOutput());
    QStringList lines = output.split('\n');

    for (const QString& line : lines) {
        if (line.trimmed().isEmpty()) continue;

        QStringList values = line.split(',');
        if (values.size() >= 8) {
            GpuInfo gpu;
            gpu.isNvidia = true;
            gpu.isAmd = false;
            gpu.isIntel = false;
            gpu.name = values[1].trimmed();
            gpu.utilization = values[2].trimmed().toInt();
            gpu.totalMemory = values[3].trimmed().toLongLong() * 1024 * 1024;
            gpu.usedMemory = values[4].trimmed().toLongLong() * 1024 * 1024;
            gpu.freeMemory = gpu.totalMemory - gpu.usedMemory;
            gpu.temperature = values[5].trimmed().toInt();
            gpu.powerUsage = values[6].trimmed().toInt();
            gpu.powerLimit = values[7].trimmed().toInt();

            gpus.append(gpu);
        }
    }

    return gpus;
}

QList<GpuInfo> GpuInfoManager::detectAmdGpus() {
    QList<GpuInfo> gpus;

    // Try rocm-smi first
    QProcess process;
    process.start("rocm-smi", {"--showmeminfo"});

    if (!process.waitForFinished(5000)) {
        // Try lshw for AMD
        process.start("lshw", {"-C", "display", "-numeric"});
        if (!process.waitForFinished(5000)) {
            return gpus;
        }
    }

    QString output = QString::fromUtf8(process.readAllStandardOutput());

    // Parse AMD GPU info from output
    QRegularExpression nameRe("AMD.*?(?=\\s*\\()");
    QRegularExpressionMatch nameMatch = nameRe.match(output);
    if (nameMatch.hasMatch()) {
        GpuInfo gpu;
        gpu.isNvidia = false;
        gpu.isAmd = true;
        gpu.isIntel = false;
        gpu.name = nameMatch.captured(1).trimmed();
        gpu.totalMemory = 0;  // Would need more parsing
        gpu.usedMemory = 0;
        gpu.freeMemory = 0;
        gpu.utilization = 0;
        gpu.temperature = 0;
        gpu.powerUsage = 0;
        gpu.powerLimit = 0;

        gpus.append(gpu);
    }

    return gpus;
}

QList<GpuInfo> GpuInfoManager::detectIntelGpus() {
    QList<GpuInfo> gpus;

    QProcess process;
    process.start("lspci", {"-v", "-s", "02:00.0"});

    if (!process.waitForFinished(5000)) {
        return gpus;
    }

    QString output = QString::fromUtf8(process.readAllStandardOutput());

    QRegularExpression nameRe("Intel Corporation (.+?) \\(rev");
    QRegularExpressionMatch nameMatch = nameRe.match(output);
    if (nameMatch.hasMatch()) {
        GpuInfo gpu;
        gpu.isNvidia = false;
        gpu.isAmd = false;
        gpu.isIntel = true;
        gpu.name = nameMatch.captured(1).trimmed();
        gpu.totalMemory = 0;
        gpu.usedMemory = 0;
        gpu.freeMemory = 0;
        gpu.utilization = 0;
        gpu.temperature = 0;
        gpu.powerUsage = 0;
        gpu.powerLimit = 0;

        gpus.append(gpu);
    }

    return gpus;
}

void GpuInfoManager::refreshGpuInfo() {
    if (m_refreshing) return;
    m_refreshing = 1;

    m_gpus = detectGpus();

    for (int i = 0; i < m_gpus.size(); i++) {
        emit gpuInfoUpdated(i, m_gpus[i]);
    }

    m_refreshing = 0;
}