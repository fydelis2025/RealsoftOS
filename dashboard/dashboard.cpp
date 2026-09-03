#include "dashboard.h"
#include "appdatabase.h"
#include <QApplication>
#include <QScreen>
#include <QLineEdit>
#include <QDateTime>
#include <QFileInfo>
#include <QDir>
#include <QDebug>
#include <QGraphicsDropShadowEffect>
#include <QScrollBar>
#include <QTextStream>
#include <QPropertyAnimation>
#include <cmath>
#include "powermanager.h"


// ============================================================
// CORES E CONSTANTES DO TEMA FYDELISTECH
// ============================================================
namespace Theme {
    const QString BG_DARK      = "#0a0e1a";
    const QString BG_SIDEBAR   = "#0f1325";
    const QString BG_CARD      = "rgba(18, 25, 45, 200)";
    const QString BG_CARD_HOVER= "rgba(35, 45, 70, 220)";
    const QString BORDER       = "#2a1b4d";
    const QString NEON_PRIMARY = "#8a2be2";
    const QString NEON_SECOND  = "#c71585";
    const QString NEON_ACCENT  = "#00d4ff";
    const QString TEXT_PRIMARY = "#f0f0ff";
    const QString TEXT_SECOND  = "#a0a0c0";
    const QString TEXT_MUTED   = "#6a6a8a";
    const QString SUCCESS      = "#00e676";
    const QString WARNING      = "#ffab00";
    const QString DANGER       = "#ff1744";
    const int     SIDEBAR_W     = 220;
    const int     SIDEBAR_W_COLLAPSED = 60;
    const int     CARD_SIZE     = 130;
    const int     GRID_SPACING  = 20;
}

