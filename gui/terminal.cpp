#include "terminal.h"
#include <QKeyEvent>
#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QScrollBar>
#include <QTextCursor>
#include <QTimer>
#include <QProcess>
#include <QFont>
#include <QResizeEvent>
#include <QClipboard>

Terminal::Terminal(QWidget *parent)
    : QWidget(parent)
    , m_running(false)
{
    setStyleSheet("background-color: rgb(13, 17, 23); color: rgb(241, 245, 249);");
    setupUI();
}

Terminal::~Terminal() {}

void Terminal::setupUI() {
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);
    m_mainLayout->setSpacing(0);

    // Output area
    m_output = new QPlainTextEdit(this);
    m_output->setReadOnly(true);
    m_output->setPlaceholderText("Server output will appear here...");
    m_output->setStyleSheet(
        "QPlainTextEdit { "
        "    background-color: rgb(13, 17, 23); "
        "    color: rgb(241, 245, 249); "
        "    font-family: 'Monospace', 'Courier New', monospace; "
        "    font-size: 11pt; "
        "    padding: 8px; "
        "    border: none;"
        "} "
        "QPlainTextEdit::placeholder { "
        "    color: rgb(148, 163, 184);"
        "}"
    );
    m_output->setFont(QFont("Monospace", 11));
    m_mainLayout->addWidget(m_output, 1);

    // Input area
    m_inputLayout = new QHBoxLayout();
    m_inputLayout->setContentsMargins(8, 8, 8, 8);
    m_inputLayout->setSpacing(8);

    m_prompt = "$ ";
    QLabel* promptLabel = new QLabel(m_prompt);
    promptLabel->setStyleSheet("color: rgb(16, 185, 129); font-weight: 600;");
    m_inputLayout->addWidget(promptLabel);

    m_input = new QLineEdit(this);
    m_input->setPlaceholderText("Enter command...");
    m_input->setStyleSheet(
        "QLineEdit { "
        "    background-color: rgb(30, 41, 59); "
        "    color: rgb(241, 245, 249); "
        "    border: 1px solid rgb(51, 65, 85); "
        "    border-radius: 4px; "
        "    padding: 6px 10px; "
        "    font-family: 'Monospace', 'Courier New', monospace; "
        "    font-size: 11pt;"
        "} "
        "QLineEdit:focus { "
        "    border: 1px solid rgb(59, 130, 246);"
        "}"
    );
    m_input->setFont(QFont("Monospace", 11));
    connect(m_input, SIGNAL(returnPressed()), this, SLOT(onReturnPressed()));
    m_inputLayout->addWidget(m_input, 1);

    m_clearButton = new QPushButton("🗑 Clear");
    m_clearButton->setStyleSheet(
        "QPushButton { "
        "    background-color: rgb(51, 65, 85); "
        "    color: rgb(241, 245, 249); "
        "    border: none; "
        "    padding: 6px 12px; "
        "    border-radius: 4px; "
        "    font-size: 10pt;"
        "} "
        "QPushButton:hover { background-color: rgb(71, 85, 105); }"
    );
    connect(m_clearButton, SIGNAL(clicked()), m_output, SLOT(clear()));
    m_inputLayout->addWidget(m_clearButton);

    m_copyButton = new QPushButton("📋 Copy");
    m_copyButton->setStyleSheet(
        "QPushButton { "
        "    background-color: rgb(51, 65, 85); "
        "    color: rgb(241, 245, 249); "
        "    border: none; "
        "    padding: 6px 12px; "
        "    border-radius: 4px; "
        "    font-size: 10pt;"
        "} "
        "QPushButton:hover { background-color: rgb(71, 85, 105); }"
    );
    connect(m_copyButton, SIGNAL(clicked()), this, SLOT(onCopyClicked()));
    m_inputLayout->addWidget(m_copyButton);

    m_mainLayout->addLayout(m_inputLayout);

    // Auto-scroll timer
    m_scrollTimer = new QTimer(this);
    connect(m_scrollTimer, SIGNAL(timeout()), this, SLOT(autoScroll()));
    m_scrollTimer->start(100);
}

void Terminal::appendOutput(const QString& text) {
    QTextCursor cursor(m_output->document());
    cursor.movePosition(QTextCursor::End);

    // Apply color coding using QTextCharFormat
    QTextCharFormat format;
    if (text.contains("error", Qt::CaseInsensitive) || text.contains("failed")) {
        format.setForeground(QColor("#ef4444"));
    } else if (text.contains("warn", Qt::CaseInsensitive)) {
        format.setForeground(QColor("#f59e0b"));
    } else if (text.contains("info", Qt::CaseInsensitive) || text.contains("starting")) {
        format.setForeground(QColor("#3b82f6"));
    } else if (text.contains("success", Qt::CaseInsensitive) || text.contains("ready")) {
        format.setForeground(QColor("#10b981"));
    } else {
        format.setForeground(QColor("#f1f5f9"));
    }

    cursor.insertText(text + "\n", format);
    m_output->setTextCursor(cursor);
}

void Terminal::clear() {
    m_output->clear();
}

void Terminal::setPrompt(const QString& prompt) {
    m_prompt = prompt;
}

void Terminal::setWorkingDirectory(const QString& dir) {
    m_workingDir = dir;
}

void Terminal::start() {
    m_running = true;
    m_input->setFocus();
}

void Terminal::stop() {
    m_running = false;
}

bool Terminal::isRunning() const {
    return m_running;
}

void Terminal::sendCommand(const QString& command) {
    m_input->setText(command);
    onReturnPressed();
}

void Terminal::setColors(const QString& background, const QString& foreground,
                         const QString& selection, const QString& cursor) {
    Q_UNUSED(background);
    Q_UNUSED(foreground);
    Q_UNUSED(selection);
    Q_UNUSED(cursor);
    // Could update stylesheets here
}

void Terminal::onReturnPressed() {
    QString command = m_input->text().trimmed();
    if (command.isEmpty()) {
        return;
    }

    // Add to output
    appendOutput(m_prompt + command);

    // Execute command (for now, just echo)
    // In a real implementation, you would use QProcess to execute the command
    QString response = "Command executed: " + command;
    appendOutput(response);

    m_input->clear();
    m_input->setFocus();

    emit commandExecuted(command);
}

void Terminal::onTextChanged() {
    // Could add auto-complete or other text-based features
}

void Terminal::autoScroll() {
    QScrollBar* scrollbar = m_output->verticalScrollBar();
    scrollbar->setValue(scrollbar->maximum());
}

void Terminal::onCopyClicked() {
    QApplication::clipboard()->setText(m_output->toPlainText());
}

void Terminal::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    emit terminalResized(event->size().width(), event->size().height());
}
