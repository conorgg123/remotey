#include "theme.h"

Theme::ThemeType Theme::s_currentTheme = Theme::ThemeType::DARK;

Theme::Theme() {}
Theme::~Theme() {}

Theme::ThemeType Theme::currentTheme() { return s_currentTheme; }

void Theme::setCurrentTheme(Theme::ThemeType theme) {
    s_currentTheme = theme;
}

QString Theme::themeName(Theme::ThemeType theme) {
    switch (theme) {
        case ThemeType::DARK: return "Dark";
        case ThemeType::LIGHT: return "Light";
        case ThemeType::OCEAN: return "Ocean";
        case ThemeType::FOREST: return "Forest";
        case ThemeType::MIDNIGHT: return "Midnight";
        case ThemeType::SUNSET: return "Sunset";
        case ThemeType::MONOKAI: return "Monokai";
        case ThemeType::NORD: return "Nord";
        default: return "Dark";
    }
}

QColor Theme::primaryColor(Theme::ThemeType theme) {
    switch (theme) {
        case ThemeType::DARK: return QColor("#3b82f6");
        case ThemeType::LIGHT: return QColor("#2563eb");
        case ThemeType::OCEAN: return QColor("#0ea5e9");
        case ThemeType::FOREST: return QColor("#22c55e");
        case ThemeType::MIDNIGHT: return QColor("#6366f1");
        case ThemeType::SUNSET: return QColor("#f97316");
        case ThemeType::MONOKAI: return QColor("#ff6188");
        case ThemeType::NORD: return QColor("#88c0d0");
        default: return QColor("#3b82f6");
    }
}

QColor Theme::secondaryColor(Theme::ThemeType theme) {
    switch (theme) {
        case ThemeType::DARK: return QColor("#1d4ed8");
        case ThemeType::LIGHT: return QColor("#1e40af");
        case ThemeType::OCEAN: return QColor("#0284c7");
        case ThemeType::FOREST: return QColor("#16a34a");
        case ThemeType::MIDNIGHT: return QColor("#4f46e5");
        case ThemeType::SUNSET: return QColor("#ea580c");
        case ThemeType::MONOKAI: return QColor("#fb856d");
        case ThemeType::NORD: return QColor("#5e81ac");
        default: return QColor("#1d4ed8");
    }
}

QColor Theme::accentColor(Theme::ThemeType theme) {
    switch (theme) {
        case ThemeType::DARK: return QColor("#60a5fa");
        case ThemeType::LIGHT: return QColor("#60a5fa");
        case ThemeType::OCEAN: return QColor("#38bdf8");
        case ThemeType::FOREST: return QColor("#4ade80");
        case ThemeType::MIDNIGHT: return QColor("#818cf8");
        case ThemeType::SUNSET: return QColor("#fb923c");
        case ThemeType::MONOKAI: return QColor("#ff966c");
        case ThemeType::NORD: return QColor("#88c0d0");
        default: return QColor("#60a5fa");
    }
}

QColor Theme::backgroundColor(Theme::ThemeType theme) {
    switch (theme) {
        case ThemeType::DARK: return QColor("#0f172a");
        case ThemeType::LIGHT: return QColor("#f8fafc");
        case ThemeType::OCEAN: return QColor("#0c1929");
        case ThemeType::FOREST: return QColor("#0a1f0d");
        case ThemeType::MIDNIGHT: return QColor("#0d1117");
        case ThemeType::SUNSET: return QColor("#1a0f0a");
        case ThemeType::MONOKAI: return QColor("#282a36");
        case ThemeType::NORD: return QColor("#2e3440");
        default: return QColor("#0f172a");
    }
}

QColor Theme::surfaceColor(Theme::ThemeType theme) {
    switch (theme) {
        case ThemeType::DARK: return QColor("#1e293b");
        case ThemeType::LIGHT: return QColor("#ffffff");
        case ThemeType::OCEAN: return QColor("#13253a");
        case ThemeType::FOREST: return QColor("#112d18");
        case ThemeType::MIDNIGHT: return QColor("#161b22");
        case ThemeType::SUNSET: return QColor("#25120a");
        case ThemeType::MONOKAI: return QColor("#343746");
        case ThemeType::NORD: return QColor("#3b4252");
        default: return QColor("#1e293b");
    }
}

