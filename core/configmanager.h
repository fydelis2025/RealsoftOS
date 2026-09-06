#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <QObject>
#include <QString>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QFile>
#include <QDir>
#include <QStandardPaths>
#include <QDebug>
#include <QCoreApplication>

class ConfigManager : public QObject {
    Q_OBJECT
public:
    static ConfigManager* instance();

    bool load(const QString &path = QString());
    bool save();

    // Getters
    QJsonObject getTheme() const;
    QString getCurrentWallpaper() const;
    QStringList getAvailableWallpapers() const;
    QString getLoginBackground() const;
    QString getWallpaperMode() const;
    int getLoginBlurRadius() const;
    bool getLoginBlurEnabled() const;
    bool getLoginShowLogo() const;
    QString getLoginLogoText() const;
    QString getLoginSubtitle() const;
    int getLoginCardOpacity() const;

    int getVolume() const;
    bool isMuted() const;
    int getBrightness() const;
    int getScreenOffMinutes() const;
    int getSleepMinutes() const;
    bool getSuspendOnLidClose() const;
    int getAutoShutdownHours() const;

    // Setters
    void setCurrentWallpaper(const QString &path);
    void setWallpaperMode(const QString &mode);
    void addWallpaper(const QString &path);
    void removeWallpaper(const QString &path);
    void setVolume(int vol);
    void setMuted(bool muted);
    void setBrightness(int brightness);
    void setScreenOffMinutes(int mins);
    void setSleepMinutes(int mins);
    void setSuspendOnLidClose(bool suspend);
    void setAutoShutdownHours(int hours);
    void setLoginBlurEnabled(bool enabled);
    void setLoginBlurRadius(int radius);

    QString configPath() const { return m_configPath; }

signals:
    void wallpaperChanged(const QString &path, const QString &mode);
    void themeChanged(const QJsonObject &theme);
    void volumeChanged(int volume);
    void brightnessChanged(int brightness);
    void powerSettingsChanged();

private:
    explicit ConfigManager(QObject *parent = nullptr);
    static ConfigManager *m_instance;

    QString m_configPath;
    QJsonObject m_config;
    QJsonObject m_defaults;
};

#endif // CONFIGMANAGER_H
