#include "wallpaperselector.h"

namespace {
QString wallpapersRoot() {
#ifdef WALLPAPERS_PATH
    return QString(WALLPAPERS_PATH);
#else
    return "/usr/share/realsoft/wallpapers/";
#endif
}
}

// ============================================================
// WallpaperThumbnail
// ============================================================
WallpaperThumbnail::WallpaperThumbnail(const QString &path, int size, QWidget *parent)
    : QPushButton(parent), m_path(path)
{
    setFixedSize(size + 20, size * 0.6 + 40);
    setCursor(Qt::PointingHandCursor);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(6, 6, 6, 6);
    layout->setSpacing(4);

    QLabel *thumb = new QLabel(this);
    QPixmap pix(path);
    QPixmap scaled = pix.scaled(size, size * 0.55, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    thumb->setPixmap(scaled);
    thumb->setAlignment(Qt::AlignCenter);
    thumb->setStyleSheet("border: 2px solid transparent; border-radius: 6px; background: rgba(0,0,0,40);");

    QFileInfo fi(path);
    QLabel *name = new QLabel(fi.fileName(), this);
    name->setAlignment(Qt::AlignCenter);
    name->setStyleSheet("color: #c9d1d9; font-size: 10px; border: none; background: transparent;");
    name->setWordWrap(true);

    layout->addWidget(thumb);
    layout->addWidget(name);

    setStyleSheet(
        "QPushButton { background: rgba(18, 25, 45, 180); border: 2px solid #30363d; border-radius: 10px; }"
        "QPushButton:hover { border: 2px solid #8a2be2; }"
        "QPushButton:pressed { background: rgba(138, 43, 226, 60); }"
    );

    connect(this, &QPushButton::clicked, this, [this]() {
        ConfigManager::instance()->setCurrentWallpaper(m_path);
        emit wallpaperSelected(m_path);
    });
}

// ============================================================
// WallpaperSelectorDialog
// ============================================================
WallpaperSelectorDialog::WallpaperSelectorDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("🌄 Gerenciar Papéis de Parede");
    setFixedSize(800, 550);
    setStyleSheet(
        "QDialog { background-color: #0a0e1a; color: #c9d1d9; }"
        "QComboBox { background: #161b22; color: white; border: 1px solid #30363d; border-radius: 6px; padding: 6px 12px; }"
        "QComboBox::drop-down { border: none; }"
        "QComboBox QAbstractItemView { background: #161b22; color: white; selection-background-color: #8a2be2; }"
    );

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(16);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    QLabel *title = new QLabel("🌄 Selecionar Papel de Parede", this);
    title->setStyleSheet("font-size: 22px; font-weight: bold; color: #58a6ff; border: none; background: transparent;");
    mainLayout->addWidget(title);

    // ├── Opções de Ajuste
    QHBoxLayout *optionsLayout = new QHBoxLayout();
    QLabel *modeLabel = new QLabel("Modo de exibição:", this);
    modeLabel->setStyleSheet("color: #a0a0c0; border: none; background: transparent;");

    m_modeCombo = new QComboBox(this);
    m_modeCombo->addItems({"📐 Esticar", "🎯 Centralizar", "🔍 Expandir", "🖼 Preencher"});
    QStringList modes = {"stretch", "center", "fit", "fill"};
    m_modeCombo->setCurrentIndex(modes.indexOf(ConfigManager::instance()->getWallpaperMode()));

    connect(m_modeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this, modes](int idx) {
        if (idx >= 0 && idx < modes.size())
            ConfigManager::instance()->setWallpaperMode(modes[idx]);
    });

    QPushButton *addBtn = new QPushButton("+ Adicionar Imagem", this);
    addBtn->setStyleSheet(
        "QPushButton { background: #238636; color: white; border: none; border-radius: 6px; padding: 8px 16px; font-weight: bold; }"
        "QPushButton:hover { background: #2ea043; }"
    );
    connect(addBtn, &QPushButton::clicked, this, &WallpaperSelectorDialog::addWallpaper);

    optionsLayout->addWidget(modeLabel);
    optionsLayout->addWidget(m_modeCombo);
    optionsLayout->addStretch();
    optionsLayout->addWidget(addBtn);
    mainLayout->addLayout(optionsLayout);

    // ├── Área de Miniaturas
    QScrollArea *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("QScrollArea { background: transparent; border: 1px solid #30363d; border-radius: 8px; }");

    QWidget *gridContainer = new QWidget(scroll);
    QGridLayout *grid = new QGridLayout(gridContainer);
    grid->setSpacing(12);
    grid->setContentsMargins(16, 16, 16, 16);

    QStringList wallpapers = ConfigManager::instance()->getAvailableWallpapers();
    QDir wpDir(wallpapersRoot());
    if (wpDir.exists()) {
        QStringList found = wpDir.entryList({"*.png","*.jpg","*.jpeg","*.bmp","*.svg"}, QDir::Files);
        for (const auto &f : found) {
            QString full = wpDir.absoluteFilePath(f);
            if (!wallpapers.contains(full))
                wallpapers.append(full);
        }
    }

    if (wallpapers.isEmpty()) {
        QLabel *empty = new QLabel("📭 Nenhum papel de parede encontrado.\nClique em \"+ Adicionar Imagem\" para começar!", gridContainer);
        empty->setStyleSheet("color: #6a6a8a; font-size: 14px; border: none; background: transparent;");
        empty->setAlignment(Qt::AlignCenter);
        grid->addWidget(empty, 0, 0, 1, 3);
    } else {
        int col = 0, row = 0;
        for (const auto &wp : wallpapers) {
            if (!QFileInfo::exists(wp)) continue;
            WallpaperThumbnail *thumb = new WallpaperThumbnail(wp, 180, gridContainer);
            connect(thumb, &WallpaperThumbnail::wallpaperSelected, this, [this](const QString &) {
                accept();
            });
            if (wp == ConfigManager::instance()->getCurrentWallpaper()) {
                thumb->setStyleSheet(
                    "QPushButton { background: rgba(138, 43, 226, 60); border: 2px solid #8a2be2; border-radius: 10px; }"
                    "QPushButton:hover { border: 2px solid #c71585; }"
                );
            }
            grid->addWidget(thumb, row, col);
            col++;
            if (col >= 3) { col = 0; row++; }
        }
    }

    scroll->setWidget(gridContainer);
    mainLayout->addWidget(scroll, 1);

    // ├── Botão Fechar
    QHBoxLayout *btnLayout = new QHBoxLayout();
    QPushButton *closeBtn = new QPushButton("Fechar", this);
    closeBtn->setStyleSheet(
        "QPushButton { background: transparent; color: #8b949e; border: 1px solid #30363d; "
        "border-radius: 6px; padding: 8px 20px; }"
        "QPushButton:hover { color: white; border-color: #8a2be2; }"
    );
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::reject);
    btnLayout->addStretch();
    btnLayout->addWidget(closeBtn);
    mainLayout->addLayout(btnLayout);
}

void WallpaperSelectorDialog::addWallpaper() {
    QString defaultPath = wallpapersRoot();
    if (!QDir(defaultPath).exists())
        defaultPath = QDir::homePath() + "/Imagens";

    QStringList files = QFileDialog::getOpenFileNames(this,
        "Selecionar imagens para papel de parede",
        defaultPath,
        "Imagens (*.png *.jpg *.jpeg *.bmp *.svg)");

    for (const auto &file : files)
        ConfigManager::instance()->addWallpaper(file);

    accept();
}