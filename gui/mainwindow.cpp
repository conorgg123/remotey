#include "mainwindow.h"
#include "theme.h"
#include "config.h"
#include "servermanager.h"
#include "gpuinfo.h"
#include "modelmanager.h"
#include "terminal.h"
#include "benchmarkwidget.h"
#include "commandpalette.h"
#include "toastnotification.h"
#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QToolBar>
#include <QStatusBar>
#include <QTabWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QComboBox>
#include <QGroupBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QSettings>
#include <QTimer>
#include <QShortcut>
#include <QKeySequence>
#include <QSplitter>
#include <QFrame>
#include <QScrollArea>
#include <QProcess>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrl>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QRegularExpression>
#include <QDateTime>
#include <QDebug>
#include <QCryptographicHash>
#include <QRandomGenerator>
#include <QClipboard>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_theme(nullptr)
    , m_config(nullptr)
    , m_serverManager(nullptr)
    , m_gpuInfo(nullptr)
    , m_modelManager(nullptr)
    , m_terminalWidget(nullptr)
    , m_benchmarkWidget(nullptr)
    , m_commandPalette(nullptr)
    , m_toastNotification(nullptr)
    , m_healthTimer(nullptr)
    , m_topBar(nullptr)
    , m_statusLabel(nullptr)
    , m_serverStatus(nullptr)
    , m_vramLabel(nullptr)
    , m_gpuLabel(nullptr)
    , m_tabWidget(nullptr)
    , m_configTab(nullptr)
    , m_modelsTab(nullptr)
    , m_terminalTab(nullptr)
    , m_benchmarkTab(nullptr)
    , m_integrationsTab(nullptr)
    , m_statusBar(nullptr)
    , m_modelPathInput(nullptr)
    , m_browseButton(nullptr)
    , m_gpuLayersSpin(nullptr)
    , m_ctxSizeSpin(nullptr)
    , m_threadsSpin(nullptr)
    , m_apiKeyCheck(nullptr)
    , m_apiKeyInput(nullptr)
    , m_generateKeyButton(nullptr)
    , m_tailscaleCheck(nullptr)
    , m_tailscaleIpInput(nullptr)
    , m_copyIpButton(nullptr)
    , m_startButton(nullptr)
    , m_stopButton(nullptr)
    , m_saveButton(nullptr)
    , m_refreshModelsButton(nullptr)
    , m_modelsList(nullptr)
    , m_integrationLayout(nullptr)
{
    qDebug() << "MainWindow constructor starting...";
    
    setWindowTitle("LlamaTime Desktop - Local LLM Server Manager");
    setMinimumSize(1200, 800);
    resize(1400, 900);

    qDebug() << "Creating components...";
    // Initialize components
    m_theme = new Theme();
    qDebug() << "Theme created";
    
    m_config = new Config();
    qDebug() << "Config created";
    
    m_serverManager = new ServerManager(this);
    qDebug() << "ServerManager created";
    
    m_gpuInfo = new GpuInfoManager(this);
    qDebug() << "GpuInfoManager created";
    
    m_modelManager = new ModelManager(this);
    qDebug() << "ModelManager created";
    
    m_terminalWidget = new Terminal(this);
    qDebug() << "Terminal created";
    
    m_benchmarkWidget = new BenchmarkWidget(this);
    qDebug() << "BenchmarkWidget created";
    
    m_commandPalette = new CommandPalette(this);
    qDebug() << "CommandPalette created";
    
    m_toastNotification = new ToastNotification(this);
    qDebug() << "ToastNotification created";

    qDebug() << "Applying theme...";
    // Apply theme
    applyTheme();

    qDebug() << "Setting up UI...";
    setupUI();
    
    qDebug() << "Setting up connections...";
    setupConnections();
    
    qDebug() << "Setting up shortcuts...";
    setupShortcuts();
    
    qDebug() << "Loading config...";
    loadConfig();
    
    qDebug() << "Scanning models...";
    scanModels();

    qDebug() << "Starting health timer...";
    // Start server health check
    m_healthTimer = new QTimer(this);
    connect(m_healthTimer, &QTimer::timeout, this, &MainWindow::checkServerHealth);
    m_healthTimer->start(10000);
    
    qDebug() << "MainWindow constructor complete!";
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    // Central widget
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Top bar with status
    m_topBar = new QWidget(this);
    m_topBar->setStyleSheet(
        "QWidget { background-color: rgb(30, 41, 59); padding: 8px 16px; }"
    );
    QHBoxLayout* topLayout = new QHBoxLayout(m_topBar);

    m_statusLabel = new QLabel("Ready");
    m_statusLabel->setStyleSheet("color: rgb(148, 163, 184); font-weight: 500;");
    topLayout->addWidget(m_statusLabel);

    topLayout->addStretch();

    m_serverStatus = new QLabel("⏸ Server Stopped");
    m_serverStatus->setStyleSheet("color: rgb(148, 163, 184);");
    topLayout->addWidget(m_serverStatus);

    m_vramLabel = new QLabel("VRAM: --");
    m_vramLabel->setStyleSheet("color: rgb(148, 163, 184);");
    topLayout->addWidget(m_vramLabel);

    m_gpuLabel = new QLabel("GPU: --");
    m_gpuLabel->setStyleSheet("color: rgb(148, 163, 184);");
    topLayout->addWidget(m_gpuLabel);

    mainLayout->addWidget(m_topBar);

    // Tab widget
    m_tabWidget = new QTabWidget(this);
    mainLayout->addWidget(m_tabWidget, 1);

    // Configuration tab
    m_configTab = createConfigTab();
    m_tabWidget->addTab(m_configTab, "⚙️ Configuration");

    // Models tab
    m_modelsTab = createModelsTab();
    m_tabWidget->addTab(m_modelsTab, "📦 Models");

    // Terminal tab
    m_terminalTab = new QWidget(this);
    QVBoxLayout* terminalLayout = new QVBoxLayout(m_terminalTab);
    terminalLayout->setContentsMargins(0, 0, 0, 0);
    terminalLayout->addWidget(m_terminalWidget);
    m_tabWidget->addTab(m_terminalTab, "📱 Terminal");

    // Benchmark tab
    m_benchmarkTab = new QWidget(this);
    QVBoxLayout* benchmarkLayout = new QVBoxLayout(m_benchmarkTab);
    benchmarkLayout->setContentsMargins(0, 0, 0, 0);
    benchmarkLayout->addWidget(m_benchmarkWidget);
    m_tabWidget->addTab(m_benchmarkTab, "📊 Benchmark");

    // Integrations tab
    m_integrationsTab = createIntegrationsTab();
    m_tabWidget->addTab(m_integrationsTab, "🔌 Integrations");

    // Status bar
    m_statusBar = new QStatusBar(this);
    m_statusBar->setStyleSheet("background-color: rgb(30, 41, 59); color: rgb(148, 163, 184);");
    setStatusBar(m_statusBar);
    m_statusBar->showMessage("Ready");
}

