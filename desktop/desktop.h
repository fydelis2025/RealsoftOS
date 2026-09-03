#ifndef DESKTOP_H
#define DESKTOP_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QTimer>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPalette>
#include <QBrush>
#include <QPixmap>
#include <QProcess>
#include <QDateTime>
#include <QApplication>
#include <QDebug>
#include <QGraphicsDropShadowEffect>
#include <QMouseEvent>
#include "ui/filemanager.h"

class ConfigManager;
class AppDatabase;
struct AppInfo;

class DesktopWindow : public QWidget {
    Q_OBJECT
public:
    explicit DesktopWindow(QWidget *parent = nullptr);
    ~DesktopWindow();

protected:
    void mousePressEvent(QMouseEvent *event) override;

public slots:
    void loadThemeStyles(); // Permite recarregar o tema dinamicamente

private slots:
    void updateClock();
    void openStartMenu();
    void closeStartMenu();
    void toggleStartMenu();
    void updateWallpaper(const QString &path, const QString &mode);
    void openControlPanel();
    void openWallpaperSelector();
    void openPackageManager();
    void openTerminal();
    void openFileManager();
    void suspendSystem();
    void restartSystem();
    void shutdownSystem();
    void lockScreen();	
    void onStartMenuAppClicked(const QString &appName, const QString &command);

private:
     void setupUI();
    void setupTaskbar(QVBoxLayout *mainLayout);
    void setupDesktopIcons(QVBoxLayout *mainLayout);
    void setupStartMenu();
    void applyWallpaper();
    void createStartMenuApps();
    QWidget* createStartMenuCategoryButton(const QString &icon, const QString &label);
    static QString mapCategoryToDisplay(const QStringList &xdgCategories);
    // UI Components
    QLabel *m_clockLabel;
    QWidget *m_taskbar;
    QWidget *m_startMenu;
    bool m_startMenuVisible;
    QTimer *m_clockTimer;
    FileManager *m_fileManager;  // ✅ Renomeado de m_fileManagerPage
    QWidget *m_startMenuContainer;
    QVBoxLayout *m_startMenuLayout;
    QWidget *m_desktopIconsArea;
    ConfigManager *m_config;
};

#endif // DESKTOP_H