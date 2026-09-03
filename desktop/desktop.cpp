#include "desktop.h"
#include "core/configmanager.h"
#include "ui/controlpanel.h"
#include "ui/wallpaperselector.h"
#include "ui/packagemanager.h"
#include "core/appdatabase.h"
#include <QMouseEvent>
#include <QGraphicsDropShadowEffect>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QFrame>
#include <QProcess>
#include <QDateTime>
#include <QApplication>
#include <QMenu>
#include <QMap>
#include <QSet>
#include <algorithm>


static QMap<QString, QString> s_categoryDisplayNames = {
    {"Network", "Internet"}, {"WebBrowser", "Internet"}, {"Email", "Internet"},
    {"InstantMessaging", "Internet"}, {"FileTransfer", "Internet"}, {"Chat", "Internet"},
    {"System", "Sistema"}, {"Utility", "Sistema"}, {"Monitor", "Sistema"},
    {"TerminalEmulator", "Sistema"}, {"FileManager", "Sistema"}, {"PackageManager", "Sistema"}, {"Security", "Sistema"},
    {"Development", "Desenvolvimento"}, {"IDE", "Desenvolvimento"}, {"TextEditor", "Desenvolvimento"},
    {"Debugger", "Desenvolvimento"}, {"Programming", "Desenvolvimento"}, {"Qt", "Desenvolvimento"}, {"GTK", "Desenvolvimento"},
    {"Audio", "Multimídia"}, {"Video", "Multimídia"}, {"Player", "Multimídia"},
    {"Music", "Multimídia"}, {"Graphics", "Multimídia"},
    {"Office", "Escritório"}, {"WordProcessor", "Escritório"}, {"Spreadsheet", "Escritório"},
    {"Presentation", "Escritório"}, {"Calculator", "Escritório"},
    {"Settings", "Configurações"}, {"HardwareSettings", "Configurações"},
    {"DesktopSettings", "Configurações"}, {"Preferences", "Configurações"},
    {"Game", "Jogos"}, {"Amusement", "Jogos"},
    {"Education", "Educação"}, {"Science", "Educação"}, {"Math", "Educação"}
};

static QStringList s_categoryOrder = {
    "Internet", "Sistema", "Desenvolvimento", "Multimídia",
    "Escritório", "Configurações", "Jogos", "Educação", "Outros"
};

QString DesktopWindow::mapCategoryToDisplay(const QStringList &xdgCategories) {
    if (xdgCategories.isEmpty()) return "Outros";
    for (const auto &xdgCat : xdgCategories) {
        auto it = s_categoryDisplayNames.find(xdgCat);
        if (it != s_categoryDisplayNames.end()) return it.value();
    }
    return "Outros";
}

DesktopWindow::DesktopWindow(QWidget *parent)
    : QWidget(parent), m_startMenuVisible(false), m_startMenu(nullptr),
      m_fileManager(nullptr)  // ← Inicializa o gerenciador de arquivos
{
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    showFullScreen();
    m_config = ConfigManager::instance();
    
    connect(m_config, &ConfigManager::wallpaperChanged, this, &DesktopWindow::updateWallpaper);
    connect(m_config, &ConfigManager::themeChanged, this, [this](const QJsonObject &theme) {
        Q_UNUSED(theme);
        loadThemeStyles();
    });
    
    setupUI();
    applyWallpaper();
    loadThemeStyles();
}

DesktopWindow::~DesktopWindow() {}

void DesktopWindow::setupUI() {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    setupDesktopIcons(mainLayout);
    setupTaskbar(mainLayout);
    setupStartMenu();
}

void DesktopWindow::loadThemeStyles() {
    // Puxa as propriedades dinamicamente do objeto theme do config.json
    QJsonObject theme = m_config->getTheme();
    QString primaryColor = theme["primary_color"].toString("#8a2be2");
    QString bgCard = theme["bg_card"].toString("rgba(18, 25, 45, 200)");
    QString textPrimary = theme["text_primary"].toString("#f0f0ff");

    // Aplica o estilo de vidro/neon na barra de tarefas baseada no JSON
    if (m_taskbar) {
        m_taskbar->setStyleSheet(QString(
            "QWidget { background-color: %1; border-top: 1px solid %2; }"
        ).arg(bgCard, primaryColor));
    }

    // Aplica o estilo de vidro/neon no menu iniciar baseado no JSON
    if (m_startMenu) {
        m_startMenu->setStyleSheet(QString(
            "background-color: %1; border: 1px solid %2; border-radius: 12px; color: %3;"
        ).arg(bgCard, primaryColor, textPrimary));
    }
}

