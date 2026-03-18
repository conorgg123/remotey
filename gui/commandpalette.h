#ifndef COMMANDPALETTE_H
#define COMMANDPALETTE_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QLabel>
#include <QKeyEvent>
#include <QCloseEvent>
#include <QTimer>
#include <QMap>
#include <QStringList>
#include <QRegularExpression>
#include <QFrame>
#include <functional>

struct Command {
    QString id;
    QString name;
    QString description;
    QString icon;
    std::function<void()> action;
};

class CommandPalette : public QWidget
{
    Q_OBJECT

public:
    explicit CommandPalette(QWidget *parent = nullptr);
    ~CommandPalette();

    void show();
    void hide();
    bool isVisible() const;
    void addCommand(const Command& cmd);
    void clearCommands();
    void setFilter(const QString& filter);
    void selectFirst();
    void selectPrevious();
    void selectNext();
    void executeSelected();
    void populateCommands();

    void setColors(const QString& background, const QString& foreground,
                   const QString& selection, const QString& accent);

signals:
    void commandExecuted(const QString& commandId);
    void escapePressed();

public slots:
    void onTextChanged(const QString& text);
    void updateSelection(int row);
    void onReturnPressed();

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void focusOutEvent(QFocusEvent* event) override;
    void closeEvent(QCloseEvent* event) override;

private slots:
    void onItemDoubleClicked(QListWidgetItem* item);
    void onItemClicked(QListWidgetItem* item);
    void closeTimerExpired();

private:
    void setupUI();
    void updateFilter();
    void highlightMatches();
    void updateSelection();

    QWidget* m_mainWidget;
    QVBoxLayout* m_mainLayout;
    QHBoxLayout* m_inputLayout;
    QLineEdit* m_searchInput;
    QLabel* m_searchLabel;
    QLabel* m_shortcutLabel;
    QListWidget* m_resultsList;
    QFrame* m_divider;
    QLabel* m_infoLabel;
    QTimer* m_closeTimer;

    QStringList m_commands;
    QMap<QString, Command> m_commandMap;
    QList<QListWidgetItem*> m_filteredItems;
    int m_selectedIndex;
    bool m_showOnFocus;
};

#endif // COMMANDPALETTE_H