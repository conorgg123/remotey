#include "commandpalette.h"
#include <QApplication>
#include <QScreen>
#include <QKeyEvent>
#include <QFocusEvent>
#include <QPainter>
#include <QFont>
#include <QFontMetrics>
#include <QTimer>
#include <QCloseEvent>

CommandPalette::CommandPalette(QWidget *parent)
    : QWidget(parent)
    , m_selectedIndex(-1)
    , m_showOnFocus(true)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground, false);
    setStyleSheet("background-color: rgba(15, 23, 42, 240);");
    
    setupUI();
    
    m_closeTimer = new QTimer(this);
    m_closeTimer->setSingleShot(true);
    connect(m_closeTimer, SIGNAL(timeout()), this, SLOT(close()));
    
    // Auto-close after 60 seconds of inactivity
    QTimer::singleShot(60000, this, SLOT(closeTimerExpired()));
}

CommandPalette::~CommandPalette() {}

void CommandPalette::setupUI() {
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setContentsMargins(10, 10, 10, 10);
    m_mainLayout->setSpacing(8);
    
    // Search input
    m_inputLayout = new QHBoxLayout();
    m_inputLayout->setSpacing(8);
    
    m_searchLabel = new QLabel("🔍");
    m_searchLabel->setFixedSize(24, 24);
    m_inputLayout->addWidget(m_searchLabel);
    
    m_searchInput = new QLineEdit(this);
    m_searchInput->setPlaceholderText("Type a command...");
    m_searchInput->setStyleSheet(
        "QLineEdit { "
        "    background-color: rgba(30, 41, 59, 200); "
        "    color: rgb(241, 245, 249); "
        "    border: 1px solid rgb(51, 65, 85); "
        "    border-radius: 6px; "
        "    padding: 10px 12px; "
        "    font-size: 11pt;"
        "} "
        "QLineEdit:focus { border: 1px solid rgb(59, 130, 246); }"
    );
    m_searchInput->setFont(QFont("Monospace", 11));
    connect(m_searchInput, SIGNAL(textChanged(QString)), this, SLOT(onTextChanged(QString)));
    connect(m_searchInput, SIGNAL(returnPressed()), this, SLOT(onReturnPressed()));
    m_inputLayout->addWidget(m_searchInput, 1);
    
    m_shortcutLabel = new QLabel("⏎ Execute");
    m_shortcutLabel->setStyleSheet("color: rgb(148, 163, 184); font-size: 10pt;");
    m_inputLayout->addWidget(m_shortcutLabel);
    
    m_mainLayout->addLayout(m_inputLayout);
    
    // Divider
    m_divider = new QFrame(this);
    m_divider->setFrameShape(QFrame::HLine);
    m_divider->setStyleSheet("background-color: rgb(51, 65, 85);");
    m_divider->setFixedHeight(1);
    m_mainLayout->addWidget(m_divider);
    
    // Results list
    m_resultsList = new QListWidget(this);
    m_resultsList->setStyleSheet(
        "QListWidget { "
        "    background-color: transparent; "
        "    color: rgb(241, 245, 249); "
        "    border: none; "
        "    font-size: 11pt;"
        "} "
        "QListWidget::item { "
        "    padding: 10px 12px; "
        "    border-radius: 4px; "
        "    margin: 2px 0;"
        "} "
        "QListWidget::item:selected { "
        "    background-color: rgb(59, 130, 246); "
        "    color: #ffffff;"
        "} "
        "QListWidget::item:hover { "
        "    background-color: rgba(51, 65, 85, 100);"
        "}"
    );
    m_resultsList->setSpacing(2);
    m_resultsList->setMaximumHeight(400);
    connect(m_resultsList, SIGNAL(itemDoubleClicked(QListWidgetItem*)), this, SLOT(onItemDoubleClicked(QListWidgetItem*)));
    connect(m_resultsList, SIGNAL(currentRowChanged(int)), this, SLOT(updateSelection(int)));
    m_mainLayout->addWidget(m_resultsList, 1);
    
    // Info label
    m_infoLabel = new QLabel("Use ↑↓ to navigate, Enter to execute, Esc to close");
    m_infoLabel->setStyleSheet("color: rgb(148, 163, 184); font-size: 9pt; padding: 4px;");
    m_mainLayout->addWidget(m_infoLabel);
    
    // Populate commands
    populateCommands();
    
    // Set initial size
    resize(500, 450);
}