void DesktopWindow::setupTaskbar(QVBoxLayout *mainLayout) {
    QJsonObject theme = m_config->getTheme();
    QString primaryColor = theme["primary_color"].toString("#8a2be2");
    QString textPrimary = theme["text_primary"].toString("#f0f0ff");
    QString bgCard = theme["bg_card"].toString("rgba(18, 25, 45, 200)");

    m_taskbar = new QWidget(this);
    m_taskbar->setFixedHeight(50);
    m_taskbar->setStyleSheet(QString("QWidget { background-color: %1; border-top: 1px solid %2; }").arg(bgCard, primaryColor));
    
    QHBoxLayout *taskbarLayout = new QHBoxLayout(m_taskbar);
    taskbarLayout->setContentsMargins(15, 7, 15, 7);
    taskbarLayout->setSpacing(8);

    QPushButton *startBtn = new QPushButton("❖ RealSoft", m_taskbar);
    startBtn->setCursor(Qt::PointingHandCursor);
    startBtn->setFixedSize(110, 36);
    startBtn->setStyleSheet(QString(
        "QPushButton { background-color: %1; color: %2; border: none; border-radius: 6px; font-weight: bold; font-size: 13px; }"
        "QPushButton:hover { background-color: %3; }"
    ).arg(primaryColor, textPrimary, primaryColor)); // Você pode ajustar uma cor de hover derivada se desejar
    connect(startBtn, &QPushButton::clicked, this, &DesktopWindow::toggleStartMenu);

    QString taskBtnStyle = 
        "QPushButton { background-color: rgba(255,255,255,15); color: #e0e0e0; border: none; border-radius: 6px; padding: 0 12px; font-size: 12px; }"
        "QPushButton:hover { background-color: rgba(255,255,255,30); color: white; }"
    ;

    QPushButton *termBtn = new QPushButton("💻 Terminal", m_taskbar);
    termBtn->setCursor(Qt::PointingHandCursor);
    termBtn->setFixedHeight(36);
    termBtn->setStyleSheet(taskBtnStyle);
    connect(termBtn, &QPushButton::clicked, this, &DesktopWindow::openTerminal);

    QPushButton *filesBtn = new QPushButton("📁 Arquivos", m_taskbar);
    filesBtn->setCursor(Qt::PointingHandCursor);
    filesBtn->setFixedHeight(36);
    filesBtn->setStyleSheet(taskBtnStyle);
    connect(filesBtn, &QPushButton::clicked, this, &DesktopWindow::openFileManager);

    QPushButton *wpBtn = new QPushButton("🌄", m_taskbar);
    wpBtn->setToolTip("Alterar papel de parede");
    wpBtn->setCursor(Qt::PointingHandCursor);
    wpBtn->setFixedSize(36, 36);
    wpBtn->setStyleSheet(taskBtnStyle);
    connect(wpBtn, &QPushButton::clicked, this, &DesktopWindow::openWallpaperSelector);

    QPushButton *settingsBtn = new QPushButton("⚙", m_taskbar);
    settingsBtn->setToolTip("Painel de Controle");
    settingsBtn->setCursor(Qt::PointingHandCursor);
    settingsBtn->setFixedSize(36, 36);
    settingsBtn->setStyleSheet(taskBtnStyle);
    connect(settingsBtn, &QPushButton::clicked, this, &DesktopWindow::openControlPanel);

    QPushButton *pkgBtn = new QPushButton("📦", m_taskbar);
    pkgBtn->setToolTip("Gerenciador de Pacotes");
    pkgBtn->setCursor(Qt::PointingHandCursor);
    pkgBtn->setFixedSize(36, 36);
    pkgBtn->setStyleSheet(taskBtnStyle);
    connect(pkgBtn, &QPushButton::clicked, this, &DesktopWindow::openPackageManager);

    taskbarLayout->addWidget(startBtn);
    taskbarLayout->addWidget(termBtn);
    taskbarLayout->addWidget(filesBtn);
    taskbarLayout->addWidget(wpBtn);
    taskbarLayout->addWidget(settingsBtn);
    taskbarLayout->addWidget(pkgBtn);
    taskbarLayout->addStretch();

    m_clockLabel = new QLabel(m_taskbar);
    m_clockLabel->setStyleSheet(QString("color: %1; font-weight: bold; font-size: 13px; background: transparent;").arg(theme["secondary_color"].toString("#c71585")));
    m_clockTimer = new QTimer(this);
    connect(m_clockTimer, &QTimer::timeout, this, &DesktopWindow::updateClock);
    m_clockTimer->start(1000);
    updateClock();
    taskbarLayout->addWidget(m_clockLabel);
    taskbarLayout->addSpacing(10);

    QPushButton *powerBtn = new QPushButton("⏻", m_taskbar);
    powerBtn->setCursor(Qt::PointingHandCursor);
    powerBtn->setFixedSize(36, 36);
    powerBtn->setToolTip("Opções de energia");
    powerBtn->setStyleSheet(
        "QPushButton { background-color: rgba(200, 0, 0, 100); color: white; border: none; border-radius: 6px; font-weight: bold; font-size: 14px; }"
        "QPushButton:hover { background-color: rgba(255, 0, 0, 180); }"
    );
    
    QMenu *powerMenu = new QMenu(powerBtn);
    powerMenu->setStyleSheet(QString(
        "QMenu { background-color: %1; color: %2; border: 1px solid %3; border-radius: 8px; padding: 6px; }"
        "QMenu::item { padding: 8px 16px; border-radius: 4px; }"
        "QMenu::item:selected { background-color: rgba(138,43,226,80); }"
    ).arg(bgCard, textPrimary, primaryColor));
    powerMenu->addAction("⏾ Suspender", this, &DesktopWindow::suspendSystem);
    powerMenu->addAction("↻ Reiniciar", this, &DesktopWindow::restartSystem);
    powerMenu->addAction("⏻ Desligar", this, &DesktopWindow::shutdownSystem);
    connect(powerBtn, &QPushButton::clicked, this, [powerBtn, powerMenu]() {
        powerMenu->exec(powerBtn->mapToGlobal(QPoint(0, -powerMenu->sizeHint().height())));
    });
    taskbarLayout->addWidget(powerBtn);
    mainLayout->addWidget(m_taskbar);
}

