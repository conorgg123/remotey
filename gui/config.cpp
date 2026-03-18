#include "config.h"
#include <QFile>
#include <QDir>
#include <QStandardPaths>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QSettings>
#include <QCryptographicHash>
#include <QDir>

Config::Config() {
    m_config.modelPath = "";
    m_config.nGpuLayers = 35;
    m_config.ctxSize = 4096;
    m_config.threads = 4;
    m_config.apiAuthEnabled = false;
    m_config.apiKey = "";
    m_config.tailscaleEnabled = false;
    m_config.tailscaleIp = "";
    m_theme = "Dark";
}

Config::~Config() {}

bool Config::load() {
    return loadFromFile(configPath());
}

bool Config::save() {
    return saveToFile(configPath());
}

bool Config::loadFromFile(const QString& path) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull()) {
        return false;
    }

    QJsonObject root = doc.object();
    m_config.modelPath = root["modelPath"].toString();
    m_config.nGpuLayers = root["nGpuLayers"].toInt(35);
    m_config.ctxSize = root["ctxSize"].toInt(4096);
    m_config.threads = root["threads"].toInt(4);
    m_config.apiAuthEnabled = root["apiAuthEnabled"].toBool(false);
    m_config.apiKey = root["apiKey"].toString();
    m_config.tailscaleEnabled = root["tailscaleEnabled"].toBool(false);
    m_config.tailscaleIp = root["tailscaleIp"].toString();

    QJsonArray modelsArray = root["models"].toArray();
    m_models.clear();
    for (const QJsonValue& val : modelsArray) {
        QJsonObject modelObj = val.toObject();
        ModelInfo info;
        info.path = modelObj["path"].toString();
        info.name = modelObj["name"].toString();
        info.size = modelObj["size"].toInt();
        info.quantization = modelObj["quantization"].toString();
        info.layers = modelObj["layers"].toInt(0);
        info.contextSize = modelObj["contextSize"].toInt(0);
        info.isLoaded = modelObj["isLoaded"].toBool(false);
        info.lastUsed = modelObj["lastUsed"].toInt();
        m_models.append(info);
    }

    m_theme = root["theme"].toString("Dark");

    return true;
}

bool Config::saveToFile(const QString& path) {
    // Ensure directory exists
    QDir dir(QFileInfo(path).path());
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            return false;
        }
    }

    QJsonObject root;
    root["modelPath"] = m_config.modelPath;
    root["nGpuLayers"] = m_config.nGpuLayers;
    root["ctxSize"] = m_config.ctxSize;
    root["threads"] = m_config.threads;
    root["apiAuthEnabled"] = m_config.apiAuthEnabled;
    root["apiKey"] = m_config.apiKey;
    root["tailscaleEnabled"] = m_config.tailscaleEnabled;
    root["tailscaleIp"] = m_config.tailscaleIp;
    root["theme"] = m_theme;

    QJsonArray modelsArray;
    for (const ModelInfo& model : m_models) {
        QJsonObject modelObj;
        modelObj["path"] = model.path;
        modelObj["name"] = model.name;
        modelObj["size"] = model.size;
        modelObj["quantization"] = model.quantization;
        modelObj["layers"] = model.layers;
        modelObj["contextSize"] = model.contextSize;
        modelObj["isLoaded"] = model.isLoaded;
        modelObj["lastUsed"] = model.lastUsed;
        modelsArray.append(modelObj);
    }
    root["models"] = modelsArray;

    QJsonDocument doc(root);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    file.write(doc.toJson());
    file.close();
    return true;
}

ServerConfig& Config::config() {
    return m_config;
}

const ServerConfig& Config::config() const {
    return m_config;
}

QList<ModelInfo> Config::getAvailableModels() {
    return m_models;
}

void Config::addModel(const ModelInfo& model) {
    m_models.append(model);
}

void Config::removeModel(const QString& path) {
    for (int i = m_models.size() - 1; i >= 0; --i) {
        if (m_models[i].path == path) {
            m_models.removeAt(i);
        }
    }
}

void Config::setTheme(const QString& themeName) {
    m_theme = themeName;
}

QString Config::getTheme() const {
    return m_theme;
}

QString Config::configPath() {
    return QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation) + "/config.json";
}