void CommandPalette::populateCommands() {
    // Add default commands
    addCommand(Command{"start", "Start Server", "Start the llama-server", "▶️", [this]() {
        emit commandExecuted("start");
    }});
    
    addCommand(Command{"stop", "Stop Server", "Stop the llama-server", "⏹️", [this]() {
        emit commandExecuted("stop");
    }});
    
    addCommand(Command{"settings", "Settings", "Open settings", "⚙️", [this]() {
        emit commandExecuted("settings");
    }});
    
    addCommand(Command{"models", "Models", "Manage models", "📦", [this]() {
        emit commandExecuted("models");
    }});
    
    addCommand(Command{"benchmark", "Benchmark", "Run benchmark", "📊", [this]() {
        emit commandExecuted("benchmark");
    }});
    
    addCommand(Command{"integrations", "Integrations", "Configure integrations", "🔌", [this]() {
        emit commandExecuted("integrations");
    }});
    
    addCommand(Command{"terminal", "Terminal", "Open terminal", "📱", [this]() {
        emit commandExecuted("terminal");
    }});
    
    addCommand(Command{"theme", "Theme", "Change theme", "🎨", [this]() {
        emit commandExecuted("theme");
    }});
    
    addCommand(Command{"help", "Help", "Show help", "❓", [this]() {
        emit commandExecuted("help");
    }});
    
    addCommand(Command{"about", "About", "About this app", "ℹ️", [this]() {
        emit commandExecuted("about");
    }});
}

void CommandPalette::addCommand(const Command& cmd) {
    m_commandMap[cmd.id] = cmd;
    QListWidgetItem* item = new QListWidgetItem(cmd.icon + "  " + cmd.name);
    item->setData(Qt::UserRole, cmd.id);
    m_resultsList->addItem(item);
}

void CommandPalette::clearCommands() {
    m_commandMap.clear();
    m_resultsList->clear();
}

void CommandPalette::setFilter(const QString& filter) {
    m_searchInput->setText(filter);
    onTextChanged(filter);
}

void CommandPalette::selectFirst() {
    if (m_resultsList->count() > 0) {
        m_resultsList->setCurrentRow(0);
    }
}

void CommandPalette::selectPrevious() {
    int current = m_resultsList->currentRow();
    if (current > 0) {
        m_resultsList->setCurrentRow(current - 1);
    } else if (m_resultsList->count() > 0) {
        m_resultsList->setCurrentRow(m_resultsList->count() - 1);
    }
}

void CommandPalette::selectNext() {
    int current = m_resultsList->currentRow();
    if (current >= 0 && current < m_resultsList->count() - 1) {
        m_resultsList->setCurrentRow(current + 1);
    } else if (m_resultsList->count() > 0) {
        m_resultsList->setCurrentRow(0);
    }
}

void CommandPalette::executeSelected() {
    int row = m_resultsList->currentRow();
    if (row >= 0) {
        QListWidgetItem* item = m_resultsList->item(row);
        QString commandId = item->data(Qt::UserRole).toString();
        emit commandExecuted(commandId);
        close();
    }
}

void CommandPalette::onTextChanged(const QString& text) {
    QString filter = text.toLower();
    
    for (int i = 0; i < m_resultsList->count(); i++) {
        QListWidgetItem* item = m_resultsList->item(i);
        QString itemName = item->text().toLower();
        
        if (filter.isEmpty() || itemName.contains(filter)) {
            item->setHidden(false);
        } else {
            item->setHidden(true);
        }
    }
    
    // Auto-select first visible item
    for (int i = 0; i < m_resultsList->count(); i++) {
        QListWidgetItem* item = m_resultsList->item(i);
        if (!item->isHidden()) {
            m_resultsList->setCurrentRow(i);
            break;
        }
    }
}

void CommandPalette::onReturnPressed() {
    executeSelected();
}

void CommandPalette::onItemDoubleClicked(QListWidgetItem* item) {
    Q_UNUSED(item);
    executeSelected();
}

void CommandPalette::onItemClicked(QListWidgetItem* item) {
    Q_UNUSED(item);
}

void CommandPalette::updateSelection(int row) {
    Q_UNUSED(row);
    m_selectedIndex = m_resultsList->currentRow();
}

void CommandPalette::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Escape) {
        emit escapePressed();
        close();
    } else if (event->key() == Qt::Key_Down) {
        selectNext();
    } else if (event->key() == Qt::Key_Up) {
        selectPrevious();
    } else if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        executeSelected();
    } else {
        QWidget::keyPressEvent(event);
    }
}

void CommandPalette::focusOutEvent(QFocusEvent* event) {
    Q_UNUSED(event);
    if (m_showOnFocus) {
        // Keep focus
        m_searchInput->setFocus();
    }
}

void CommandPalette::closeEvent(QCloseEvent* event) {
    Q_UNUSED(event);
    emit escapePressed();
}

void CommandPalette::show() {
    // Center on primary screen
    QRect screen = QApplication::primaryScreen()->geometry();
    move(screen.center() - rect().center());
    
    QWidget::show();
    m_searchInput->setFocus();
    m_searchInput->selectAll();
    m_closeTimer->stop();
}

void CommandPalette::closeTimerExpired() {
    hide();
}

void CommandPalette::hide() {
    QWidget::hide();
}

bool CommandPalette::isVisible() const {
    return QWidget::isVisible();
}

void CommandPalette::setColors(const QString& background, const QString& foreground,
                                const QString& selection, const QString& accent) {
    Q_UNUSED(background);
    Q_UNUSED(foreground);
    Q_UNUSED(selection);
    Q_UNUSED(accent);
    // Could update stylesheets here
}