void DesktopWindow::setupDesktopIcons(QVBoxLayout *mainLayout) {
    m_desktopIconsArea = new QWidget(this);
    m_desktopIconsArea->setStyleSheet("background: transparent;");
    mainLayout->addWidget(m_desktopIconsArea, 1);
}

void DesktopWindow::setupStartMenu() {
    QJsonObject theme = m_config->getTheme();
    QString primaryColor = theme["primary_color"].toString("#8a2be2");
    QString textPrimary = theme["text_primary"].toString("#f0f0ff");
    QString textSecondary = theme["text_secondary"].toString("#a0a0c0");
    QString bgCard = theme["bg_card"].toString("rgba(18, 25, 45, 200)");

    m_startMenu = new QWidget(this);
    m_startMenu->setFixedSize(360, 520);
    m_startMenu->setAttribute(Qt::WA_StyledBackground, true);
    m_startMenu->setAutoFillBackground(true);
    m_startMenu->setStyleSheet(QString("background-color: %1; border: 1px solid %2; border-radius: 12px;").arg(bgCard, primaryColor));

    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(m_startMenu);
    shadow->setBlurRadius(40);
    shadow->setOffset(0, 8);
    shadow->setColor(QColor(0, 0, 0, 200));
    m_startMenu->setGraphicsEffect(shadow);

    QVBoxLayout *menuLayout = new QVBoxLayout(m_startMenu);
    menuLayout->setContentsMargins(12, 12, 12, 8);
    menuLayout->setSpacing(6);

    QLabel *menuHeader = new QLabel("❖ RealSoft OS", m_startMenu);
    menuHeader->setStyleSheet(QString("color: %1; font-size: 15px; font-weight: bold; border: none; background: transparent; padding: 4px;").arg(textPrimary));
    menuLayout->addWidget(menuHeader);

    QLineEdit *searchInMenu = new QLineEdit(m_startMenu);
    searchInMenu->setPlaceholderText("🔍 Buscar aplicativos...");
    searchInMenu->setStyleSheet(QString(
        "QLineEdit { background: rgba(0,0,0,40); border: 1px solid #30363d; border-radius: 6px; padding: 8px 12px; font-size: 12px; color: %1; }"
        "QLineEdit:focus { border: 1px solid %2; }"
    ).arg(textPrimary, primaryColor));
    menuLayout->addWidget(searchInMenu);

    QScrollArea *scrollArea = new QScrollArea(m_startMenu);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setStyleSheet(QString("QScrollArea { background: transparent; border: none; } QScrollBar:vertical { width: 5px; background: transparent; } QScrollBar::handle:vertical { background: %1; border-radius: 2px; }").arg(primaryColor));

    QWidget *scrollContent = new QWidget(scrollArea);
    scrollContent->setStyleSheet("background: transparent;");
    QVBoxLayout *scrollLayout = new QVBoxLayout(scrollContent);
    scrollLayout->setContentsMargins(0, 0, 0, 0);
    scrollLayout->setSpacing(1);

    AppDatabase *appDb = AppDatabase::instance();
    QVector<AppInfo> allApps = appDb->allApps();

    auto populateMenu = [this, scrollContent, scrollLayout, textPrimary, primaryColor](const QVector<AppInfo> &appsToDisplay, bool isSearch) {
        QLayoutItem *child;
        while ((child = scrollLayout->takeAt(0)) != nullptr) {
            if (child->widget()) child->widget()->deleteLater();
            delete child;
        }
        if (appsToDisplay.isEmpty()) {
            QLabel *empty = new QLabel("Nenhum aplicativo encontrado", scrollContent);
            empty->setStyleSheet("color: #a0a0c0; font-size: 12px; border: none; background: transparent; padding: 20px;");
            empty->setAlignment(Qt::AlignCenter);
            scrollLayout->addWidget(empty);
            scrollLayout->addStretch();
            return;
        }
        if (isSearch) {
            for (const auto &app : appsToDisplay) {
                QPushButton *appBtn = new QPushButton(app.name, scrollContent);
                appBtn->setCursor(Qt::PointingHandCursor);
                appBtn->setFixedHeight(34);
                appBtn->setToolTip(app.comment);
                appBtn->setStyleSheet(QString(
                    "QPushButton { background: transparent; color: %1; border: none; border-radius: 5px; padding: 4px 10px; font-size: 12px; text-align: left; }"
                    "QPushButton:hover { background: rgba(138,43,226,60); }"
                ).arg(textPrimary));
                QString command = app.exec;
                connect(appBtn, &QPushButton::clicked, this, [this, command]() {
                    closeStartMenu();
                    if (!command.isEmpty()) QProcess::startDetached(command);
                });
                scrollLayout->addWidget(appBtn);
            }
        } else {
            QMap<QString, QVector<AppInfo>> groupedApps;
            for (const auto &app : appsToDisplay) {
                QString cat = mapCategoryToDisplay(app.categories);
                groupedApps[cat].append(app);
            }
            for (const auto &catName : s_categoryOrder) {
                if (!groupedApps.contains(catName) || groupedApps[catName].isEmpty()) continue;
                QLabel *catTitle = new QLabel(QString("  📌  %1").arg(catName), scrollContent);
                catTitle->setStyleSheet(QString("color: %1; font-size: 10px; font-weight: bold; border: none; background: transparent; padding: 8px 4px 2px 4px; text-transform: uppercase;").arg(primaryColor));
                scrollLayout->addWidget(catTitle);
                auto appsInCat = groupedApps[catName];
                std::sort(appsInCat.begin(), appsInCat.end(), [](const AppInfo &a, const AppInfo &b) {
                    return a.name.toLower() < b.name.toLower();
                });
                for (const auto &app : appsInCat) {
                    QPushButton *appBtn = new QPushButton(app.name, scrollContent);
                    appBtn->setCursor(Qt::PointingHandCursor);
                    appBtn->setFixedHeight(34);
                    appBtn->setToolTip(app.comment);
                    appBtn->setStyleSheet(QString(
                        "QPushButton { background: transparent; color: %1; border: none; border-radius: 5px; padding: 4px 10px; font-size: 12px; text-align: left; }"
                        "QPushButton:hover { background: rgba(138,43,226,60); }"
                    ).arg(textPrimary));
                    QString command = app.exec;
                    connect(appBtn, &QPushButton::clicked, this, [this, command]() {
                        closeStartMenu();
                        if (!command.isEmpty()) QProcess::startDetached(command);
                    });
                    scrollLayout->addWidget(appBtn);
                }
            }
        }
        scrollLayout->addStretch();
    };

    populateMenu(allApps, false);
    connect(searchInMenu, &QLineEdit::textChanged, this, [this, appDb, populateMenu](const QString &text) {
        if (text.isEmpty()) {
            populateMenu(appDb->allApps(), false);
        } else {
            populateMenu(appDb->searchApps(text), true);
        }
    });

    scrollArea->setWidget(scrollContent);
    menuLayout->addWidget(scrollArea, 1);
    m_startMenu->hide();
}

