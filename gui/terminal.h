#ifndef TERMINAL_H
#define TERMINAL_H

#include <QWidget>
#include <QPlainTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QScrollBar>
#include <QTextCursor>
#include <QTimer>
#include <QProcess>
#include <QFont>

class Terminal : public QWidget
{
    Q_OBJECT

public:
    explicit Terminal(QWidget *parent = nullptr);
    ~Terminal();

    void appendOutput(const QString& text);
    void clear();
    void setPrompt(const QString& prompt);
    void setWorkingDirectory(const QString& dir);
    void start();
    void stop();
    bool isRunning() const;
    void sendCommand(const QString& command);

    void setColors(const QString& background, const QString& foreground,
                   const QString& selection, const QString& cursor);

signals:
    void commandExecuted(const QString& command);
    void terminalResized(int width, int height);

public slots:
    void onCopyClicked();

private slots:
    void onReturnPressed();
    void onTextChanged();
    void autoScroll();

private:
    void setupUI();
    void resizeEvent(QResizeEvent* event) override;

    QPlainTextEdit* m_output;
    QLineEdit* m_input;
    QPushButton* m_clearButton;
    QPushButton* m_copyButton;
    QHBoxLayout* m_inputLayout;
    QVBoxLayout* m_mainLayout;
    QTimer* m_scrollTimer;

    QString m_prompt;
    QString m_workingDir;
    bool m_running;
    QFont m_font;
};

#endif // TERMINAL_H