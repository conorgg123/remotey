#ifndef MODELMANAGER_H
#define MODELMANAGER_H

#include <QObject>
#include <QList>
#include <QString>
#include <QJsonObject>
#include <QDir>
#include <QFileInfo>
#include <QRegularExpression>
#include <QThread>
#include <QProcess>
#include <QAtomicInt>
#include "config.h"

class ModelManager : public QObject
{
    Q_OBJECT

public:
    explicit ModelManager(QObject *parent = nullptr);
    ~ModelManager();

    QList<ModelInfo> scanModels(const QString& path);
    QList<ModelInfo> getAvailableModels() const;
    ModelInfo getModelInfo(const QString& path);
    bool loadModel(const QString& path);
    void unloadModel();
    bool isModelLoaded() const;
    QString getLoadedModelPath() const;
    void refreshModelList();

    static QString formatSize(qint64 bytes);
    static QString extractQuantization(const QString& filename);
    static qint32 extractLayers(const QString& filename);
    static qint32 extractContextSize(const QString& filename);

signals:
    void modelsScanned(const QList<ModelInfo>& models);
    void modelLoaded(const QString& path);
    void scanDirectoryPublic(const QString& path);

private slots:
    void modelUnloaded();
    void scanProgress(int current, int total);
    void scanComplete();
    void scanError(const QString& error);

public slots:
    void scanDirectory(const QString& path);
    void parseModelFile(const QString& filePath);

private:
    QList<ModelInfo> m_models;
    QString m_loadedModelPath;
    QAtomicInt m_scanning;
    QAtomicInt m_scanProgress;
    QDir m_scanDir;
};

#endif // MODELMANAGER_H