// ============================================================
// APPLAUNCHER
// ============================================================
AppLauncher::AppLauncher(const QString &iconPath, const QString &appName,
                         const QString &execCommand, const QString &category,
                         QWidget *parent)
    : QPushButton(parent), m_category(category), m_exec(execCommand)
{
    setFixedSize(Theme::CARD_SIZE, Theme::CARD_SIZE + 30);
    setCursor(Qt::PointingHandCursor);
    applyNeonStyle();

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 12, 8, 8);
    layout->setSpacing(6);
    layout->setAlignment(Qt::AlignCenter);

    QLabel *iconLabel = new QLabel(this);
    if (!iconPath.isEmpty() && QFileInfo::exists(iconPath)) {
        QPixmap pix(iconPath);
        iconLabel->setPixmap(pix.scaled(44, 44, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        iconLabel->setText(appName.left(2).toUpper());
        iconLabel->setStyleSheet(
            QString("font-size: 22px; font-weight: bold; color: %1; "
                    "background: rgba(138, 43, 226, 30); border-radius: 22px; "
                    "min-width: 44px; min-height: 44px; max-width: 44px; max-height: 44px;")
            .arg(Theme::NEON_PRIMARY)
        );
        iconLabel->setAlignment(Qt::AlignCenter);
    }
    iconLabel->setAlignment(Qt::AlignCenter);
    iconLabel->setStyleSheet(iconLabel->styleSheet() + "border: none; background: transparent;");

    QLabel *nameLabel = new QLabel(appName, this);
    nameLabel->setAlignment(Qt::AlignCenter);
    nameLabel->setWordWrap(true);
    nameLabel->setStyleSheet(QString("color: %1; font-size: 11px; font-weight: bold; "
                                      "border: none; background: transparent;")
                              .arg(Theme::TEXT_PRIMARY));

    layout->addStretch();
    layout->addWidget(iconLabel);
    layout->addWidget(nameLabel);
    layout->addStretch();

    connect(this, &QPushButton::clicked, this, [this]() {
        if (!m_exec.isEmpty()) {
            QProcess::startDetached(m_exec);
        }
    });
}

void AppLauncher::applyNeonStyle() {
    setStyleSheet(QString(
        "QPushButton {"
        "  background-color: %1;"
        "  border: 1px solid %2;"
        "  border-radius: 14px;"
        "}"
        "QPushButton:hover {"
        "  background-color: %3;"
        "  border: 1px solid %4;"
        "}"
        "QPushButton:pressed {"
        "  background-color: rgba(30, 40, 70, 240);"
        "  border: 1px solid %5;"
        "}"
    ).arg(Theme::BG_CARD, Theme::BORDER,
          Theme::BG_CARD_HOVER, Theme::NEON_SECOND,
          Theme::NEON_ACCENT));

    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(20);
    shadow->setOffset(0, 4);
    shadow->setColor(QColor(138, 43, 226, 60));
    setGraphicsEffect(shadow);
}

// ============================================================
// CATEGORYBUTTON
// ============================================================
CategoryButton::CategoryButton(const QString &icon, const QString &label,
                               const QString &category, QWidget *parent)
    : QPushButton(parent), m_category(category)
{
    setFixedHeight(42);
    setCursor(Qt::PointingHandCursor);
    setText(QString("  %1  %2").arg(icon, label));
    setStyleSheet(QString(
        "QPushButton {"
        "  background: transparent;"
        "  color: %1;"
        "  border: none;"
        "  border-radius: 8px;"
        "  padding: 8px 14px;"
        "  font-size: 13px;"
        "  text-align: left;"
        "}"
        "QPushButton:hover {"
        "  background-color: rgba(138, 43, 226, 60);"
        "  color: white;"
        "}"
    ).arg(Theme::TEXT_SECOND));
}

void CategoryButton::setActive(bool active) {
    if (active) {
        setStyleSheet(QString(
            "QPushButton {"
            "  background-color: rgba(138, 43, 226, 100);"
            "  color: white;"
            "  border: 1px solid %1;"
            "  border-radius: 8px;"
            "  padding: 8px 14px;"
            "  font-size: 13px;"
            "  font-weight: bold;"
            "  text-align: left;"
            "}"
        ).arg(Theme::NEON_PRIMARY));
    } else {
        setStyleSheet(QString(
            "QPushButton {"
            "  background: transparent;"
            "  color: %1;"
            "  border: none;"
            "  border-radius: 8px;"
            "  padding: 8px 14px;"
            "  font-size: 13px;"
            "  text-align: left;"
            "}"
            "QPushButton:hover {"
            "  background-color: rgba(138, 43, 226, 60);"
            "  color: white;"
            "}"
        ).arg(Theme::TEXT_SECOND));
    }
}

// ============================================================
// SYSTEMWIDGET
// ============================================================
SystemWidget::SystemWidget(const QString &title, const QString &value,
                           const QString &unit, QWidget *parent)
    : QFrame(parent), m_unit(unit)
{
    setFixedSize(180, 90);
    setStyleSheet(QString(
        "SystemWidget {"
        "  background-color: rgba(12, 18, 34, 200);"
        "  border: 1px solid %1;"
        "  border-radius: 10px;"
        "}"
    ).arg(Theme::BORDER));

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(14, 10, 14, 10);
    layout->setSpacing(4);

    QLabel *titleLabel = new QLabel(title, this);
    titleLabel->setStyleSheet(QString("color: %1; font-size: 10px; font-weight: bold; "
                                       "text-transform: uppercase; letter-spacing: 1px; "
                                       "border: none; background: transparent;")
                               .arg(Theme::TEXT_MUTED));

    m_valueLabel = new QLabel(this);
    m_valueLabel->setStyleSheet(QString("color: %1; font-size: 22px; font-weight: bold; "
                                         "border: none; background: transparent;")
                                 .arg(Theme::NEON_ACCENT));

    QLabel *unitLabel = new QLabel(unit, this);
    unitLabel->setStyleSheet(QString("color: %1; font-size: 11px; border: none; background: transparent;")
                              .arg(Theme::TEXT_MUTED));

    QHBoxLayout *valueLayout = new QHBoxLayout();
    valueLayout->addWidget(m_valueLabel);
    valueLayout->addWidget(unitLabel);
    valueLayout->addStretch();

    layout->addWidget(titleLabel);
    layout->addLayout(valueLayout);
    m_valueLabel->setText(value);
}

void SystemWidget::updateValue(const QString &value) {
    m_valueLabel->setText(value);
}

// ============================================================
// DASHBOARDWINDOW
// ============================================================
DashboardWindow::DashboardWindow(QWidget *parent)
    : QWidget(parent), m_sidebarCollapsed(false), m_currentCategory("all")
{
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    showFullScreen();
    applyGlobalStyle();

    QHBoxLayout *rootLayout = new QHBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    buildSidebar(rootLayout);

    m_mainContent = new QWidget(this);
    m_mainContent->setStyleSheet("background: transparent;");
    QVBoxLayout *contentLayout = new QVBoxLayout(m_mainContent);
    contentLayout->setContentsMargins(30, 20, 30, 20);
    contentLayout->setSpacing(20);

    buildHeader(contentLayout);
    buildSystemWidgets(contentLayout);
    buildAppGrid(contentLayout);
    buildFooter(contentLayout);

    rootLayout->addWidget(m_mainContent, 1);

    populateApps();

    m_systemTimer = new QTimer(this);
    connect(m_systemTimer, &QTimer::timeout, this, &DashboardWindow::updateSystemStats);
    m_systemTimer->start(3000);
    updateSystemStats();

    QTimer *clockTimer = new QTimer(this);
    connect(clockTimer, &QTimer::timeout, this, [this]() {
        m_dateTimeLabel->setText(QDateTime::currentDateTime()
                                 .toString("dddd, dd/MM/yyyy  HH:mm:ss"));
    });
    clockTimer->start(1000);
    m_dateTimeLabel->setText(QDateTime::currentDateTime()
                             .toString("dddd, dd/MM/yyyy  HH:mm:ss"));
}

DashboardWindow::~DashboardWindow() {}

void DashboardWindow::applyGlobalStyle() {
    setStyleSheet(QString(
        "QWidget { font-family: 'Segoe UI', 'Noto Sans', Arial, sans-serif; }"
        "QScrollBar:vertical {"
        "  background: rgba(10, 14, 26, 150);"
        "  width: 8px;"
        "  border-radius: 4px;"
        "}"
        "QScrollBar::handle:vertical {"
        "  background: %1;"
        "  border-radius: 4px;"
        "  min-height: 30px;"
        "}"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }"
        "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: none; }"
    ).arg(Theme::NEON_PRIMARY));
}