QColor Theme::textColor(Theme::ThemeType theme) {
    switch (theme) {
        case ThemeType::DARK: return QColor("#f1f5f9");
        case ThemeType::LIGHT: return QColor("#0f172a");
        case ThemeType::OCEAN: return QColor("#e2e8f0");
        case ThemeType::FOREST: return QColor("#e2e8f0");
        case ThemeType::MIDNIGHT: return QColor("#e6edf3");
        case ThemeType::SUNSET: return QColor("#f1f5f9");
        case ThemeType::MONOKAI: return QColor("#f8f8f2");
        case ThemeType::NORD: return QColor("#d8dee9");
        default: return QColor("#f1f5f9");
    }
}

QColor Theme::textMutedColor(Theme::ThemeType theme) {
    switch (theme) {
        case ThemeType::DARK: return QColor("#94a3b8");
        case ThemeType::LIGHT: return QColor("#64748b");
        case ThemeType::OCEAN: return QColor("#94a3b8");
        case ThemeType::FOREST: return QColor("#94a3b8");
        case ThemeType::MIDNIGHT: return QColor("#8b949e");
        case ThemeType::SUNSET: return QColor("#94a3b8");
        case ThemeType::MONOKAI: return QColor("#6272a4");
        case ThemeType::NORD: return QColor("#a8b1c1");
        default: return QColor("#94a3b8");
    }
}

QColor Theme::successColor(Theme::ThemeType theme) {
    switch (theme) {
        case ThemeType::DARK: return QColor("#10b981");
        case ThemeType::LIGHT: return QColor("#059669");
        case ThemeType::OCEAN: return QColor("#10b981");
        case ThemeType::FOREST: return QColor("#22c55e");
        case ThemeType::MIDNIGHT: return QColor("#34d399");
        case ThemeType::SUNSET: return QColor("#10b981");
        case ThemeType::MONOKAI: return QColor("#a3e635");
        case ThemeType::NORD: return QColor("#a3be8c");
        default: return QColor("#10b981");
    }
}

QColor Theme::warningColor(Theme::ThemeType theme) {
    switch (theme) {
        case ThemeType::DARK: return QColor("#f59e0b");
        case ThemeType::LIGHT: return QColor("#d97706");
        case ThemeType::OCEAN: return QColor("#f59e0b");
        case ThemeType::FOREST: return QColor("#f59e0b");
        case ThemeType::MIDNIGHT: return QColor("#fbbf24");
        case ThemeType::SUNSET: return QColor("#f59e0b");
        case ThemeType::MONOKAI: return QColor("#f1fa8c");
        case ThemeType::NORD: return QColor("#ebcb8b");
        default: return QColor("#f59e0b");
    }
}

QColor Theme::errorColor(Theme::ThemeType theme) {
    switch (theme) {
        case ThemeType::DARK: return QColor("#ef4444");
        case ThemeType::LIGHT: return QColor("#dc2626");
        case ThemeType::OCEAN: return QColor("#ef4444");
        case ThemeType::FOREST: return QColor("#ef4444");
        case ThemeType::MIDNIGHT: return QColor("#f87171");
        case ThemeType::SUNSET: return QColor("#ef4444");
        case ThemeType::MONOKAI: return QColor("#ff6188");
        case ThemeType::NORD: return QColor("#bf616a");
        default: return QColor("#ef4444");
    }
}

QColor Theme::primaryColor() const { return primaryColor(s_currentTheme); }
QColor Theme::secondaryColor() const { return secondaryColor(s_currentTheme); }
QColor Theme::accentColor() const { return accentColor(s_currentTheme); }
QColor Theme::backgroundColor() const { return backgroundColor(s_currentTheme); }
QColor Theme::surfaceColor() const { return surfaceColor(s_currentTheme); }
QColor Theme::textColor() const { return textColor(s_currentTheme); }
QColor Theme::textMutedColor() const { return textMutedColor(s_currentTheme); }
QColor Theme::successColor() const { return successColor(s_currentTheme); }
QColor Theme::warningColor() const { return warningColor(s_currentTheme); }
QColor Theme::errorColor() const { return errorColor(s_currentTheme); }