QWidget* MainWindow::createConfigTab() {
    QWidget* configTab = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(configTab);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(16);

    // Model selection
    QGroupBox* modelGroup = new QGroupBox("Model Selection", configTab);
    QVBoxLayout* modelLayout = new QVBoxLayout(modelGroup);
    modelLayout->setContentsMargins(16, 16, 16, 16);

    QHBoxLayout* modelRow = new QHBoxLayout();
    m_modelPathInput = new QLineEdit(configTab);
    m_modelPathInput->setPlaceholderText("Select model path...");
    m_modelPathInput->setStyleSheet(
        "QLineEdit { "
        "    background-color: rgb(30, 41, 59); "
        "    color: rgb(241, 245, 249); "
        "    border: 1px solid rgb(51, 65, 85); "
        "    border-radius: 6px; "
        "    padding: 8px 12px;"
        "} "
        "QLineEdit:focus { border: 1px solid rgb(59, 130, 246); }"
    );
    m_modelPathInput->setReadOnly(true);

    m_browseButton = new QPushButton("📁 Browse", configTab);
    m_browseButton->setStyleSheet(
        "QPushButton { "
        "    background-color: rgb(51, 65, 85); "
        "    color: rgb(241, 245, 249); "
        "    border: none; "
        "    padding: 8px 16px; "
        "    border-radius: 6px;"
        "} "
        "QPushButton:hover { background-color: rgb(71, 85, 105); }"
    );
    connect(m_browseButton, &QPushButton::clicked, this, &MainWindow::browseModel);

    modelRow->addWidget(m_modelPathInput, 1);
    modelRow->addWidget(m_browseButton);
    modelLayout->addLayout(modelRow);
    layout->addWidget(modelGroup);

    // Server parameters
    QGroupBox* paramsGroup = new QGroupBox("Server Parameters", configTab);
    QVBoxLayout* paramsLayout = new QVBoxLayout(paramsGroup);
    paramsLayout->setContentsMargins(16, 16, 16, 16);

    QHBoxLayout* layersRow = new QHBoxLayout();
    layersRow->addWidget(new QLabel("GPU Layers:", configTab));
    m_gpuLayersSpin = new QSpinBox(configTab);
    m_gpuLayersSpin->setRange(0, 100);
    m_gpuLayersSpin->setValue(35);
    m_gpuLayersSpin->setStyleSheet(
        "QSpinBox { "
        "    background-color: rgb(30, 41, 59); "
        "    color: rgb(241, 245, 249); "
        "    border: 1px solid rgb(51, 65, 85); "
        "    border-radius: 6px; "
        "    padding: 8px;"
        "} "
        "QSpinBox:focus { border: 1px solid rgb(59, 130, 246); }"
    );
    layersRow->addWidget(m_gpuLayersSpin);
    paramsLayout->addLayout(layersRow);

    QHBoxLayout* ctxRow = new QHBoxLayout();
    ctxRow->addWidget(new QLabel("Context Size:", configTab));
    m_ctxSizeSpin = new QSpinBox(configTab);
    m_ctxSizeSpin->setRange(1024, 131072);
    m_ctxSizeSpin->setSingleStep(1024);
    m_ctxSizeSpin->setValue(65536);
    m_ctxSizeSpin->setStyleSheet(
        "QSpinBox { "
        "    background-color: rgb(30, 41, 59); "
        "    color: rgb(241, 245, 249); "
        "    border: 1px solid rgb(51, 65, 85); "
        "    border-radius: 6px; "
        "    padding: 8px;"
        "} "
        "QSpinBox:focus { border: 1px solid rgb(59, 130, 246); }"
    );
    ctxRow->addWidget(m_ctxSizeSpin);
    paramsLayout->addLayout(ctxRow);

    QHBoxLayout* threadsRow = new QHBoxLayout();
    threadsRow->addWidget(new QLabel("Threads:", configTab));
    m_threadsSpin = new QSpinBox(configTab);
    m_threadsSpin->setRange(1, 64);
    m_threadsSpin->setValue(4);
    m_threadsSpin->setStyleSheet(
        "QSpinBox { "
        "    background-color: rgb(30, 41, 59); "
        "    color: rgb(241, 245, 249); "
        "    border: 1px solid rgb(51, 65, 85); "
        "    border-radius: 6px; "
        "    padding: 8px;"
        "} "
        "QSpinBox:focus { border: 1px solid rgb(59, 130, 246); }"
    );
    threadsRow->addWidget(m_threadsSpin);
    paramsLayout->addLayout(threadsRow);

    layout->addWidget(paramsGroup);

    // Security settings
    QGroupBox* securityGroup = new QGroupBox("Security", configTab);
    QVBoxLayout* securityLayout = new QVBoxLayout(securityGroup);
    securityLayout->setContentsMargins(16, 16, 16, 16);

    QHBoxLayout* apiKeyRow = new QHBoxLayout();
    m_apiKeyCheck = new QCheckBox("Enable API Key Authentication", configTab);
    apiKeyRow->addWidget(m_apiKeyCheck);
    securityLayout->addLayout(apiKeyRow);

    QHBoxLayout* apiKeyInputRow = new QHBoxLayout();
    m_apiKeyInput = new QLineEdit(configTab);
    m_apiKeyInput->setPlaceholderText("Enter API key or leave empty to generate");
    m_apiKeyInput->setEchoMode(QLineEdit::Password);
    m_apiKeyInput->setStyleSheet(
        "QLineEdit { "
        "    background-color: rgb(30, 41, 59); "
        "    color: rgb(241, 245, 249); "
        "    border: 1px solid rgb(51, 65, 85); "
        "    border-radius: 6px; "
        "    padding: 8px 12px;"
        "} "
        "QLineEdit:focus { border: 1px solid rgb(59, 130, 246); }"
    );
    m_generateKeyButton = new QPushButton("🔑 Generate", configTab);
    m_generateKeyButton->setStyleSheet(
        "QPushButton { "
        "    background-color: rgb(51, 65, 85); "
        "    color: rgb(241, 245, 249); "
        "    border: none; "
        "    padding: 8px 16px; "
        "    border-radius: 6px;"
        "} "
        "QPushButton:hover { background-color: rgb(71, 85, 105); }"
    );
    connect(m_generateKeyButton, &QPushButton::clicked, this, &MainWindow::generateApiKey);
    apiKeyInputRow->addWidget(m_apiKeyInput, 1);
    apiKeyInputRow->addWidget(m_generateKeyButton);
    securityLayout->addLayout(apiKeyInputRow);

    layout->addWidget(securityGroup);

    // Remote access
    QGroupBox* remoteGroup = new QGroupBox("Remote Access", configTab);
    QVBoxLayout* remoteLayout = new QVBoxLayout(remoteGroup);
    remoteLayout->setContentsMargins(16, 16, 16, 16);

    QHBoxLayout* tailscaleRow = new QHBoxLayout();
    m_tailscaleCheck = new QCheckBox("Enable Tailscale Integration", configTab);
    tailscaleRow->addWidget(m_tailscaleCheck);
    remoteLayout->addLayout(tailscaleRow);

    QHBoxLayout* tailscaleIpRow = new QHBoxLayout();
    m_tailscaleIpInput = new QLineEdit(configTab);
    m_tailscaleIpInput->setPlaceholderText("Tailscale IP address");
    m_tailscaleIpInput->setReadOnly(true);
    m_tailscaleIpInput->setStyleSheet(
        "QLineEdit { "
        "    background-color: rgb(30, 41, 59); "
        "    color: rgb(241, 245, 249); "
        "    border: 1px solid rgb(51, 65, 85); "
        "    border-radius: 6px; "
        "    padding: 8px 12px;"
        "} "
        "QLineEdit:focus { border: 1px solid rgb(59, 130, 246); }"
    );
    m_copyIpButton = new QPushButton("📋 Copy IP", configTab);
    m_copyIpButton->setStyleSheet(
        "QPushButton { "
        "    background-color: rgb(51, 65, 85); "
        "    color: rgb(241, 245, 249); "
        "    border: none; "
        "    padding: 8px 16px; "
        "    border-radius: 6px;"
        "} "
        "QPushButton:hover { background-color: rgb(71, 85, 105); }"
    );
    connect(m_copyIpButton, &QPushButton::clicked, this, &MainWindow::copyTailscaleIp);
    tailscaleIpRow->addWidget(m_tailscaleIpInput, 1);
    tailscaleIpRow->addWidget(m_copyIpButton);
    remoteLayout->addLayout(tailscaleIpRow);

    layout->addWidget(remoteGroup);

    // Action buttons
    QHBoxLayout* buttonRow = new QHBoxLayout();
    m_startButton = new QPushButton("▶ Start Server", configTab);
    m_startButton->setStyleSheet(
        "QPushButton { "
        "    background-color: rgb(16, 185, 129); "
        "    color: rgb(255, 255, 255); "
        "    border: none; "
        "    padding: 12px 24px; "
        "    border-radius: 8px; "
        "    font-weight: 600; "
        "    font-size: 11pt;"
        "} "
        "QPushButton:hover { background-color: rgb(5, 150, 105); } "
        "QPushButton:disabled { background-color: rgb(75, 85, 99); }"
    );
    connect(m_startButton, &QPushButton::clicked, this, &MainWindow::startServer);
    buttonRow->addWidget(m_startButton);

    m_stopButton = new QPushButton("⏹ Stop Server", configTab);
    m_stopButton->setStyleSheet(
        "QPushButton { "
        "    background-color: rgb(239, 68, 68); "
        "    color: rgb(255, 255, 255); "
        "    border: none; "
        "    padding: 12px 24px; "
        "    border-radius: 8px; "
        "    font-weight: 600; "
        "    font-size: 11pt;"
        "} "
        "QPushButton:hover { background-color: rgb(220, 38, 38); } "
        "QPushButton:disabled { background-color: rgb(75, 85, 99); }"
    );
    m_stopButton->setEnabled(false);
    connect(m_stopButton, &QPushButton::clicked, this, &MainWindow::stopServer);
    buttonRow->addWidget(m_stopButton);

    m_saveButton = new QPushButton("💾 Save Config", configTab);
    m_saveButton->setStyleSheet(
        "QPushButton { "
        "    background-color: rgb(59, 130, 246); "
        "    color: rgb(255, 255, 255); "
        "    border: none; "
        "    padding: 12px 24px; "
        "    border-radius: 8px; "
        "    font-weight: 600; "
        "    font-size: 11pt;"
        "} "
        "QPushButton:hover { background-color: rgb(37, 99, 235); }"
    );
    connect(m_saveButton, &QPushButton::clicked, this, &MainWindow::saveConfig);
    buttonRow->addWidget(m_saveButton);

    layout->addLayout(buttonRow);

    return configTab;
}