void DashboardWindow::buildSidebar(QHBoxLayout *rootLayout) {
    m_sidebar = new QWidget(this);
    m_sidebar->setFixedWidth(Theme::SIDEBAR_W);
    m_sidebar->setStyleSheet(QString(
        "background-color: %1; border-right: 1px solid %2;"
    ).arg(Theme::BG_SIDEBAR, Theme::BORDER));

    QVBoxLayout *sbLayout = new QVBoxLayout(m_sidebar);
    sbLayout->setContentsMargins(10, 20, 10, 20);
    sbLayout->setSpacing(6);

    QLabel *logoLabel = new QLabel("REALSOFT", m_sidebar);
    logoLabel->setStyleSheet(QString(
        "font-size: 18px; font-weight: bold; color: %1; "
        "letter-spacing: 3px; border: none; background: transparent;"
    ).arg(Theme::NEON_PRIMARY));
    logoLabel->setAlignment(Qt::AlignCenter);

    QLabel *subLogo = new QLabel("FydelisTech OS", m_sidebar);
    subLogo->setStyleSheet(QString(
        "font-size: 10px; color: %1; border: none; background: transparent; "
        "margin-bottom: 15px;"
    ).arg(Theme::TEXT_MUTED));
    subLogo->setAlignment(Qt::AlignCenter);

    sbLayout->addWidget(logoLabel);
    sbLayout->addWidget(subLogo);
    sbLayout->addSpacing(10);

    struct CatDef { QString icon; QString label; QString category; };
    QVector<CatDef> categories = {
        {"⬡", "Dashboard",       "all"},
        {"🌐", "Internet & Rede", "internet"},
        {"🖥", "Sistema",         "system"},
        {"⚙", "Ferramentas",     "tools"},
        {"📡", "Redes & Pentest", "network"},
        {"💻", "Desenvolvimento", "dev"},
        {"🎮", "Entretenimento",  "entertainment"},
        {"⚙️", "Configurações",   "settings"}
    };

    for (const auto &cat : categories) {
        CategoryButton *btn = new CategoryButton(cat.icon, cat.label, cat.category, m_sidebar);
        connect(btn, &QPushButton::clicked, this, [this, cat]() {
            filterByCategory(cat.category);
        });
        m_categoryButtons.append(btn);
        sbLayout->addWidget(btn);
    }

    sbLayout->addStretch();

    QPushButton *collapseBtn = new QPushButton("◀", m_sidebar);
    collapseBtn->setFixedHeight(36);
    collapseBtn->setStyleSheet(QString(
        "QPushButton { background: transparent; color: %1; border: 1px solid %2; "
        "border-radius: 6px; font-size: 14px; }"
        "QPushButton:hover { background: rgba(138,43,226,40); }"
    ).arg(Theme::TEXT_SECOND, Theme::BORDER));
    connect(collapseBtn, &QPushButton::clicked, this, &DashboardWindow::toggleSidebar);
    sbLayout->addWidget(collapseBtn);

    rootLayout->addWidget(m_sidebar);

    if (!m_categoryButtons.isEmpty()) {
        m_categoryButtons.first()->setActive(true);
    }
}

