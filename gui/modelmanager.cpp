#include "modelmanager.h"
#include <QDir>
#include <QFileInfo>
#include <QRegularExpression>
#include <QThread>
#include <QProcess>
#include <QAtomicInt>
#include <QDateTime>
#include <QDebug>

ModelManager::ModelManager(QObject *parent)
    : QObject(parent)
    , m_scanning(0)
    , m_scanProgress(0)
{
}

ModelManager::~ModelManager() {}

QString ModelManager::formatSize(qint64 bytes) {
    const QStringList units = {"B", "KB", "MB", "GB", "TB"};
    int unitIndex = 0;
    double size = bytes;

    while (size >= 1024.0 && unitIndex < units.size() - 1) {
        size /= 1024.0;
        unitIndex++;
    }

    return QString("%1 %2").arg(size, 0, 'f', 2, ' ').arg(units[unitIndex]);
}

QString ModelManager::extractQuantization(const QString& filename) {
    QRegularExpression re("Q(\\d+)_?([A-Z_]+)\\.gguf");
    QRegularExpressionMatch match = re.match(filename);
    if (match.hasMatch()) {
        QString quant = match.captured(1);
        QString type = match.captured(2).replace("_", " ");
        return QString("Q%1 (%2)").arg(quant, 2, '0').arg(type);
    }
    return "Unknown";
}

qint32 ModelManager::extractLayers(const QString& filename) {
    QRegularExpression re("-(\\d+b|\\d+b\\d+)\\.gguf");
    QRegularExpressionMatch match = re.match(filename);
    if (match.hasMatch()) {
        QString layers = match.captured(1);
        if (layers.endsWith('b')) {
            layers.chop(1);
            return layers.toInt() * 1000;
        }
        return layers.toInt();
    }
    return 0;
}

qint32 ModelManager::extractContextSize(const QString& filename) {
    QRegularExpression re("-(\\d+k)\\.gguf");
    QRegularExpressionMatch match = re.match(filename);
    if (match.hasMatch()) {
        QString ctx = match.captured(1);
        ctx.chop(1);
        return ctx.toInt() * 1000;
    }
    return 0;
}

QList<ModelInfo> ModelManager::scanModels(const QString& path) {
    m_models.clear();
    m_scanning = 1;

    QDir dir(path);
    if (!dir.exists()) {
        emit scanError("Directory does not exist: " + path);
        m_scanning = 0;
        return m_models;
    }

    dir.setFilter(QDir::Files | QDir::NoDotAndDotDot);
    dir.setNameFilters({"*.gguf", "*.GGUF"});

    QStringList files = dir.entryList();
    int total = files.size();

    for (int i = 0; i < total; i++) {
        QString filePath = dir.filePath(files[i]);
        parseModelFile(filePath);

        m_scanProgress = ((i + 1) * 100) / total;
        emit scanProgress(i + 1, total);

        QThread::msleep(10);
    }

    m_scanning = 0;
    emit modelsScanned(m_models);
    emit scanComplete();

    return m_models;
}

QList<ModelInfo> ModelManager::getAvailableModels() const {
    return m_models;
}

ModelInfo ModelManager::getModelInfo(const QString& path) {
    for (const ModelInfo& model : m_models) {
        if (model.path == path) {
            return model;
        }
    }
    return ModelInfo{};
}

bool ModelManager::loadModel(const QString& path) {
    if (!QFileInfo::exists(path)) {
        return false;
    }

    for (ModelInfo& model : m_models) {
        if (model.path == path) {
            model.isLoaded = true;
            model.lastUsed = QDateTime::currentMSecsSinceEpoch();
            m_loadedModelPath = path;
            emit modelLoaded(path);
            return true;
        }
    }

    // Add new model if not in list
    ModelInfo info;
    info.path = path;
    info.name = QFileInfo(path).fileName();
    info.size = QFileInfo(path).size();
    info.quantization = extractQuantization(info.name);
    info.layers = extractLayers(info.name);
    info.contextSize = extractContextSize(info.name);
    info.isLoaded = true;
    info.lastUsed = QDateTime::currentMSecsSinceEpoch();

    m_models.append(info);
    m_loadedModelPath = path;
    emit modelLoaded(path);

    return true;
}

void ModelManager::unloadModel() {
    if (m_loadedModelPath.isEmpty()) {
        return;
    }

    for (ModelInfo& model : m_models) {
        if (model.path == m_loadedModelPath) {
            model.isLoaded = false;
            break;
        }
    }

    m_loadedModelPath.clear();
    emit modelUnloaded();
}

bool ModelManager::isModelLoaded() const {
    return !m_loadedModelPath.isEmpty();
}

QString ModelManager::getLoadedModelPath() const {
    return m_loadedModelPath;
}

void ModelManager::refreshModelList() {
    if (!m_scanDir.exists()) {
        return;
    }
    scanModels(m_scanDir.absolutePath());
}

void ModelManager::scanDirectory(const QString& path) {
    qDebug() << "ModelManager::scanDirectory called with path:" << path;
    m_scanDir.setPath(path);
    
    // Check if directory exists before scanning
    QDir dir(path);
    if (!dir.exists()) {
        qDebug() << "Directory does not exist, creating it:" << path;
        dir.mkpath(".");
    }
    
    scanModels(path);
}

void ModelManager::parseModelFile(const QString& filePath) {
    QFileInfo fileInfo(filePath);

    if (!fileInfo.exists() || !fileInfo.isFile()) {
        return;
    }

    QString filename = fileInfo.fileName();
    ModelInfo info;
    info.path = filePath;
    info.name = filename;
    info.size = fileInfo.size();
    info.quantization = extractQuantization(filename);
    info.layers = extractLayers(filename);
    info.contextSize = extractContextSize(filename);
    info.isLoaded = false;
    info.lastUsed = 0;

    // Check if model already exists
    bool found = false;
    for (ModelInfo& existing : m_models) {
        if (existing.path == filePath) {
            found = true;
            break;
        }
    }

    if (!found) {
        m_models.append(info);
    }
}

void ModelManager::modelUnloaded() {
    m_loadedModelPath.clear();
}

void ModelManager::scanProgress(int current, int total) {
    Q_UNUSED(current);
    Q_UNUSED(total);
    // Update progress
}

void ModelManager::scanComplete() {
    m_scanning.storeRelease(0);
    emit modelsScanned(m_models);
}

void ModelManager::scanError(const QString& error) {
    m_scanning.storeRelease(0);
    emit scanError(error);
}