QWidget* MainWindow::createModelsTab() {
    QWidget* modelsTab = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(modelsTab);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(16);

    // Header
    QHBoxLayout* headerLayout = new QHBoxLayout();
    QLabel* headerLabel = new QLabel("📦 Available Models");
    headerLabel->setStyleSheet("font-size: 16pt; font-weight: 600; color: rgb(241, 245, 249);");
    headerLayout->addWidget(headerLabel);
    headerLayout->addStretch();

    m_refreshModelsButton = new QPushButton("🔄 Refresh", modelsTab);
    m_refreshModelsButton->setStyleSheet(
        "QPushButton { "
        "    background-color: rgb(51, 65, 85); "
        "    color: rgb(241, 245, 249); "
        "    border: none; "
        "    padding: 8px 16px; "
        "    border-radius: 6px;"
        "} "
        "QPushButton:hover { background-color: rgb(71, 85, 105); }"
    );
    connect(m_refreshModelsButton, &QPushButton::clicked, this, &MainWindow::scanModels);
    headerLayout->addWidget(m_refreshModelsButton);
    layout->addLayout(headerLayout);

    // Models list
    m_modelsList = new QListWidget(modelsTab);
    m_modelsList->setStyleSheet(
        "QListWidget { "
        "    background-color: rgb(30, 41, 59); "
        "    color: rgb(241, 245, 249); "
        "    border: 1px solid rgb(51, 65, 85); "
        "    border-radius: 8px; "
        "    padding: 8px;"
        "} "
        "QListWidget::item { "
        "    padding: 12px; "
        "    border-radius: 6px; "
        "    margin: 4px 0;"
        "} "
        "QListWidget::item:selected { "
        "    background-color: rgb(59, 130, 246);"
        "} "
        "QListWidget::item:hover { "
        "    background-color: rgb(51, 65, 85);"
        "}"
    );
    layout->addWidget(m_modelsList);

    return modelsTab;
}