void DashboardWindow::buildHeader(QVBoxLayout *contentLayout) {
    QHBoxLayout *headerLayout = new QHBoxLayout();
    headerLayout->setSpacing(20);

    QVBoxLayout *greetingLayout = new QVBoxLayout();
    QLabel *greeting = new QLabel("Bem-vindo ao RealSoft", this);
    greeting->setStyleSheet(QString(
        "font-size: 26px; font-weight: bold; color: %1; background: transparent;"
    ).arg(Theme::TEXT_PRIMARY));

    m_dateTimeLabel = new QLabel(this);
    m_dateTimeLabel->setStyleSheet(QString(
        "font-size: 13px; color: %1; background: transparent;"
    ).arg(Theme::TEXT_MUTED));

    greetingLayout->addWidget(greeting);
    greetingLayout->addWidget(m_dateTimeLabel);
    headerLayout->addLayout(greetingLayout);
    headerLayout->addStretch();

    m_searchBar = new QLineEdit(this);
    m_searchBar->setPlaceholderText("🔍  Buscar aplicativos...");
    m_searchBar->setFixedSize(280, 38);
    m_searchBar->setStyleSheet(QString(
        "QLineEdit {"
        "  background-color: rgba(12, 18, 34, 200);"
        "  border: 1px solid %1;"
        "  border-radius: 8px;"
        "  padding: 6px 14px;"
        "  font-size: 13px;"
        "  color: %2;"
        "}"
        "QLineEdit:focus {"
        "  border: 1px solid %3;"
        "}"
    ).arg(Theme::BORDER, Theme::TEXT_PRIMARY, Theme::NEON_ACCENT));
    connect(m_searchBar, &QLineEdit::textChanged, this, &DashboardWindow::performSearch);
    headerLayout->addWidget(m_searchBar);

    m_userLabel = new QLabel("👤  root", this);
    m_userLabel->setStyleSheet(QString(
        "font-size: 14px; color: %1; background: transparent; font-weight: bold;"
    ).arg(Theme::TEXT_PRIMARY));

    QPushButton *logoutBtn = new QPushButton("Sair", this);
    logoutBtn->setFixedSize(90, 38);
    logoutBtn->setCursor(Qt::PointingHandCursor);
    logoutBtn->setStyleSheet(QString(
        "QPushButton {"
        "  background-color: rgba(255, 23, 68, 120);"
        "  color: white; border: none; border-radius: 8px;"
        "  font-weight: bold; font-size: 12px;"
        "}"
        "QPushButton:hover { background-color: rgba(255, 23, 68, 200); }"
    ));
    connect(logoutBtn, &QPushButton::clicked, qApp, &QApplication::quit);

    headerLayout->addWidget(m_userLabel);
    headerLayout->addWidget(logoutBtn);
    contentLayout->addLayout(headerLayout);
}