void DesktopWindow::applyWallpaper() {
    QPalette palette = this->palette();
    QPixmap wallpaper(m_config->getCurrentWallpaper());
    if (!wallpaper.isNull()) {
        palette.setBrush(QPalette::Window, QBrush(wallpaper));
        setPalette(palette);
        setAutoFillBackground(true);
    } else {
        QJsonObject theme = m_config->getTheme();
        setStyleSheet(QString("background-color: %1;").arg(theme["bg_dark"].toString("#0a0e1a")));
    }
}

void DesktopWindow::updateWallpaper(const QString &path, const QString &mode) {
    Q_UNUSED(path)
    Q_UNUSED(mode)
    applyWallpaper();
}

void DesktopWindow::toggleStartMenu() {
    if (m_startMenuVisible) closeStartMenu();
    else openStartMenu();
}

void DesktopWindow::openStartMenu() {
    if (!m_startMenu) return;
    m_startMenu->move(15, this->height() - m_taskbar->height() - m_startMenu->height() - 10);
    m_startMenu->show();
    m_startMenu->raise();
    m_startMenu->activateWindow();
    m_startMenuVisible = true;
}

void DesktopWindow::closeStartMenu() {
    if (m_startMenu) m_startMenu->hide();
    m_startMenuVisible = false;
}