QWidget* MainWindow::createIntegrationsTab() {
    QWidget* integrationsTab = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(integrationsTab);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(16);

    // Header
    QLabel* headerLabel = new QLabel("🔌 Integration Configs");
    headerLabel->setStyleSheet("font-size: 16pt; font-weight: 600; color: rgb(241, 245, 249);");
    layout->addWidget(headerLabel);

    // Integration cards
    m_integrationLayout = new QVBoxLayout();
    m_integrationLayout->setSpacing(12);

    // Cline
    createIntegrationCard("Cline", "VS Code extension for AI coding", "http://localhost:8080", "cline", layout);

    // Continue
    createIntegrationCard("Continue.dev", "VS Code extension for AI pair programming", "http://localhost:8080", "continue", layout);

    // Cursor
    createIntegrationCard("Cursor", "AI-first code editor", "http://localhost:8080", "cursor", layout);

    // Aider
    createIntegrationCard("Aider", "AI pair programming for the command line", "http://localhost:8080", "aider", layout);

    // Open WebUI
    createIntegrationCard("Open WebUI", "Web interface for LLMs", "http://localhost:8080", "openwebui", layout);

    layout->addStretch();

    return integrationsTab;
}

void MainWindow::createIntegrationCard(const QString& name, const QString& description,
                                        const QString& url, const QString& id, QVBoxLayout* parent) {
    Q_UNUSED(url);
    QWidget* card = new QWidget(this);
    card->setStyleSheet(
        "QWidget { "
        "    background-color: rgb(30, 41, 59); "
        "    border: 1px solid rgb(51, 65, 85); "
        "    border-radius: 8px;"
        "} "
        "QWidget:hover { border: 1px solid rgb(59, 130, 246); }"
    );

    QHBoxLayout* layout = new QHBoxLayout(card);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(12);

    QLabel* icon = new QLabel("🔌");
    icon->setFixedSize(32, 32);
    layout->addWidget(icon);

    QVBoxLayout* infoLayout = new QVBoxLayout();
    QLabel* nameLabel = new QLabel(name);
    nameLabel->setStyleSheet("font-weight: 600; font-size: 12pt; color: rgb(241, 245, 249);");
    infoLayout->addWidget(nameLabel);

    QLabel* descLabel = new QLabel(description);
    descLabel->setStyleSheet("color: rgb(148, 163, 184); font-size: 10pt;");
    infoLayout->addWidget(descLabel);

    layout->addLayout(infoLayout, 1);

    QPushButton* copyButton = new QPushButton("📋 Copy Config");
    copyButton->setStyleSheet(
        "QPushButton { "
        "    background-color: rgb(51, 65, 85); "
        "    color: rgb(241, 245, 249); "
        "    border: none; "
        "    padding: 8px 16px; "
        "    border-radius: 6px;"
        "} "
        "QPushButton:hover { background-color: rgb(71, 85, 105); }"
    );
    connect(copyButton, &QPushButton::clicked, this, [this, id]() {
        copyIntegrationConfig(id);
    });
    layout->addWidget(copyButton);

    parent->addWidget(card);
}

