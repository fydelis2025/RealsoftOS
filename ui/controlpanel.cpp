#include "controlpanel.h"
#include "wallpaperselector.h"

// ============================================================
// AUXILIAR: Caminho de ícones (definido no CMake)
// ============================================================
namespace {
QString iconPath(const QString &name) {
#ifdef ICONS_PATH
    return QString(ICONS_PATH) + "48x48/devices/" + name + ".png";
#else
    return QString(":/icons/48x48/devices/") + name + ".png";
#endif
}
}

// ============================================================
// PAINEL DE SOM
// ============================================================
SoundPanel::SoundPanel(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setSpacing(20);
    layout->setContentsMargins(10, 10, 10, 10);

    QGroupBox *volGroup = new QGroupBox("🔊 Volume do Sistema", this);
    volGroup->setStyleSheet(
        "QGroupBox { font-weight: bold; color: #58a6ff; border: 1px solid rgba(138,43,226,50); border-radius: 8px; margin-top: 10px; padding: 10px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; }"
    );
    QVBoxLayout *volLayout = new QVBoxLayout(volGroup);
    volLayout->setSpacing(12);

    QLabel *volLabel = new QLabel("Volume: 75%", volGroup);
    volLabel->setStyleSheet("font-size: 14px; color: #c9d1d9;");

    QSlider *volSlider = new QSlider(Qt::Horizontal, volGroup);
    volSlider->setRange(0, 100);
    volSlider->setValue(ConfigManager::instance()->getVolume());
    volSlider->setStyleSheet(
        "QSlider::groove:horizontal { height: 6px; background: rgba(255,255,255,10); border-radius: 3px; }"
        "QSlider::handle:horizontal { width: 18px; height: 18px; background: #8a2be2; border-radius: 9px; margin: -6px 0; }"
        "QSlider::sub-page:horizontal { background: #8a2be2; border-radius: 3px; }"
    );

    connect(volSlider, &QSlider::valueChanged, this, [volLabel](int value) {
        volLabel->setText(QString("Volume: %1%").arg(value));
        ConfigManager::instance()->setVolume(value);
        QProcess::startDetached("amixer", {"set", "Master", QString::number(value) + "%"});
    });

    volLayout->addWidget(volLabel);
    volLayout->addWidget(volSlider);
    layout->addWidget(volGroup);

    // 📶 Bluetooth — Estrutura pronta
    QGroupBox *btGroup = new QGroupBox("📶 Bluetooth", this);
    btGroup->setStyleSheet(volGroup->styleSheet());
    QVBoxLayout *btLayout = new QVBoxLayout(btGroup);
    btLayout->setSpacing(10);

    QLabel *btStatus = new QLabel("Status: Desativado", btGroup);
    btStatus->setStyleSheet("font-size: 13px; color: #8b949e;");

    QPushButton *btToggle = new QPushButton("Ativar Bluetooth", btGroup);
    btToggle->setStyleSheet(
        "QPushButton { background: rgba(138,43,226,40); color: white; border: none; border-radius: 6px; padding: 8px; }"
        "QPushButton:hover { background: rgba(138,43,226,70); }"
    );
    connect(btToggle, &QPushButton::clicked, [btStatus, btToggle]() {
        bool on = (btStatus->text().indexOf("Desativado") != -1);
        if (on) {
            btStatus->setText("Status: Ativo");
            btToggle->setText("Desativar Bluetooth");
        } else {
            btStatus->setText("Status: Desativado");
            btToggle->setText("Ativar Bluetooth");
        }
    });

    btLayout->addWidget(btStatus);
    btLayout->addWidget(btToggle);
    layout->addWidget(btGroup);

    layout->addStretch();
}

// ============================================================
// PAINEL DE VÍDEO / TELA
// ============================================================
DisplayPanel::DisplayPanel(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setSpacing(20);
    layout->setContentsMargins(10, 10, 10, 10);

    QGroupBox *brightGroup = new QGroupBox("☀️ Brilho da Tela", this);
    brightGroup->setStyleSheet(
        "QGroupBox { font-weight: bold; color: #58a6ff; border: 1px solid rgba(138,43,226,50); border-radius: 8px; margin-top: 10px; padding: 10px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; }"
    );
    QVBoxLayout *brightLayout = new QVBoxLayout(brightGroup);
    brightLayout->setSpacing(12);

    QLabel *brightLabel = new QLabel("Brilho: 100%", brightGroup);
    brightLabel->setStyleSheet("font-size: 14px; color: #c9d1d9;");

    QSlider *brightSlider = new QSlider(Qt::Horizontal, brightGroup);
    brightSlider->setRange(10, 100);
    brightSlider->setValue(ConfigManager::instance()->getBrightness());
    brightSlider->setStyleSheet(
        "QSlider::groove:horizontal { height: 6px; background: rgba(255,255,255,10); border-radius: 3px; }"
        "QSlider::handle:horizontal { width: 18px; height: 18px; background: #8a2be2; border-radius: 9px; margin: -6px 0; }"
        "QSlider::sub-page:horizontal { background: #8a2be2; border-radius: 3px; }"
    );

    brightLabel->setText(QString("Brilho: %1%").arg(brightSlider->value()));
    connect(brightSlider, &QSlider::valueChanged, this, [brightLabel](int value) {
        brightLabel->setText(QString("Brilho: %1%").arg(value));
        ConfigManager::instance()->setBrightness(value);
        double b = value / 100.0;
        QProcess::startDetached("xrandr", {"--output", "eDP-1", "--brightness", QString::number(b)});
    });

    brightLayout->addWidget(brightLabel);
    brightLayout->addWidget(brightSlider);
    layout->addWidget(brightGroup);
    layout->addStretch();
}