void DashboardWindow::buildSystemWidgets(QVBoxLayout *contentLayout) {
    QHBoxLayout *sysLayout = new QHBoxLayout();
    sysLayout->setSpacing(15);

    m_cpuWidget     = new SystemWidget("CPU", "0%", "", this);
    m_ramWidget     = new SystemWidget("RAM", "0 MB", "", this);
    m_networkWidget = new SystemWidget("REDE", "0 MB", "", this);
    m_uptimeWidget  = new SystemWidget("ATIVO", "0h 0m", "", this);

    sysLayout->addWidget(m_cpuWidget);
    sysLayout->addWidget(m_ramWidget);
    sysLayout->addWidget(m_networkWidget);
    sysLayout->addWidget(m_uptimeWidget);
    sysLayout->addStretch();

    contentLayout->addLayout(sysLayout);
}

void DashboardWindow::buildAppGrid(QVBoxLayout *contentLayout) {
    QVBoxLayout *gridSection = new QVBoxLayout();
    gridSection->setSpacing(12);

    QLabel *sectionTitle = new QLabel("Aplicativos FydelisTech", this);
    sectionTitle->setStyleSheet(QString(
        "font-size: 18px; font-weight: bold; color: %1; background: transparent;"
    ).arg(Theme::TEXT_PRIMARY));

    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setStyleSheet("QScrollArea { background: transparent; border: none; }");
    m_scrollArea->setFrameShape(QFrame::NoFrame);

    m_appGridContainer = new QWidget(this);
    m_appGridContainer->setStyleSheet("background: transparent;");
    m_appGrid = new QGridLayout(m_appGridContainer);
    m_appGrid->setSpacing(Theme::GRID_SPACING);
    m_appGrid->setContentsMargins(0, 0, 0, 0);

    m_scrollArea->setWidget(m_appGridContainer);

    gridSection->addWidget(sectionTitle);
    gridSection->addWidget(m_scrollArea, 1);
    contentLayout->addLayout(gridSection, 1);
}

void DashboardWindow::buildFooter(QVBoxLayout *contentLayout) {
    QLabel *footer = new QLabel("FydelisTech OS v1.0  —  Todos os sistemas operacionais. Um ecossistema.",
                                this);
    footer->setStyleSheet(QString(
        "font-size: 11px; color: %1; background: transparent; font-style: italic; padding: 6px 0;"
    ).arg(Theme::TEXT_MUTED));
    footer->setAlignment(Qt::AlignCenter);
    contentLayout->addWidget(footer);
}

void DashboardWindow::populateApps() {
    m_appDb = AppDatabase::instance();
    connect(m_appDb, &AppDatabase::appsChanged, this, [this]() {
        rebuildAppGrid();
    });
    rebuildAppGrid();
    updateCategoryButtons();
}

void DashboardWindow::rebuildAppGrid() {
    QLayoutItem *item;
    while ((item = m_appGrid->takeAt(0)) != nullptr) {
        if (item->widget()) {
            item->widget()->hide();
        }
        delete item;
    }

    QVector<AppInfo> visibleApps;
    if (m_searchBar && !m_searchBar->text().isEmpty()) {
        visibleApps = m_appDb->searchApps(m_searchBar->text());
    } else {
        visibleApps = m_appDb->appsByCategory(m_currentCategory);
    }

    if (visibleApps.isEmpty()) {
        QLabel *empty = new QLabel(
            m_searchBar && !m_searchBar->text().isEmpty()
                ? QString("Nenhum resultado encontrado para \"%1\"").arg(m_searchBar->text())
                : "Nenhum aplicativo encontrado nesta categoria.",
            m_appGridContainer);
        empty->setStyleSheet(QString("color: %1; font-size: 14px; background: transparent; border: none;")
                             .arg(Theme::TEXT_MUTED));
        empty->setAlignment(Qt::AlignCenter);
        m_appGrid->addWidget(empty, 0, 0, 1, 4);
        return;
    }

    int cols = columnsForWidth(m_mainContent->width());
    if (cols < 2) cols = 2;

    m_allApps.clear();
    for (int i = 0; i < visibleApps.size(); ++i) {
        const auto &appInfo = visibleApps[i];
        QString iconPath = m_appDb->resolveIconPath(appInfo.icon);
        AppLauncher *launcher = new AppLauncher(
            iconPath,
            appInfo.name,
            appInfo.exec,
            appInfo.categories.join(";"),
            m_appGridContainer
        );
        m_allApps.append(launcher);
        int row = i / cols;
        int col = i % cols;
        m_appGrid->addWidget(launcher, row, col, Qt::AlignCenter);
    }
    m_appGrid->setRowStretch(visibleApps.size() / cols + 1, 1);
}