void MainWindow::setupConnections() {
    connect(m_serverManager, &ServerManager::serverStarted, this, &MainWindow::onServerStarted);
    connect(m_serverManager, &ServerManager::serverStopped, this, &MainWindow::onServerStopped);
    connect(m_serverManager, &ServerManager::serverError, this, &MainWindow::onServerError);
    connect(m_serverManager, &ServerManager::logsUpdated, m_terminalWidget, &Terminal::appendOutput);
    connect(m_serverManager, &ServerManager::statsUpdated, this, &MainWindow::onStatsUpdated);

    connect(m_gpuInfo, &GpuInfoManager::gpusDetected, this, &MainWindow::onGpusDetected);
    connect(m_gpuInfo, &GpuInfoManager::gpuInfoUpdated, this, &MainWindow::onGpuInfoUpdated);

    connect(m_modelManager, &ModelManager::modelsScanned, this, &MainWindow::onModelsScanned);
    connect(m_modelManager, &ModelManager::modelLoaded, this, &MainWindow::onModelLoaded);

    connect(m_commandPalette, &CommandPalette::commandExecuted, this, &MainWindow::onCommandExecuted);
    connect(m_commandPalette, &CommandPalette::escapePressed, this, &MainWindow::onCommandPaletteEscape);

    connect(m_benchmarkWidget, &BenchmarkWidget::benchmarkStarted, this, &MainWindow::onBenchmarkStarted);
    connect(m_benchmarkWidget, &BenchmarkWidget::benchmarkComplete, this, &MainWindow::onBenchmarkComplete);
    connect(m_benchmarkWidget, &BenchmarkWidget::benchmarkError, this, &MainWindow::onBenchmarkError);
}