// ============================================================
// PAINEL DE ENERGIA
// ============================================================
PowerPanel::PowerPanel(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setSpacing(16);
    layout->setContentsMargins(10, 10, 10, 10);

    QGroupBox *actionGroup = new QGroupBox("⚡ Ações do Sistema", this);
    actionGroup->setStyleSheet(
        "QGroupBox { font-weight: bold; color: #58a6ff; border: 1px solid rgba(138,43,226,50); border-radius: 8px; margin-top: 10px; padding: 10px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; }"
    );
    QVBoxLayout *actionLayout = new QVBoxLayout(actionGroup);
    actionLayout->setSpacing(10);

    QPushButton *suspendBtn = new QPushButton("⏾ Suspender", actionGroup);
    suspendBtn->setStyleSheet(
        "QPushButton { background: rgba(33,150,243,40); color: white; border: none; border-radius: 6px; padding: 10px; font-size: 14px; text-align: left; padding-left: 16px; }"
        "QPushButton:hover { background: rgba(33,150,243,70); }"
    );
    connect(suspendBtn, &QPushButton::clicked, []() {
        QProcess::startDetached("systemctl", {"suspend"});
    });

    QPushButton *restartBtn = new QPushButton("↻ Reiniciar", actionGroup);
    restartBtn->setStyleSheet(
        "QPushButton { background: rgba(255,152,0,40); color: white; border: none; border-radius: 6px; padding: 10px; font-size: 14px; text-align: left; padding-left: 16px; }"
        "QPushButton:hover { background: rgba(255,152,0,70); }"
    );
    connect(restartBtn, &QPushButton::clicked, []() {
        QProcess::startDetached("systemctl", {"reboot"});
    });

    QPushButton *shutdownBtn = new QPushButton("⏻ Desligar", actionGroup);
    shutdownBtn->setStyleSheet(
        "QPushButton { background: rgba(244,67,54,40); color: white; border: none; border-radius: 6px; padding: 10px; font-size: 14px; text-align: left; padding-left: 16px; }"
        "QPushButton:hover { background: rgba(244,67,54,70); }"
    );
    connect(shutdownBtn, &QPushButton::clicked, []() {
        QProcess::startDetached("systemctl", {"poweroff"});
    });

    actionLayout->addWidget(suspendBtn);
    actionLayout->addWidget(restartBtn);
    actionLayout->addWidget(shutdownBtn);
    layout->addWidget(actionGroup);
    layout->addStretch();
}

// ============================================================
// PAINEL DE APARÊNCIA
// ============================================================
AppearancePanel::AppearancePanel(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setSpacing(16);
    layout->setContentsMargins(10, 10, 10, 10);

    QGroupBox *wpGroup = new QGroupBox("🎨 Papel de Parede", this);
    wpGroup->setStyleSheet(
        "QGroupBox { font-weight: bold; color: #58a6ff; border: 1px solid rgba(138,43,226,50); border-radius: 8px; margin-top: 10px; padding: 10px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; }"
    );
    QVBoxLayout *wpLayout = new QVBoxLayout(wpGroup);
    wpLayout->setSpacing(10);

    QPushButton *wallpaperBtn = new QPushButton("🌄 Gerenciar Papéis de Parede", wpGroup);
    wallpaperBtn->setStyleSheet(
        "QPushButton { background: rgba(138,43,226,40); color: white; border: none; border-radius: 6px; padding: 10px; font-size: 14px; text-align: left; padding-left: 16px; }"
        "QPushButton:hover { background: rgba(138,43,226,70); }"
    );
    connect(wallpaperBtn, &QPushButton::clicked, this, [this]() {
        WallpaperSelectorDialog dialog(this);
        dialog.exec();
    });

    wpLayout->addWidget(wallpaperBtn);
    layout->addWidget(wpGroup);
    layout->addStretch();
}

// ============================================================
// JANELA PRINCIPAL DO PAINEL DE CONTROLE
// ============================================================
ControlPanelWindow::ControlPanelWindow(QWidget *parent) : QDialog(parent) {
    setWindowTitle("⚙ Painel de Controle — RealSoft OS");
    setFixedSize(720, 520);
    setStyleSheet(
        "QDialog { background-color: #0a0e1a; color: #c9d1d9; }"
        "QTabWidget::pane { border: 1px solid rgba(138,43,226,40); border-radius: 8px; background: #0f1325; }"
        "QTabBar::tab { background: rgba(255,255,255,5); color: #8b949e; padding: 10px 20px; border-top-left-radius: 6px; border-top-right-radius: 6px; margin-right: 2px; }"
        "QTabBar::tab:selected { background: rgba(138,43,226,30); color: white; border-bottom: 2px solid #8a2be2; }"
        "QTabBar::tab:hover { background: rgba(138,43,226,15); color: #c9d1d9; }"
    );

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 10, 0, 0);

    QTabWidget *tabs = new QTabWidget(this);
    tabs->addTab(new SoundPanel(this), "🔊 Som");
    tabs->addTab(new DisplayPanel(this), "☀️ Vídeo");
    tabs->addTab(new PowerPanel(this), "⚡ Energia");
    tabs->addTab(new AppearancePanel(this), "🎨 Aparência");

    mainLayout->addWidget(tabs);
}