void DashboardWindow::updateCategoryButtons() {
}

void DashboardWindow::filterByCategory(const QString &category) {
    m_currentCategory = category;
    for (auto *btn : m_categoryButtons) {
        btn->setActive(btn->category() == category);
    }
    rebuildAppGrid();
}

void DashboardWindow::launchApp(const QString &command) {
    if (!command.isEmpty()) {
        QProcess::startDetached(command);
    }
}

void DashboardWindow::updateSystemStats() {
    QFile cpuFile("/proc/stat");
    if (cpuFile.open(QIODevice::ReadOnly)) {
        QString line = QString::fromUtf8(cpuFile.readLine());
        QStringList parts = line.split(' ', Qt::SkipEmptyParts);
        if (parts.size() >= 5) {
            qulonglong user   = parts[1].toULongLong();
            qulonglong nice   = parts[2].toULongLong();
            qulonglong system = parts[3].toULongLong();
            qulonglong idle   = parts[4].toULongLong();
            qulonglong total  = user + nice + system + idle;
            double usage = total > 0 ? 100.0 * (total - idle) / total : 0.0;
            m_cpuWidget->updateValue(QString::number(usage, 'f', 1) + "%");
        }
        cpuFile.close();
    }

    QFile memFile("/proc/meminfo");
    if (memFile.open(QIODevice::ReadOnly)) {
        QTextStream in(&memFile);
        qulonglong memTotal = 0, memAvailable = 0;
        while (!in.atEnd()) {
            QString line = in.readLine();
            if (line.startsWith("MemTotal:"))
                memTotal = line.section(' ', -2, -2).toULongLong();
            if (line.startsWith("MemAvailable:"))
                memAvailable = line.section(' ', -2, -2).toULongLong();
        }
        memFile.close();
        if (memTotal > 0) {
            qulonglong used = memTotal - memAvailable;
            double usedMB = used / 1024.0;
            double totalMB = memTotal / 1024.0;
            m_ramWidget->updateValue(QString::number(usedMB, 'f', 0) + " / " +
                                     QString::number(totalMB, 'f', 0) + " MB");
        }
    }

    QFile uptimeFile("/proc/uptime");
    if (uptimeFile.open(QIODevice::ReadOnly)) {
        QString content = QString::fromUtf8(uptimeFile.readAll());
        double seconds = content.section(' ', 0, 0).toDouble();
        int hours = static_cast<int>(seconds) / 3600;
        int mins  = (static_cast<int>(seconds) % 3600) / 60;
        m_uptimeWidget->updateValue(QString("%1h %2m").arg(hours).arg(mins));
        uptimeFile.close();
    }

    QFile netFile("/proc/net/dev");
    if (netFile.open(QIODevice::ReadOnly)) {
        QStringList lines = QString::fromUtf8(netFile.readAll()).split('\n', Qt::SkipEmptyParts);
        qulonglong totalRx = 0;
        for (int i = 2; i < lines.size(); ++i) {
            QString clean = lines[i].remove(QRegularExpression("^\\s*[^:]+:"));
            QStringList vals = clean.simplified().split(' ', Qt::SkipEmptyParts);
            if (vals.size() >= 10)
                totalRx += vals[0].toULongLong();
        }
        double rxMB = totalRx / 1024.0 / 1024.0;
        m_networkWidget->updateValue(QString::number(rxMB, 'f', 1) + " MB");
        netFile.close();
    }
}