void MainWindow::setupShortcuts() {
    QShortcut* startStopShortcut = new QShortcut(QKeySequence("Ctrl+Enter"), this);
    connect(startStopShortcut, &QShortcut::activated, this, [this]() {
        if (m_startButton->isEnabled()) {
            startServer();
        } else {
            stopServer();
        }
    });

    QShortcut* saveShortcut = new QShortcut(QKeySequence("Ctrl+S"), this);
    connect(saveShortcut, &QShortcut::activated, this, &MainWindow::saveConfig);

    QShortcut* refreshShortcut = new QShortcut(QKeySequence("Ctrl+R"), this);
    connect(refreshShortcut, &QShortcut::activated, this, &MainWindow::scanModels);

    QShortcut* commandPaletteShortcut = new QShortcut(QKeySequence("Ctrl+K"), this);
    connect(commandPaletteShortcut, &QShortcut::activated, this, &MainWindow::showCommandPalette);
}

void MainWindow::applyTheme() {
    qDebug() << "applyTheme called";
    
    // Skip setStyleSheet for now - each widget has its own style
    // setStyleSheet(...)
    
    qDebug() << "applyTheme complete";
}

void MainWindow::loadConfig() {
    if (!m_config->load()) {
        return;
    }

    // Load model path
    const ServerConfig& cfg = m_config->config();
    if (!cfg.modelPath.isEmpty()) {
        m_modelPathInput->setText(cfg.modelPath);
    }

    // Load GPU layers
    if (cfg.nGpuLayers > 0) {
        m_gpuLayersSpin->setValue(cfg.nGpuLayers);
    }

    // Load context size
    if (cfg.ctxSize > 0) {
        m_ctxSizeSpin->setValue(cfg.ctxSize);
    }

    // Load API key
    if (cfg.apiAuthEnabled) {
        m_apiKeyCheck->setChecked(true);
        m_apiKeyInput->setText(cfg.apiKey);
    }

    // Load Tailscale settings
    if (cfg.tailscaleEnabled) {
        m_tailscaleCheck->setChecked(true);
        m_tailscaleIpInput->setText(cfg.tailscaleIp);
    }
}

void MainWindow::saveConfig() {
    ServerConfig& cfg = m_config->config();
    cfg.modelPath = m_modelPathInput->text();
    cfg.nGpuLayers = m_gpuLayersSpin->value();
    cfg.ctxSize = m_ctxSizeSpin->value();
    cfg.threads = m_threadsSpin->value();
    cfg.apiAuthEnabled = m_apiKeyCheck->isChecked();
    cfg.apiKey = m_apiKeyInput->text();
    cfg.tailscaleEnabled = m_tailscaleCheck->isChecked();
    cfg.tailscaleIp = m_tailscaleIpInput->text();

    m_config->save();
    m_toastNotification->showSuccess("Configuration saved!");
}