QString Theme::getStyleSheet(Theme::ThemeType theme) const {
    QColor bg = backgroundColor(theme);
    QColor surface = surfaceColor(theme);
    QColor text = textColor(theme);
    QColor primary = primaryColor(theme);
    QColor secondary = secondaryColor(theme);
    QColor accent = accentColor(theme);
    QColor success = successColor(theme);
    QColor warning = warningColor(theme);
    QColor error = errorColor(theme);

    QString styleSheet =
        "QApplication { background-color: rgb(%1, %2, %3); color: rgb(%4, %5, %6); font-size: 10pt; } "
        "QWidget { background-color: rgb(%1, %2, %3); color: rgb(%4, %5, %6); } "
        "QMainWindow { background-color: rgb(%1, %2, %3); } "
        "QMenuBar { background-color: rgb(%7, %8, %9); color: rgb(%4, %5, %6); padding: 4px; } "
        "QMenuBar::item { background-color: transparent; padding: 4px 8px; border-radius: 4px; } "
        "QMenuBar::item:selected { background-color: rgb(%7, %8, %9); } "
        "QMenu { background-color: rgb(%7, %8, %9); color: rgb(%4, %5, %6); border: 1px solid rgb(%1, %2, %3); } "
        "QMenu::item { padding: 6px 20px; } "
        "QMenu::item:selected { background-color: rgb(%7, %8, %9); } "
        "QPushButton { background-color: rgb(%7, %8, %9); color: rgb(%4, %5, %6); border: none; padding: 8px 16px; border-radius: 6px; font-weight: 500; } "
        "QPushButton:hover { background-color: rgb(%1, %2, %3); } "
        "QPushButton:pressed { background-color: rgb(%4, %5, %6); } "
        "QPushButton:disabled { background-color: rgb(%7, %8, %9); color: rgb(%1, %2, %3); } "
        "QPushButton:primary { background-color: rgb(%4, %5, %6); color: #ffffff; } "
        "QPushButton:primary:hover { background-color: rgb(%7, %8, %9); } "
        "QPushButton:danger { background-color: rgb(%1, %2, %3); color: #ffffff; } "
        "QPushButton:danger:hover { background-color: rgb(%4, %5, %6); } "
        "QLineEdit { background-color: rgb(%7, %8, %9); color: rgb(%4, %5, %6); border: 1px solid rgb(%1, %2, %3); border-radius: 6px; padding: 6px 10px; } "
        "QLineEdit:focus { border: 1px solid rgb(%4, %5, %6); } "
        "QLineEdit:disabled { background-color: rgb(%7, %8, %9); color: rgb(%1, %2, %3); } "
        "QTextEdit, QPlainTextEdit { background-color: rgb(%7, %8, %9); color: rgb(%4, %5, %6); border: 1px solid rgb(%1, %2, %3); border-radius: 6px; padding: 6px; } "
        "QTextEdit:focus, QPlainTextEdit:focus { border: 1px solid rgb(%4, %5, %6); } "
        "QComboBox { background-color: rgb(%7, %8, %9); color: rgb(%4, %5, %6); border: 1px solid rgb(%1, %2, %3); border-radius: 6px; padding: 6px 10px; } "
        "QComboBox:hover { border: 1px solid rgb(%4, %5, %6); } "
        "QComboBox::drop-down { border: none; width: 30px; } "
        "QComboBox::down-arrow { width: 12px; height: 12px; } "
        "QComboBox QAbstractItemView { background-color: rgb(%7, %8, %9); color: rgb(%4, %5, %6); border: 1px solid rgb(%1, %2, %3); selection-background-color: rgb(%7, %8, %9); } "
        "QCheckBox { space: 8px; } "
        "QCheckBox::indicator { width: 18px; height: 18px; border-radius: 4px; background-color: rgb(%7, %8, %9); border: 1px solid rgb(%1, %2, %3); } "
        "QCheckBox::indicator:checked { background-color: rgb(%4, %5, %6); border: 1px solid rgb(%4, %5, %6); } "
        "QCheckBox::indicator:hover { border: 1px solid rgb(%4, %5, %6); } "
        "QRadioButton { space: 8px; } "
        "QRadioButton::indicator { width: 18px; height: 18px; border-radius: 9px; background-color: rgb(%7, %8, %9); border: 1px solid rgb(%1, %2, %3); } "
        "QRadioButton::indicator:checked { background-color: rgb(%4, %5, %6); border: 2px solid rgb(%4, %5, %6); } "
        "QRadioButton::indicator:hover { border: 1px solid rgb(%4, %5, %6); } "
        "QGroupBox { font-weight: 600; border: 1px solid rgb(%1, %2, %3); border-radius: 8px; margin-top: 12px; padding-top: 12px; margin-left: 10px; } "
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 6px; } "
        "QTabWidget::pane { border: 1px solid rgb(%1, %2, %3); border-radius: 8px; } "
        "QTabBar::tab { background-color: rgb(%7, %8, %9); color: rgb(%1, %2, %3); padding: 10px 20px; margin-right: 2px; border-top-left-radius: 6px; border-top-right-radius: 6px; } "
        "QTabBar::tab:selected { background-color: rgb(%7, %8, %9); color: rgb(%4, %5, %6); } "
        "QTabBar::tab:!selected { margin-top: 2px; } "
        "QTabBar::tab:hover:!selected { background-color: rgb(%1, %2, %3); } "
        "QListWidget, QListWidget::item { background-color: transparent; color: rgb(%4, %5, %6); } "
        "QListWidget::item:hover { background-color: rgb(%1, %2, %3); border-radius: 4px; } "
        "QListWidget::item:selected { background-color: rgb(%7, %8, %9); } "
        "QListWidget::item:selected:hover { background-color: rgb(%1, %2, %3); } "
        "QScrollBar:vertical { background-color: rgb(%1, %2, %3); width: 10px; margin: 0px; } "
        "QScrollBar::handle:vertical { background-color: rgb(%1, %2, %3); border-radius: 5px; min-height: 20px; } "
        "QScrollBar::handle:vertical:hover { background-color: rgb(%4, %5, %6); } "
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; } "
        "QScrollBar:horizontal { background-color: rgb(%1, %2, %3); height: 10px; margin: 0px; } "
        "QScrollBar::handle:horizontal { background-color: rgb(%1, %2, %3); border-radius: 5px; min-width: 20px; } "
        "QScrollBar::handle:horizontal:hover { background-color: rgb(%4, %5, %6); } "
        "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0px; } "
        "QSlider::groove:horizontal { background-color: rgb(%1, %2, %3); height: 6px; border-radius: 3px; } "
        "QSlider::handle:horizontal { background-color: rgb(%4, %5, %6); width: 14px; height: 14px; margin: -4px 0px; border-radius: 7px; } "
        "QSlider::handle:horizontal:hover { background-color: rgb(%7, %8, %9); } "
        "QSlider::sub-page:horizontal { background-color: rgb(%4, %5, %6); border-radius: 3px; } "
        "QProgressBar { background-color: rgb(%1, %2, %3); border: none; border-radius: 4px; text-align: center; } "
        "QProgressBar::chunk { background-color: rgb(%4, %5, %6); border-radius: 4px; } "
        "QLabel { color: rgb(%4, %5, %6); } "
        "QLabel:disabled { color: rgb(%1, %2, %3); } "
        "QLabel#titleLabel { color: rgb(%4, %5, %6); font-weight: 600; font-size: 14pt; } "
        "QStatusBar { background-color: rgb(%7, %8, %9); color: rgb(%1, %2, %3); border-top: 1px solid rgb(%1, %2, %3); } "
        "QToolBar { background-color: rgb(%7, %8, %9); border: none; padding: 4px; spacing: 4px; } "
        "QToolButton { background-color: transparent; color: rgb(%4, %5, %6); border: none; padding: 6px; border-radius: 4px; } "
        "QToolButton:hover { background-color: rgb(%1, %2, %3); } "
        "QToolButton:pressed { background-color: rgb(%7, %8, %9); } "
        "QSplitter::handle { background-color: rgb(%1, %2, %3); } "
        "QSplitter::handle:horizontal { width: 1px; } "
        "QSplitter::handle:vertical { height: 1px; } "
        "QDialogButtonBox QPushButton { min-width: 80px; } "
        "QTableWidget, QTableWidget::item { background-color: transparent; color: rgb(%4, %5, %6); } "
        "QTableWidget::item:hover { background-color: rgb(%1, %2, %3); } "
        "QTableWidget::item:selected { background-color: rgb(%7, %8, %9); } "
        "QHeaderView::section { background-color: rgb(%7, %8, %9); color: rgb(%4, %5, %6); padding: 8px; border: none; border-bottom: 1px solid rgb(%1, %2, %3); } "
        "QSpinBox, QDoubleSpinBox { background-color: rgb(%7, %8, %9); color: rgb(%4, %5, %6); border: 1px solid rgb(%1, %2, %3); border-radius: 6px; padding: 6px; } "
        "QSpinBox:focus, QDoubleSpinBox:focus { border: 1px solid rgb(%4, %5, %6); } "
        "QDateEdit, QTimeEdit, QDateTimeEdit { background-color: rgb(%7, %8, %9); color: rgb(%4, %5, %6); border: 1px solid rgb(%1, %2, %3); border-radius: 6px; padding: 6px; } "
        "QDateEdit:focus, QTimeEdit:focus, QDateTimeEdit:focus { border: 1px solid rgb(%4, %5, %6); } "
        "QCalendarWidget QToolButton { color: rgb(%4, %5, %6); } "
        "QCalendarWidget QSpinBox { color: rgb(%4, %5, %6); } "
        "QCalendarWidget QTableView { color: rgb(%4, %5, %6); } "
        "QCalendarWidget QHeaderView { background-color: rgb(%7, %8, %9); } "
        "QCalendarWidget QHeaderView::section { border: none; } "
        "QMessageBox QPushButton { min-width: 80px; } "
        "QMessageBox QLabel { color: rgb(%4, %5, %6); } "
        "QMessageBox QPushButton#qt_button_ok { background-color: rgb(%4, %5, %6); color: #ffffff; } "
        "QMessageBox QPushButton#qt_button_ok:hover { background-color: rgb(%7, %8, %9); } "
        "QMessageBox QPushButton#qt_button_cancel { background-color: rgb(%1, %2, %3); color: rgb(%4, %5, %6); } "
        "QMessageBox QPushButton#qt_button_cancel:hover { background-color: rgb(%7, %8, %9); } "
        "QScrollArea { border: none; } "
        "QFrame { background-color: transparent; } "
        "QFrame#panelFrame { background-color: rgb(%7, %8, %9); border-radius: 8px; } "
        "QFrame#cardFrame { background-color: rgb(%7, %8, %9); border-radius: 8px; border: 1px solid rgb(%1, %2, %3); } "
        "QFrame#sidebarFrame { background-color: rgb(%7, %8, %9); border-right: 1px solid rgb(%1, %2, %3); } "
        "QFrame#statusBarFrame { background-color: rgb(%7, %8, %9); border-top: 1px solid rgb(%1, %2, %3); } "
        "QFrame#graphFrame { background-color: rgb(%7, %8, %9); border-radius: 8px; border: 1px solid rgb(%1, %2, %3); } "
        "QFrame#terminalFrame { background-color: #0d1117; border-radius: 8px; border: 1px solid rgb(%1, %2, %3); } "
        "QFrame#modelCardFrame { background-color: rgb(%7, %8, %9); border-radius: 8px; border: 1px solid rgb(%1, %2, %3); } "
        "QFrame#benchmarkFrame { background-color: rgb(%7, %8, %9); border-radius: 8px; border: 1px solid rgb(%1, %2, %3); } "
        "QFrame#connectionFrame { background-color: rgb(%7, %8, %9); border-radius: 8px; border: 1px solid rgb(%1, %2, %3); } "
        "QFrame#settingsFrame { background-color: rgb(%7, %8, %9); border-radius: 8px; border: 1px solid rgb(%1, %2, %3); } "
        "QFrame#integrationFrame { background-color: rgb(%7, %8, %9); border-radius: 8px; border: 1px solid rgb(%1, %2, %3); } "
        "QFrame#remoteFrame { background-color: rgb(%7, %8, %9); border-radius: 8px; border: 1px solid rgb(%1, %2, %3); } "
        "QFrame#analyticsFrame { background-color: rgb(%7, %8, %9); border-radius: 8px; border: 1px solid rgb(%1, %2, %3); } "
        "QFrame#quickActionsFrame { background-color: rgb(%7, %8, %9); border-radius: 8px; border: 1px solid rgb(%1, %2, %3); } "
        "QFrame#commandPaletteFrame { background-color: rgb(%1, %2, %3); border: 1px solid rgb(%4, %5, %6); border-radius: 8px; } "
        "QFrame#toastFrame { background-color: rgb(%7, %8, %9); border-radius: 6px; border: 1px solid rgb(%4, %5, %6); } "
        "QFrame#sidebarButtonFrame { background-color: transparent; border-radius: 6px; } "
        "QFrame#sidebarButtonFrame:hover { background-color: rgb(%1, %2, %3); } "
        "QFrame#sidebarButtonFrame:selected { background-color: rgb(%7, %8, %9); } "
        "QFrame#sidebarButtonFrame:selected:hover { background-color: rgb(%1, %2, %3); } "
        "QFrame#sidebarButtonFrame:active { background-color: rgb(%4, %5, %6); } "
        "QFrame#sidebarButtonFrame:disabled { background-color: transparent; } "
        "QFrame#sidebarButtonFrame:checked { background-color: rgb(%7, %8, %9); } "
        "QFrame#sidebarButtonFrame:checked:hover { background-color: rgb(%1, %2, %3); } "
        "QFrame#sidebarButtonFrame:checked:active { background-color: rgb(%4, %5, %6); } ";

    return styleSheet
        .arg(bg.red()).arg(bg.green()).arg(bg.blue())
        .arg(text.red()).arg(text.green()).arg(text.blue())
        .arg(surface.red()).arg(surface.green()).arg(surface.blue());
}