#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QLabel>
#include <QFrame>
#include <QSplitter>
#include <QToolBar>
#include <QMenuBar>
#include <QStatusBar>
#include <QTabWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QCheckBox>
#include <QListWidget>
#include <QTimer>
#include "config.h"
#include "theme.h"
#include "servermanager.h"
#include "gpuinfo.h"
#include "terminal.h"
#include "modelmanager.h"
#include "benchmarkwidget.h"
#include "commandpalette.h"
#include "toastnotification.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void applyTheme();
    void loadConfig();
    void saveConfig();
    void browseModel();
    void generateApiKey();
    void copyTailscaleIp();
    void scanModels();
    void startServer();
    void stopServer();
    void showCommandPalette();
    void copyIntegrationConfig(const QString& id);
    void onServerStarted();
    void onServerStopped();
    void onServerError(const QString& error);
    void onGpusDetected(const QList<GpuInfo>& gpus);
    void onGpuInfoUpdated(int index, const GpuInfo& gpu);
    void onModelsScanned(const QList<ModelInfo>& models);
    void onModelLoaded(const QString& path);
    void onCommandExecuted(const QString& commandId);
    void onCommandPaletteEscape();
    void onBenchmarkStarted();
    void onBenchmarkComplete(const QList<BenchmarkResult>& results);
    void onBenchmarkError(const QString& error);
    void onStatsUpdated(const QJsonObject& stats);
    void checkServerHealth();
    void updateVramDisplay(const GpuInfo& gpu);
    void setupShortcuts();

private:
    void setupUI();
    void setupMenuBar();
    void setupToolBar();
    void setupStatusBar();
    void setupSidebar();
    void setupCentralWidget();
    void setupConnections();

    QWidget* createSidebar();
    QWidget* createCentralPanel();
    QWidget* createDashboard();
    QWidget* createTerminalPanel();
    QWidget* createSettingsPanel();
    QWidget* createBenchmarkPanel();
    QWidget* createModelsPanel();
    QWidget* createConfigTab();
    QWidget* createModelsTab();
    QWidget* createIntegrationsTab();
    void createIntegrationCard(const QString& name, const QString& description,
                                const QString& url, const QString& id, QVBoxLayout* parent);

    QFrame* createCard(const QString& title, QWidget* content = nullptr);
    QLabel* createStatLabel(const QString& label, const QString& value);

    QStackedWidget* m_centralStack;
    ServerManager* m_serverManager;
    Config* m_config;
    CommandPalette* m_commandPalette;
    ToastNotification* m_toastNotification;

    QWidget* m_dashboard;
    QWidget* m_terminal;
    QWidget* m_settings;
    QWidget* m_benchmark;
    QWidget* m_models;

    QFrame* m_sidebar;
    QToolBar* m_toolBar;
    QMenuBar* m_menuBar;
    QStatusBar* m_statusBar;

    QLabel* m_serverStatus;
    QLabel* m_vramUsage;
    QLabel* m_cpuUsage;
    QLabel* m_memoryUsage;
    QLabel* m_gpuLabel;
    QLabel* m_vramLabel;
    QLabel* m_statusLabel;
    GpuInfoManager* m_gpuInfo;
    Theme* m_theme;
    ModelManager* m_modelManager;
    Terminal* m_terminalWidget;
    BenchmarkWidget* m_benchmarkWidget;
    QTimer* m_healthTimer;
    QWidget* m_topBar;
    QTabWidget* m_tabWidget;
    QWidget* m_configTab;
    QWidget* m_modelsTab;
    QWidget* m_terminalTab;
    QWidget* m_benchmarkTab;
    QWidget* m_integrationsTab;
    QLineEdit* m_modelPathInput;
    QPushButton* m_browseButton;
    QSpinBox* m_gpuLayersSpin;
    QSpinBox* m_ctxSizeSpin;
    QSpinBox* m_threadsSpin;
    QCheckBox* m_apiKeyCheck;
    QLineEdit* m_apiKeyInput;
    QPushButton* m_generateKeyButton;
    QCheckBox* m_tailscaleCheck;
    QLineEdit* m_tailscaleIpInput;
    QPushButton* m_copyIpButton;
    QPushButton* m_startButton;
    QPushButton* m_stopButton;
    QPushButton* m_saveButton;
    QPushButton* m_refreshModelsButton;
    QListWidget* m_modelsList;
    QVBoxLayout* m_integrationLayout;
};

#endif // MAINWINDOW_H