void MainWindow::browseModel() {
    QString modelPath = QFileDialog::getOpenFileName(this, "Select Model", "", "GGUF Files (*.gguf);;All Files (*)");
    if (!modelPath.isEmpty()) {
        m_modelPathInput->setText(modelPath);
    }
}

void MainWindow::generateApiKey() {
    QString key = "llama_" + QString::fromUtf8(QByteArray::fromHex(QCryptographicHash::hash(
        QByteArray::number(QDateTime::currentMSecsSinceEpoch()) + QByteArray::number(QRandomGenerator::global()->generate()),
        QCryptographicHash::Sha256)));
    m_apiKeyInput->setText(key);
}

void MainWindow::copyTailscaleIp() {
    QString ip = m_tailscaleIpInput->text();
    if (!ip.isEmpty()) {
        QApplication::clipboard()->setText(ip);
        m_toastNotification->showSuccess("Tailscale IP copied to clipboard!");
    }
}

void MainWindow::scanModels() {
    QString modelDir = "./models";
    m_modelManager->scanDirectory(modelDir);
}

void MainWindow::startServer() {
    QString modelPath = m_modelPathInput->text();
    if (modelPath.isEmpty()) {
        m_toastNotification->showError("Please select a model first");
        return;
    }

    m_serverManager->setApiKey(m_apiKeyCheck->isChecked() ? m_apiKeyInput->text() : "");
    m_serverManager->setTailscaleEnabled(m_tailscaleCheck->isChecked());
    m_serverManager->setTailscaleIp(m_tailscaleIpInput->text());

    bool success = m_serverManager->startServer(
        modelPath,
        m_gpuLayersSpin->value(),
        m_ctxSizeSpin->value(),
        m_threadsSpin->value()
    );

    if (!success) {
        m_toastNotification->showError("Failed to start server");
    }
}

void MainWindow::stopServer() {
    m_serverManager->stopServer();
}

void MainWindow::showCommandPalette() {
    m_commandPalette->show();
}

void MainWindow::copyIntegrationConfig(const QString& id) {
    QString config;
    QString baseUrl = "http://localhost:8080";

    if (id == "cline") {
        config = QString(
            "{\n"
            "  \"provider\": \"openai\",\n"
            "  \"apiEndpoint\": \"%1/v1\",\n"
            "  \"apiKey\": \"%2\"\n"
            "}"
        ).arg(baseUrl).arg(m_apiKeyCheck->isChecked() ? m_apiKeyInput->text() : "");
    } else if (id == "continue") {
        config = QString(
            "{\n"
            "  \"title\": \"llama-server\",\n"
            "  \"completionModel\": {\n"
            "    \"title\": \"llama-server\",\n"
            "    \"provider\": \"openai\",\n"
            "    \"model\": \"llama-server\",\n"
            "    \"apiEndpoint\": \"%1/v1\",\n"
            "    \"apiKey\": \"%2\"\n"
            "  }\n"
            "}"
        ).arg(baseUrl).arg(m_apiKeyCheck->isChecked() ? m_apiKeyInput->text() : "");
    } else if (id == "cursor") {
        config = QString(
            "{\n"
            "  \"name\": \"llama-server\",\n"
            "  \"provider\": \"openai\",\n"
            "  \"apiBase\": \"%1/v1\",\n"
            "  \"apiKey\": \"%2\"\n"
            "}"
        ).arg(baseUrl).arg(m_apiKeyCheck->isChecked() ? m_apiKeyInput->text() : "");
    } else if (id == "aider") {
        config = QString(
            "OPENAI_API_BASE=%1/v1\n"
            "OPENAI_API_KEY=%2"
        ).arg(baseUrl).arg(m_apiKeyCheck->isChecked() ? m_apiKeyInput->text() : "");
    } else if (id == "openwebui") {
        config = QString(
            "OLLAMA_BASE_URL=%1/v1\n"
            "WEBUI_SECRET_KEY=%2"
        ).arg(baseUrl).arg(m_apiKeyCheck->isChecked() ? m_apiKeyInput->text() : "");
    }

    QApplication::clipboard()->setText(config);
    m_toastNotification->showSuccess("Config copied to clipboard!");
}

void MainWindow::onServerStarted() {
    m_startButton->setEnabled(false);
    m_stopButton->setEnabled(true);
    m_serverStatus->setText("▶ Server Running");
    m_serverStatus->setStyleSheet("color: rgb(16, 185, 129);");
    m_statusLabel->setText("Server is running");
    m_toastNotification->showSuccess("Server started successfully!");
}

