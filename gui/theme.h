#ifndef THEME_H
#define THEME_H

#include <QString>
#include <QColor>
#include <QMap>

class Theme
{
public:
    enum class ThemeType {
        DARK,
        LIGHT,
        OCEAN,
        FOREST,
        MIDNIGHT,
        SUNSET,
        MONOKAI,
        NORD
    };

    Theme();
    ~Theme();

    static ThemeType currentTheme();
    static void setCurrentTheme(ThemeType theme);
    static QString themeName(ThemeType theme);

    QString stylesheet() const;
    QString getStyleSheet(ThemeType theme) const;

    QColor primaryColor() const;
    QColor secondaryColor() const;
    QColor accentColor() const;
    QColor backgroundColor() const;
    QColor surfaceColor() const;
    QColor textColor() const;
    QColor textMutedColor() const;
    QColor successColor() const;
    QColor warningColor() const;
    QColor errorColor() const;

    static QColor primaryColor(ThemeType theme);
    static QColor secondaryColor(ThemeType theme);
    static QColor accentColor(ThemeType theme);
    static QColor backgroundColor(ThemeType theme);
    static QColor surfaceColor(ThemeType theme);
    static QColor textColor(ThemeType theme);
    static QColor textMutedColor(ThemeType theme);
    static QColor successColor(ThemeType theme);
    static QColor warningColor(ThemeType theme);
    static QColor errorColor(ThemeType theme);

private:
    static ThemeType s_currentTheme;
};

#endif // THEME_H