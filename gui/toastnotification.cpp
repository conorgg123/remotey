#include "toastnotification.h"
#include <QApplication>
#include <QScreen>
#include <QMouseEvent>
#include <QPainter>
#include <QFontMetrics>
#include <QVBoxLayout>
#include <QEasingCurve>

ToastNotification::ToastNotification(QWidget *parent)
    : QWidget(parent)
    , m_maxVisible(3)
    , m_toastHeight(60)
    , m_spacing(8)
{
    m_successBg = QColor("#10b981");
    m_errorBg = QColor("#ef4444");
    m_warningBg = QColor("#f59e0b");
    m_infoBg = QColor("#3b82f6");
    m_textColor = QColor("#ffffff");

    setWindowFlags(Qt::FramelessWindowHint | Qt::Tool | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground, false);
    setFixedSize(350, m_toastHeight);
    setStyleSheet("background-color: transparent; border: none;");

    setupUI();
    m_animation = new QPropertyAnimation(this, "geometry", this);
    m_animation->setDuration(300);
    m_animation->setEasingCurve(QEasingCurve::OutCubic);

    m_closeTimer = new QTimer(this);
    m_closeTimer->setSingleShot(true);
    connect(m_closeTimer, SIGNAL(timeout()), this, SLOT(animateOut()));
}

ToastNotification::~ToastNotification() {}

void ToastNotification::setupUI() {
    m_container = new QWidget(this);
    m_container->setStyleSheet("background-color: rgba(30, 41, 59, 230); border-radius: 8px;");

    QHBoxLayout* layout = new QHBoxLayout(m_container);
    layout->setContentsMargins(16, 12, 16, 12);
    layout->setSpacing(12);

    m_iconLabel = new QLabel(this);
    m_iconLabel->setFixedSize(24, 24);
    layout->addWidget(m_iconLabel);

    m_messageLabel = new QLabel(this);
    m_messageLabel->setWordWrap(true);
    m_messageLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    m_messageLabel->setStyleSheet("color: #ffffff; font-size: 11pt;");
    layout->addWidget(m_messageLabel, 1);

    m_closeBtn = new QPushButton(this);
    m_closeBtn->setText("×");
    m_closeBtn->setFixedSize(24, 24);
    m_closeBtn->setStyleSheet("background: transparent; border: none; color: #94a3b8; font-size: 18px;");
    connect(m_closeBtn, SIGNAL(clicked()), this, SLOT(onCloseClicked()));
    layout->addWidget(m_closeBtn);

    layout->setAlignment(Qt::AlignVCenter);
}

void ToastNotification::show(const QString& message, ToastType type, int duration) {
    setProperty("message", message);
    m_messageLabel->setText(message);

    // Set icon based on type
    QString icon;
    QColor iconColor;
    switch (type) {
        case ToastType::Success:
            icon = "✅";
            iconColor = QColor("#10b981");
            break;
        case ToastType::Error:
            icon = "❌";
            iconColor = QColor("#ef4444");
            break;
        case ToastType::Warning:
            icon = "⚠️";
            iconColor = QColor("#f59e0b");
            break;
        case ToastType::Info:
        default:
            icon = "ℹ️";
            iconColor = QColor("#3b82f6");
            break;
    }
    m_iconLabel->setText(icon);
    m_iconLabel->setStyleSheet(QString("color: %1; font-size: 20px;").arg(iconColor.name()));

    switch (type) {
        case ToastType::Success: updateStyle(ToastType::Success); break;
        case ToastType::Info: updateStyle(ToastType::Info); break;
        case ToastType::Warning: updateStyle(ToastType::Warning); break;
        case ToastType::Error: updateStyle(ToastType::Error); break;
    }

    // Position toast on the right side of the screen
    QScreen* screen = QApplication::primaryScreen();
    if (screen) {
        move(screen->geometry().right() - width() - 20,
             screen->geometry().top() + 20 + (m_queue.size() * (m_toastHeight + m_spacing)));
    } else {
        move(100, 100);
    }

    QWidget::show();
    raise();
    activateWindow();

    m_closeTimer->start(duration);
}

void ToastNotification::showSuccess(const QString& message, int duration) {
    show(message, ToastType::Success, duration);
}

void ToastNotification::showError(const QString& message, int duration) {
    show(message, ToastType::Error, duration);
}

void ToastNotification::showWarning(const QString& message, int duration) {
    show(message, ToastType::Warning, duration);
}

void ToastNotification::showInfo(const QString& message, int duration) {
    show(message, ToastType::Info, duration);
}

void ToastNotification::clear() {
    m_queue.clear();
}

void ToastNotification::setMaxVisible(int max) {
    m_maxVisible = max;
}

void ToastNotification::setColors(const QString& successBg, const QString& errorBg,
                                   const QString& warningBg, const QString& infoBg,
                                   const QString& textColor) {
    m_successBg = QColor(successBg);
    m_errorBg = QColor(errorBg);
    m_warningBg = QColor(warningBg);
    m_infoBg = QColor(infoBg);
    m_textColor = QColor(textColor);
}

void ToastNotification::updateStyle(ToastType type) {
    QColor bg;
    switch (type) {
        case ToastType::Success: bg = m_successBg; break;
        case ToastType::Error: bg = m_errorBg; break;
        case ToastType::Warning: bg = m_warningBg; break;
        case ToastType::Info: bg = m_infoBg; break;
    }

    QString style = QString(
        "background-color: rgb(%1, %2, %3); "
        "color: rgb(%4, %5, %6); "
        "border-radius: 8px;"
    ).arg(bg.red()).arg(bg.green()).arg(bg.blue())
      .arg(m_textColor.red()).arg(m_textColor.green()).arg(m_textColor.blue());

    setStyleSheet(style);
}

void ToastNotification::animateOut() {
    QRect startGeom = geometry();
    QRect endGeom = startGeom;
    endGeom.setRight(startGeom.right() - 100);

    m_animation->setStartValue(startGeom);
    m_animation->setEndValue(endGeom);
    m_animation->start();

    connect(m_animation, SIGNAL(finished()), this, SLOT(onAnimationFinished()));
}

void ToastNotification::queueNext() {
    if (!m_queue.isEmpty()) {
        QString message = m_queue.dequeue();
        show(message, ToastType::Info, 3000);
    }
}

void ToastNotification::onCloseClicked() {
    emit toastClosed(property("message").toString());
    animateOut();
}

void ToastNotification::onAnimationFinished() {
    hide();
    deleteLater();
}

void ToastNotification::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        emit toastClicked(property("message").toString());
    }
    QWidget::mousePressEvent(event);
}