void MainWindow::onServerStopped() {
    m_startButton->setEnabled(true);
    m_stopButton->setEnabled(false);
    m_serverStatus->setText("⏸ Server Stopped");
    m_serverStatus->setStyleSheet("color: rgb(148, 163, 184);");
    m_statusLabel->setText("Server stopped");
    m_toastNotification->showInfo("Server stopped");
}

void MainWindow::onServerError(const QString& error) {
    m_toastNotification->showError(error);
}

void MainWindow::onGpusDetected(const QList<GpuInfo>& gpus) {
    if (!gpus.isEmpty()) {
        GpuInfo gpu = gpus[0];
        m_gpuLabel->setText(QString("GPU: %1").arg(gpu.name));
        updateVramDisplay(gpu);
    }
}

void MainWindow::onGpuInfoUpdated(int index, const GpuInfo& gpu) {
    Q_UNUSED(index);
    updateVramDisplay(gpu);
}

void MainWindow::updateVramDisplay(const GpuInfo& gpu) {
    qint64 total = gpu.totalMemory / (1024 * 1024);
    qint64 used = gpu.usedMemory / (1024 * 1024);
    qint64 free = gpu.freeMemory / (1024 * 1024);

    QString vramText = QString("VRAM: %1/%2 GB (%3%)")
        .arg(static_cast<double>(used) / 1024.0, 0, 'f', 1)
        .arg(static_cast<double>(total) / 1024.0, 0, 'f', 1)
        .arg(gpu.utilization);

    m_vramLabel->setText(vramText);

    // Color code based on usage
    if (gpu.utilization > 90) {
        m_vramLabel->setStyleSheet("color: rgb(239, 68, 68);");
    } else if (gpu.utilization > 70) {
        m_vramLabel->setStyleSheet("color: rgb(245, 158, 11);");
    } else {
        m_vramLabel->setStyleSheet("color: rgb(148, 163, 184);");
    }
}

void MainWindow::onModelsScanned(const QList<ModelInfo>& models) {
    m_modelsList->clear();
    for (const ModelInfo& model : models) {
        QString itemText = QString("%1 (%2)")
            .arg(model.name)
            .arg(ModelManager::formatSize(model.size));
        QListWidgetItem* item = new QListWidgetItem(itemText);
        item->setData(Qt::UserRole, model.path);
        m_modelsList->addItem(item);
    }
}

void MainWindow::onModelLoaded(const QString& path) {
    Q_UNUSED(path);
    m_toastNotification->showSuccess("Model loaded");
}

void MainWindow::onCommandExecuted(const QString& commandId) {
    if (commandId == "start") {
        startServer();
    } else if (commandId == "stop") {
        stopServer();
    } else if (commandId == "settings") {
        m_tabWidget->setCurrentIndex(0);
    } else if (commandId == "models") {
        m_tabWidget->setCurrentIndex(1);
    } else if (commandId == "benchmark") {
        m_tabWidget->setCurrentIndex(3);
    } else if (commandId == "terminal") {
        m_tabWidget->setCurrentIndex(2);
    } else if (commandId == "integrations") {
        m_tabWidget->setCurrentIndex(4);
    } else if (commandId == "theme") {
        m_toastNotification->showInfo("Theme change coming soon!");
    } else if (commandId == "help") {
        m_toastNotification->showInfo("Help documentation coming soon!");
    } else if (commandId == "about") {
        m_toastNotification->showInfo("LlamaTime Desktop v2.0.0");
    }
}

void MainWindow::onCommandPaletteEscape() {
    // Handle escape from command palette
}

void MainWindow::onBenchmarkStarted() {
    m_toastNotification->showInfo("Benchmark started");
}

void MainWindow::onBenchmarkComplete(const QList<BenchmarkResult>& results) {
    Q_UNUSED(results);
    m_toastNotification->showSuccess("Benchmark complete");
}

void MainWindow::onBenchmarkError(const QString& error) {
    m_toastNotification->showError(error);
}

void MainWindow::onStatsUpdated(const QJsonObject& stats) {
    Q_UNUSED(stats);
    // Update stats display
}

void MainWindow::checkServerHealth() {
    if (!m_serverManager->isRunning()) return;

    QNetworkAccessManager* manager = new QNetworkAccessManager(this);
    QUrl url("http://localhost:8080/v1/health");
    QNetworkRequest request(url);

    auto* reply = manager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        if (reply->error() != QNetworkReply::NoError) {
            m_toastNotification->showWarning("Server health check failed");
        }
        reply->deleteLater();
    });
}