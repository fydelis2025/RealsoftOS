#ifndef WALLPAPERSELECTOR_H
#define WALLPAPERSELECTOR_H

#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QLabel>
#include <QPushButton>
#include <QFileDialog>
#include <QDir>
#include <QFileInfo>
#include <QPixmap>
#include <QComboBox>
#include "core/configmanager.h"

class WallpaperThumbnail : public QPushButton {
    Q_OBJECT
public:
    WallpaperThumbnail(const QString &path, int size = 200, QWidget *parent = nullptr)
        : QPushButton(parent), m_path(path) {
        setFixedSize(size + 20, size * 0.6 + 40);
        QVBoxLayout *layout = new QVBoxLayout(this);
        QLabel *thumb = new QLabel(this);
        thumb->setPixmap(QPixmap(path).scaled(size, size * 0.55, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        layout->addWidget(thumb);
        
        connect(this, &QPushButton::clicked, this, [this]() {
            ConfigManager::instance()->setCurrentWallpaper(m_path);
        });
    }
private:
    QString m_path;
};

class WallpaperSelectorDialog : public QDialog {
    Q_OBJECT
public:
    WallpaperSelectorDialog(QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("Gerenciar Papéis de Parede");
        setFixedSize(800, 550);
        setStyleSheet("background-color: #0a0e1a; color: #c9d1d9;");
        QVBoxLayout *mainLayout = new QVBoxLayout(this);
        
        QScrollArea *scroll = new QScrollArea(this);
        scroll->setWidgetResizable(true);
        QWidget *gridContainer = new QWidget(scroll);
        QGridLayout *grid = new QGridLayout(gridContainer);
        
        QStringList wallpapers = ConfigManager::instance()->getAvailableWallpapers();
        int col = 0, row = 0;
        for (const auto &wp : wallpapers) {
            if (!QFileInfo::exists(wp)) continue;
            WallpaperThumbnail *thumb = new WallpaperThumbnail(wp, 180, gridContainer);
            grid->addWidget(thumb, row, col++);
            if (col >= 3) { col = 0; row++; }
        }
        scroll->setWidget(gridContainer);
        mainLayout->addWidget(scroll);
    }
};

#endif // WALLPAPERSELECTOR_H