void DesktopWindow::openControlPanel() {
    closeStartMenu();
    ControlPanelWindow *panel = new ControlPanelWindow(nullptr);
    panel->setAttribute(Qt::WA_DeleteOnClose);
    panel->show();
}

void DesktopWindow::openWallpaperSelector() {
    closeStartMenu();
    WallpaperSelectorDialog dialog(this);
    dialog.exec();
}

void DesktopWindow::openPackageManager() {
    closeStartMenu();
    PackageManagerDialog *pkgMgr = new PackageManagerDialog(nullptr);
    pkgMgr->setAttribute(Qt::WA_DeleteOnClose);
    pkgMgr->show();
}

void DesktopWindow::openTerminal() { QProcess::startDetached("xterm", {}); }

void DesktopWindow::openFileManager() {
    closeStartMenu();
    if (!m_fileManager) {
        m_fileManager = new FileManager();
        m_fileManager->setAttribute(Qt::WA_DeleteOnClose);
    }
    m_fileManager->show();
    m_fileManager->raise();
    m_fileManager->activateWindow();
}

void DesktopWindow::suspendSystem() { QProcess::startDetached("systemctl", {"suspend"}); }
void DesktopWindow::restartSystem() { QProcess::startDetached("systemctl", {"reboot"}); }
void DesktopWindow::shutdownSystem() { QProcess::startDetached("systemctl", {"poweroff"}); }

void DesktopWindow::lockScreen() { qApp->quit(); }
void DesktopWindow::updateClock() {
    m_clockLabel->setText(QDateTime::currentDateTime().toString("dd/MM/yyyy  HH:mm:ss"));
}

void DesktopWindow::onStartMenuAppClicked(const QString &appName, const QString &command) {
    Q_UNUSED(appName);
    closeStartMenu();
    if (!command.isEmpty()) {
        QProcess::startDetached(command);
    }
}

void DesktopWindow::mousePressEvent(QMouseEvent *event) {
    QWidget::mousePressEvent(event);
    if (m_startMenuVisible && m_startMenu && !m_startMenu->geometry().contains(event->pos())) {
        QWidget *child = childAt(event->pos());
        bool clickedOnStartBtn = false;
        if (child) {
            QPushButton *startBtn = m_taskbar->findChild<QPushButton*>();
            if (startBtn && (child == startBtn || startBtn->isAncestorOf(child)))
                clickedOnStartBtn = true;
        }
        if (!clickedOnStartBtn) closeStartMenu();
    }
}

void DesktopWindow::createStartMenuApps() {}
QWidget* DesktopWindow::createStartMenuCategoryButton(const QString &icon, const QString &label) {
    Q_UNUSED(icon); Q_UNUSED(label); return nullptr;
}