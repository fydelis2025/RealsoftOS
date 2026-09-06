#include "configmanager.h"

ConfigManager* ConfigManager::m_instance = nullptr;

ConfigManager* ConfigManager::instance() {
    if (!m_instance)
        m_instance = new ConfigManager();
    return m_instance;
}

ConfigManager::ConfigManager(QObject *parent) : QObject(parent) {
    // Caminhos de busca: primeiro local do usuário, depois /etc/realsoft/
    QStringList searchPaths = {
        QDir::homePath() + "/.config/realsoft/config.json",
        "/etc/realsoft/config.json",
        QCoreApplication::applicationDirPath() + "/config.json"
    };

    for (const auto &path : searchPaths) {
        if (QFile::exists(path)) {
            m_configPath = path;
            break;
        }
    }

    if (m_configPath.isEmpty()) {
        m_configPath = QDir::homePath() + "/.config/realsoft/config.json";
    }

    // Config padrão
    m_defaults = QJsonObject {
        {"theme", QJsonObject {
            {"name", "Default Dark"},
            {"primary_color", "#8a2be2"},
            {"secondary_color", "#c71585"},
            {"accent_color", "#00d4ff"},
            {"bg_dark", "#0a0e1a"},
            {"bg_card", "rgba(18, 25, 45, 200)"},
            {"text_primary", "#f0f0ff"},
            {"text_secondary", "#a0a0c0"}
        }},
        {"wallpaper", QJsonObject {
            {"current", "/usr/share/realsoft/wallpapers/default.png"},
            {"mode", "stretch"},
            {"available", QJsonArray {
                "/usr/share/realsoft/wallpapers/default.png"
            }},
            {"login_background", "/usr/share/realsoft/wallpapers/login.jpg"}
        }},
        {"login", QJsonObject {
            {"show_logo", true},
            {"logo_text", "REALSOFT"},
            {"subtitle_text", "Ambiente Seguro Debian"},
            {"blur_background", true},
            {"blur_radius", 15},
            {"card_opacity", 180}
        }},
        {"sound", QJsonObject {
            {"volume", 75},
            {"muted", false}
        }},
        {"display", QJsonObject {
            {"brightness", 100},
            {"resolution", "1920x1080"},
            {"refresh_rate", 60}
        }},
        {"power", QJsonObject {
            {"screen_off_minutes", 10},
            {"sleep_minutes", 30},
            {"suspend_on_lid_close", true},
            {"auto_shutdown_hours", 0}
        }},
        {"taskbar", QJsonObject {
            {"position", "bottom"},
            {"height", 50},
            {"opacity", 220},
            {"show_clock", true},
            {"show_power_button", true}
        }},
        {"language", "pt_BR"}
    };

    load(m_configPath);
}

bool ConfigManager::load(const QString &path) {
    if (!path.isEmpty())
        m_configPath = path;

    QFile file(m_configPath);
    if (!file.exists()) {
        m_config = m_defaults;
        save();
        return true;
    }

    if (!file.open(QIODevice::ReadOnly))
        return false;

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();

    if (doc.isNull() || !doc.isObject()) {
        m_config = m_defaults;
        return false;
    }

    m_config = doc.object();
    return true;
}

bool ConfigManager::save() {
    QDir().mkpath(QFileInfo(m_configPath).absolutePath());
    QFile file(m_configPath);
    if (!file.open(QIODevice::WriteOnly))
        return false;

    QJsonDocument doc(m_config);
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    return true;
}

// --- Getters ---

QJsonObject ConfigManager::getTheme() const {
    return m_config["theme"].toObject();
}

QString ConfigManager::getCurrentWallpaper() const {
    return m_config["wallpaper"].toObject()["current"].toString();
}

QStringList ConfigManager::getAvailableWallpapers() const {
    QStringList list;
    QJsonArray arr = m_config["wallpaper"].toObject()["available"].toArray();
    for (const auto &v : arr)
        list.append(v.toString());
    return list;
}

QString ConfigManager::getLoginBackground() const {
    return m_config["wallpaper"].toObject()["login_background"].toString();
}

QString ConfigManager::getWallpaperMode() const {
    return m_config["wallpaper"].toObject()["mode"].toString();
}

int ConfigManager::getLoginBlurRadius() const {
    return m_config["login"].toObject()["blur_radius"].toInt();
}

bool ConfigManager::getLoginBlurEnabled() const {
    return m_config["login"].toObject()["blur_background"].toBool();
}

bool ConfigManager::getLoginShowLogo() const {
    return m_config["login"].toObject()["show_logo"].toBool();
}

QString ConfigManager::getLoginLogoText() const {
    return m_config["login"].toObject()["logo_text"].toString();
}

