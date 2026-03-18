#ifndef CONFIG_H
#define CONFIG_H

#include <QString>
#include <QJsonObject>
#include <QList>

struct ModelInfo {
    QString path;
    QString name;
    qint64 size;
    QString quantization;
    qint32 layers;
    qint32 contextSize;
    bool isLoaded;
    qint64 lastUsed;
};

struct ServerConfig {
    QString modelPath;
    int nGpuLayers;
    int ctxSize;
    int threads;
    bool apiAuthEnabled;
    QString apiKey;
    QList<QString> ipWhitelist;
    bool tailscaleEnabled;
    QString tailscaleIp;
};

class Config {
public:
    Config();
    ~Config();

    bool load();
    bool save();
    bool loadFromFile(const QString& path);
    bool saveToFile(const QString& path);

    ServerConfig& config();
    const ServerConfig& config() const;

    QList<ModelInfo> getAvailableModels();
    void addModel(const ModelInfo& model);
    void removeModel(const QString& path);

    void setTheme(const QString& themeName);
    QString getTheme() const;

    static QString configPath();

private:
    ServerConfig m_config;
    QList<ModelInfo> m_models;
    QString m_theme;
    bool loadModels();
    void saveModels();
};

#endif // CONFIG_H