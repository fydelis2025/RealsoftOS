#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QTimer>
#include <QProcess>
#include <QPropertyAnimation>
#include <QMap>
#include <QVector>
#include <QFrame>
#include <QResizeEvent>
#include "appdatabase.h"

// ============================================================
// AppLauncher: Botão individual de aplicativo (estilo card)
// ============================================================
class AppLauncher : public QPushButton {
    Q_OBJECT
public:
    AppLauncher(const QString &iconPath, const QString &appName,
                const QString &execCommand = QString(),
                const QString &category = QString(),
                QWidget *parent = nullptr);

    QString category() const { return m_category; }
    QString execCommand() const { return m_exec; }

private:
    QString m_category;
    QString m_exec;
    void applyNeonStyle();
};

// ============================================================
// CategoryButton: Botão da sidebar para filtrar categorias
// ============================================================
class CategoryButton : public QPushButton {
    Q_OBJECT
public:
    CategoryButton(const QString &icon, const QString &label,
                   const QString &category = "all",
                   QWidget *parent = nullptr);
    QString category() const { return m_category; }
    void setActive(bool active);

private:
    QString m_category;
};

// ============================================================
// SystemWidget: Mini widget informativo (CPU, RAM, Rede, etc.)
// ============================================================
class SystemWidget : public QFrame {
    Q_OBJECT
public:
    SystemWidget(const QString &title, const QString &value,
                 const QString &unit = "", QWidget *parent = nullptr);
    void updateValue(const QString &value);

private:
    QLabel *m_valueLabel;
    QString m_unit;
};

// ============================================================
// DashboardWindow: Tela principal responsiva
// ============================================================
class DashboardWindow : public QWidget {
    Q_OBJECT
public:
    explicit DashboardWindow(QWidget *parent = nullptr);
    ~DashboardWindow();

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void filterByCategory(const QString &category);
    void launchApp(const QString &command);
    void updateSystemStats();
    void toggleSidebar();
    void showSearchBar();
    void performSearch(const QString &text);

private:
    // UI Components
    QWidget         *m_sidebar;
    QWidget         *m_mainContent;
    QWidget         *m_appGridContainer;
    QGridLayout     *m_appGrid;
    QScrollArea     *m_scrollArea;
    QLineEdit       *m_searchBar;
    QLabel          *m_userLabel;
    QLabel          *m_dateTimeLabel;

    // System Widgets
    SystemWidget    *m_cpuWidget;
    SystemWidget    *m_ramWidget;
    SystemWidget    *m_networkWidget;
    SystemWidget    *m_uptimeWidget;

    // Data
    QVector<AppLauncher*>    m_allApps;
    QVector<CategoryButton*> m_categoryButtons;
    QString                  m_currentCategory;

    // Estado
    bool m_sidebarCollapsed;
    QTimer *m_systemTimer;
    AppDatabase *m_appDb;

    // Métodos de construção (Assinaturas corrigidas e sincronizadas)
    void buildSidebar(QHBoxLayout *rootLayout); // Ajustado para QHBoxLayout
    void buildHeader(QVBoxLayout *contentLayout);
    void buildSystemWidgets(QVBoxLayout *contentLayout);
    void buildAppGrid(QVBoxLayout *contentLayout);
    void buildFooter(QVBoxLayout *contentLayout);

    void populateApps();
    void rebuildAppGrid();
    void updateCategoryButtons();
    void applyGlobalStyle();

    // Utilitários
    int columnsForWidth(int width) const;
};

#endif // DASHBOARD_H
