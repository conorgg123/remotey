#ifndef TOASTNOTIFICATION_H
#define TOASTNOTIFICATION_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QTimer>
#include <QQueue>
#include <QString>
#include <QColor>
#include <QFont>
#include <QMouseEvent>

enum class ToastType {
    Success,
    Info,
    Warning,
    Error
};

class ToastNotification : public QWidget
{
    Q_OBJECT

public:
    explicit ToastNotification(QWidget *parent = nullptr);
    ~ToastNotification();

    void show(const QString& message, ToastType type = ToastType::Info, int duration = 3000);
    void showSuccess(const QString& message, int duration = 3000);
    void showError(const QString& message, int duration = 3000);
    void showWarning(const QString& message, int duration = 3000);
    void showInfo(const QString& message, int duration = 3000);
    void clear();
    void setMaxVisible(int max);

    void setColors(const QString& successBg, const QString& errorBg,
                   const QString& warningBg, const QString& infoBg,
                   const QString& textColor);

signals:
    void toastClicked(const QString& message);
    void toastClosed(const QString& message);

public slots:
    void onCloseClicked();
    void onAnimationFinished();

protected:
    void mousePressEvent(QMouseEvent* event) override;

private slots:
    void animateOut();
    void queueNext();

private:
    void setupUI();
    void createToast(const QString& message, ToastType type);
    void updateStyle(ToastType type);
    void updatePosition();

    QLabel* m_iconLabel;
    QLabel* m_messageLabel;
    QPushButton* m_closeBtn;
    QWidget* m_container;
    QVBoxLayout* m_layout;
    QQueue<QString> m_queue;
    QPropertyAnimation* m_animation;
    QTimer* m_closeTimer;
    int m_maxVisible;
    int m_toastHeight;
    int m_spacing;

    QColor m_successBg;
    QColor m_errorBg;
    QColor m_warningBg;
    QColor m_infoBg;
    QColor m_textColor;
};

#endif // TOASTNOTIFICATION_H