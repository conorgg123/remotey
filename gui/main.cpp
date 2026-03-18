#include <QApplication>
#include <QStyleFactory>
#include <QFont>
#include <QScreen>
#include <QGuiApplication>
#include <QFile>
#include <QTextStream>
#include <QTimer>
#include "mainwindow.h"

// Debug log file
static QFile debugLogFile("/tmp/llama-desktop-debug.log");

// Custom message handler to capture all qDebug output
static void debugMessageHandler(QtMsgType type, const QMessageLogContext& context, const QString& msg)
{
    QString messageType;
    switch (type) {
        case QtDebugMsg: messageType = "DEBUG"; break;
        case QtInfoMsg: messageType = "INFO"; break;
        case QtWarningMsg: messageType = "WARN"; break;
        case QtCriticalMsg: messageType = "CRIT"; break;
        case QtFatalMsg: messageType = "FATAL"; break;
    }
    
    // Always write to file
    if (debugLogFile.isOpen()) {
        QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz");
        QTextStream out(&debugLogFile);
        out << QString("[%1] [%2] %3\n").arg(timestamp).arg(messageType).arg(msg);
        out.flush();
    }
    
    // Also print to console
    QString fullMsg = QString("[%1] %2").arg(messageType).arg(msg);
    fprintf(stderr, "%s\n", qPrintable(fullMsg));
    fflush(stderr);
}

int main(int argc, char *argv[])
{
    // Open debug log file BEFORE creating QApplication
    if (debugLogFile.open(QIODevice::WriteOnly | QIODevice::Append)) {
        QTextStream out(&debugLogFile);
        out << "========================================\n";
        out << "LlamaTime Desktop v2.0.0 - Debug Log\n";
        out << "========================================\n";
        out << "Qt version: " << qVersion() << "\n";
        out << "Display: " << qgetenv("DISPLAY") << "\n";
        out << "Wayland: " << qgetenv("WAYLAND_DISPLAY") << "\n";
        out << "Command line: ";
        for (int i = 0; i < argc; i++) {
            out << argv[i] << " ";
        }
        out << "\n\n";
        out.flush();
    }
    
    // Set custom message handler
    qInstallMessageHandler(debugMessageHandler);
    
    qDebug() << "=== LlamaTime Desktop Starting ===";
    qDebug() << "Qt version:" << qVersion();
    qDebug() << "Display:" << qgetenv("DISPLAY");
    qDebug() << "Wayland:" << qgetenv("WAYLAND_DISPLAY");
    
    // Check if we're in a headless environment
    bool hasDisplay = false;
    if (!qgetenv("DISPLAY").isEmpty() || !qgetenv("WAYLAND_DISPLAY").isEmpty()) {
        hasDisplay = true;
    }
    
    if (!hasDisplay) {
        qDebug() << "No display found. This application requires a display to run.";
        qDebug() << "To run in a headless environment, use Xvfb:";
        qDebug() << "  Xvfb :99 -screen 0 1024x768x24 &";
        qDebug() << "  DISPLAY=:99 ./llama-desktop";
        qDebug() << "Debug log: /tmp/llama-desktop-debug.log";
        return 0;
    }
    
    qDebug() << "Display found, creating QApplication...";
    QApplication app(argc, argv);
    app.setApplicationName("LlamaTime Desktop");
    app.setApplicationVersion("2.0.0");
    app.setOrganizationName("LlamaTime");
    
    qDebug() << "Setting Fusion style...";
    // Use Fusion style for cross-platform consistent look
    app.setStyle(QStyleFactory::create("Fusion"));
    
    qDebug() << "Setting default font...";
    // Set default font
    QFont font("Segoe UI", 10);
    font.setStyleHint(QFont::SansSerif);
    app.setFont(font);
    
    qDebug() << "Creating MainWindow...";
    MainWindow window;
    
    qDebug() << "Showing window...";
    window.show();
    
    qDebug() << "Starting event loop...";
    qDebug() << "Debug log file: /tmp/llama-desktop-debug.log";
    
    return app.exec();
}
    