QString ConfigManager::getLoginSubtitle() const {
    return m_config["login"].toObject()["subtitle_text"].toString();
}

int ConfigManager::getLoginCardOpacity() const {
    return m_config["login"].toObject()["card_opacity"].toInt();
}

int ConfigManager::getVolume() const {
    return m_config["sound"].toObject()["volume"].toInt();
}

bool ConfigManager::isMuted() const {
    return m_config["sound"].toObject()["muted"].toBool();
}

int ConfigManager::getBrightness() const {
    return m_config["display"].toObject()["brightness"].toInt();
}

int ConfigManager::getScreenOffMinutes() const {
    return m_config["power"].toObject()["screen_off_minutes"].toInt();
}

int ConfigManager::getSleepMinutes() const {
    return m_config["power"].toObject()["sleep_minutes"].toInt();
}

bool ConfigManager::getSuspendOnLidClose() const {
    return m_config["power"].toObject()["suspend_on_lid_close"].toBool();
}

int ConfigManager::getAutoShutdownHours() const {
    return m_config["power"].toObject()["auto_shutdown_hours"].toInt();
}

// --- Setters ---

void ConfigManager::setCurrentWallpaper(const QString &path) {
    QJsonObject wp = m_config["wallpaper"].toObject();
    wp["current"] = path;
    m_config["wallpaper"] = wp;
    save();
    emit wallpaperChanged(path, getWallpaperMode());
}

void ConfigManager::setWallpaperMode(const QString &mode) {
    QJsonObject wp = m_config["wallpaper"].toObject();
    wp["mode"] = mode;
    m_config["wallpaper"] = wp;
    save();
    emit wallpaperChanged(getCurrentWallpaper(), mode);
}

void ConfigManager::addWallpaper(const QString &path) {
    QJsonObject wp = m_config["wallpaper"].toObject();
    QJsonArray arr = wp["available"].toArray();
    if (!arr.contains(path)) {
        arr.append(path);
        wp["available"] = arr;
        m_config["wallpaper"] = wp;
        save();
    }
}

void ConfigManager::removeWallpaper(const QString &path) {
    QJsonObject wp = m_config["wallpaper"].toObject();
    QJsonArray arr = wp["available"].toArray();
    for (int i = 0; i < arr.size(); ++i) {
        if (arr[i].toString() == path) {
            arr.removeAt(i);
            break;
        }
    }
    wp["available"] = arr;
    if (wp["current"].toString() == path) {
        wp["current"] = arr.size() > 0 ? arr[0].toString() : "";
    }
    m_config["wallpaper"] = wp;
    save();
}

void ConfigManager::setVolume(int vol) {
    QJsonObject s = m_config["sound"].toObject();
    s["volume"] = qBound(0, vol, 100);
    m_config["sound"] = s;
    save();
    emit volumeChanged(s["volume"].toInt());
}

void ConfigManager::setMuted(bool muted) {
    QJsonObject s = m_config["sound"].toObject();
    s["muted"] = muted;
    m_config["sound"] = s;
    save();
}

void ConfigManager::setBrightness(int brightness) {
    QJsonObject d = m_config["display"].toObject();
    d["brightness"] = qBound(0, brightness, 100);
    m_config["display"] = d;
    save();
    emit brightnessChanged(d["brightness"].toInt());
}

void ConfigManager::setScreenOffMinutes(int mins) {
    QJsonObject p = m_config["power"].toObject();
    p["screen_off_minutes"] = mins;
    m_config["power"] = p;
    save();
    emit powerSettingsChanged();
}

void ConfigManager::setSleepMinutes(int mins) {
    QJsonObject p = m_config["power"].toObject();
    p["sleep_minutes"] = mins;
    m_config["power"] = p;
    save();
    emit powerSettingsChanged();
}

void ConfigManager::setSuspendOnLidClose(bool suspend) {
    QJsonObject p = m_config["power"].toObject();
    p["suspend_on_lid_close"] = suspend;
    m_config["power"] = p;
    save();
    emit powerSettingsChanged();
}

void ConfigManager::setAutoShutdownHours(int hours) {
    QJsonObject p = m_config["power"].toObject();
    p["auto_shutdown_hours"] = hours;
    m_config["power"] = p;
    save();
    emit powerSettingsChanged();
}

void ConfigManager::setLoginBlurEnabled(bool enabled) {
    QJsonObject l = m_config["login"].toObject();
    l["blur_background"] = enabled;
    m_config["login"] = l;
    save();
}

void ConfigManager::setLoginBlurRadius(int radius) {
    QJsonObject l = m_config["login"].toObject();
    l["blur_radius"] = radius;
    m_config["login"] = l;
    save();
}