void DashboardWindow::toggleSidebar() {
    m_sidebarCollapsed = !m_sidebarCollapsed;
    int targetWidth = m_sidebarCollapsed ? Theme::SIDEBAR_W_COLLAPSED : Theme::SIDEBAR_W;

    QPropertyAnimation *anim = new QPropertyAnimation(m_sidebar, "maximumWidth");
    anim->setDuration(220);
    anim->setStartValue(m_sidebar->width());
    anim->setEndValue(targetWidth);
    anim->setEasingCurve(QEasingCurve::InOutQuad);
    anim->start(QAbstractAnimation::DeleteWhenStopped);

    m_sidebar->setFixedWidth(targetWidth);
}

void DashboardWindow::showSearchBar() {
    m_searchBar->setFocus();
}

void DashboardWindow::performSearch(const QString &text) {
    if (text.isEmpty()) {
        filterByCategory(m_currentCategory);
        return;
    }
    rebuildAppGrid();
}

void DashboardWindow::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    if (m_mainContent) {
        rebuildAppGrid();
    }
}

int DashboardWindow::columnsForWidth(int width) const {
    int cardTotalWidth = Theme::CARD_SIZE + Theme::GRID_SPACING;
    int cols = width / cardTotalWidth;
    return cols >= 2 ? cols : 2;
}

void DashboardWindow::buildFooter(QVBoxLayout *contentLayout) {
    QHBoxLayout *footerBar = new QHBoxLayout();
    footerBar->setContentsMargins(0, 8, 0, 0);

    // --- Bateria / Energia ---
    QLabel *m_batteryLabel = new QLabel(this);
    auto updateBattery = [m_batteryLabel]() {
        auto *pm = PowerManager::instance();
        if (!pm->batteryPresent()) {
            m_batteryLabel->setText("🔌 Sem bateria");
        } else {
            int pct = pm->batteryPercent();
            QString icon = pm->isCharging() ? "⚡" : (pct >= 80 ? "🔋" : pct >= 50 ? "🔌" : pct >= 20 ? "🪫" : "⚠️");
            m_batteryLabel->setText(QString("%1 %2%").arg(icon).arg(pct));
        }
    };
    updateBattery();
    connect(PowerManager::instance(), &PowerManager::powerDataChanged, this, updateBattery);

    // --- Rede ---
    QLabel *m_networkStatusLabel = new QLabel("🌐 Conectado", this);

    // --- Botões de Energia ---
    QPushButton *suspendBtn = new QPushButton("⏾", this);
    QPushButton *rebootBtn = new QPushButton("↻", this);
    QPushButton *poweroffBtn = new QPushButton("⏻", this);
    for (auto *btn : {suspendBtn, rebootBtn, poweroffBtn}) {
        btn->setFixedSize(32, 32);
        btn->setStyleSheet(
            "QPushButton { background: transparent; border: 1px solid rgba(255,255,255,20); "
            "border-radius: 6px; color: %1; font-size: 14px; }"
            "QPushButton:hover { background: rgba(138,43,226,40); border-color: %2; }"
        ).arg(Theme::TEXT_SECOND, Theme::NEON_PRIMARY);
    }
    connect(suspendBtn, &QPushButton::clicked, PowerManager::instance(), &PowerManager::suspend);
    connect(rebootBtn, &QPushButton::clicked, PowerManager::instance(), &PowerManager::reboot);
    connect(poweroffBtn, &QPushButton::clicked, PowerManager::instance(), &PowerManager::powerOff);

    // --- Montagem ---
    footerBar->addWidget(m_batteryLabel);
    footerBar->addSpacing(20);
    footerBar->addWidget(m_networkStatusLabel);
    footerBar->addStretch();
    footerBar->addWidget(suspendBtn);
    footerBar->addSpacing(6);
    footerBar->addWidget(rebootBtn);
    footerBar->addSpacing(6);
    footerBar->addWidget(poweroffBtn);

    contentLayout->addLayout(footerBar);
}