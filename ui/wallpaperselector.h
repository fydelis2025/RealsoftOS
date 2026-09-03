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
#include <QGroupBox>
#include <QComboBox>
#include <QMessageBox>
#include <QDebug>
#include "core/configmanager.h"

class WallpaperThumbnail : public QPushButton {
    Q_OBJECT
public:
    WallpaperThumbnail(const QString &path, int size = 200, QWidget *parent = nullptr);
    QString path() const { return m_path; }

signals:
    void wallpaperSelected(const QString &path);

private:
    QString m_path;
};

class WallpaperSelectorDialog : public QDialog {
    Q_OBJECT
public:
    explicit WallpaperSelectorDialog(QWidget *parent = nullptr);

private slots:
    void addWallpaper();

private:
    QComboBox *m_modeCombo;
};

#endif // WALLPAPERSELECTOR_H