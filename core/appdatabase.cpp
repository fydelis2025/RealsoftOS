#include "appdatabase.h"
#include <QTextStream>
#include <QRegularExpression>
#include <QIcon>
#include <QApplication>
#include <QTimer>

AppDatabase* AppDatabase::m_instance = nullptr;

AppDatabase* AppDatabase::instance() {
    if (!m_instance) {
        m_instance = new AppDatabase(qApp);
    }
    return m_instance;
}

AppDatabase::AppDatabase(QObject *parent)
    : QObject(parent)
    , m_watcher(new QFileSystemWatcher(this))
{
    // Diretórios onde procurar .desktop files (ordem de prioridade)
    m_scanDirectories = {
        QDir::homePath() + "/.local/share/applications",
        "/usr/share/applications",
        "/usr/local/share/applications",
        "/var/lib/flatpak/exports/share/applications",
        "/var/lib/snapd/desktop/applications"
    };

    // Varredura inicial
    scanDirectories();

    // Monitora mudanças nos diretórios
    setupWatcher();

    qDebug() << "[AppDatabase] Descobertos" << m_apps.size() << "aplicativos do sistema";
}

void AppDatabase::setupWatcher() {
    // Adiciona diretórios existentes ao watcher
    for (const auto &dir : m_scanDirectories) {
        if (QDir(dir).exists()) {
            m_watcher->addPath(dir);
            m_watchedDirectories.append(dir);
        }
    }

    // Quando um arquivo muda em algum diretório monitorado
    connect(m_watcher, &QFileSystemWatcher::directoryChanged, this, [this](const QString &path) {
        Q_UNUSED(path)
        qDebug() << "[AppDatabase] Mudança detectada em" << path << "- rescaneando...";
        
        // Pequeno delay para garantir que o arquivo foi escrito completamente
        QTimer::singleShot(500, this, [this]() {
            scanDirectories();
            emit appsChanged();
        });
    });
}

void AppDatabase::scanDirectories() {
    QVector<AppInfo> foundApps;
    QStringList seenFiles;  // Para evitar duplicatas (prioridade do usuário)

    for (const auto &dirPath : m_scanDirectories) {
        QDir dir(dirPath);
        if (!dir.exists()) continue;

        QStringList entries = dir.entryList({"*.desktop"}, QDir::Files, QDir::Name);
        for (const auto &entry : entries) {
            QString fullPath = dir.absoluteFilePath(entry);

            // Se já vimos esse arquivo em um diretório de maior prioridade, pula
            if (seenFiles.contains(entry)) continue;
            seenFiles.append(entry);

            AppInfo app = parseDesktopFile(fullPath);
            if (app.isValid()) {
                foundApps.append(app);
            }
        }
    }

    // Detecta apps removidos
    QSet<QString> oldFiles;
    for (const auto &app : m_apps) {
        oldFiles.insert(app.desktopFile);
    }
    QSet<QString> newFiles;
    for (const auto &app : foundApps) {
        newFiles.insert(app.desktopFile);
    }

    // Se mudou, notifica
    if (m_apps != foundApps) {
        m_apps = foundApps;
    }
}

AppInfo AppDatabase::parseDesktopFile(const QString &path) {
    AppInfo info;
    info.desktopFile = path;

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return info;

    QTextStream in(&file);
    bool inDesktopEntry = false;

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();

        if (line.startsWith("[Desktop Entry]")) {
            inDesktopEntry = true;
            continue;
        }

        if (!inDesktopEntry) continue;
        if (line.startsWith("[")) break; // Próxima seção

        // Pula comentários e vazias
        if (line.isEmpty() || line.startsWith("#")) continue;

        int eqPos = line.indexOf('=');
        if (eqPos < 0) continue;

        QString key = line.left(eqPos).trimmed();
        QString value = line.mid(eqPos + 1).trimmed();

        if (key == "Name") {
            info.name = value;
        } else if (key == "GenericName") {
            info.genericName = value;
        } else if (key == "Exec") {
            // Remove placeholders como %f, %F, %u, %U, %i, %c, %k
            info.exec = value;
            info.exec.remove(QRegularExpression("%[fFuUick]"));
            info.exec = info.exec.trimmed();
        } else if (key == "Icon") {
            info.icon = value;
        } else if (key == "Comment") {
            info.comment = value;
        } else if (key == "Categories") {
            info.categories = value.split(';', Qt::SkipEmptyParts);
        } else if (key == "NoDisplay") {
            info.noDisplay = (value == "true");
        } else if (key == "Terminal") {
            info.terminal = value;
        }
    }

    file.close();

    // Se o app executa no terminal, ajusta o comando
    if (info.terminal == "true" && !info.exec.isEmpty()) {
        // Alguns apps já vêm com xterm -e, outros precisam ser wrappados
        if (!info.exec.startsWith("xterm") && !info.exec.startsWith("gnome-terminal")) {
            info.exec = "xterm -e " + info.exec;
        }
    }

    return info;
}

QString AppDatabase::mapCategory(const QString &xdgCategory) const {
    for (auto it = s_categoryMapping.begin(); it != s_categoryMapping.end(); ++it) {
        if (xdgCategory.contains(it.key(), Qt::CaseInsensitive)) {
            return it.value();
        }
    }
    return "tools"; // Categoria padrão
}

QVector<AppInfo> AppDatabase::allApps() const {
    return m_apps;
}

QVector<AppInfo> AppDatabase::appsByCategory(const QString &category) const {
    if (category == "all") return m_apps;

    QVector<AppInfo> result;
    for (const auto &app : m_apps) {
        // Verifica se alguma categoria do app mapeia para a categoria solicitada
        bool matches = false;
        for (const auto &xdgCat : app.categories) {
            QString mapped = mapCategory(xdgCat);
            if (mapped == category) {
                matches = true;
                break;
            }
        }
        if (matches) {
            result.append(app);
        }
    }
    return result;
}

QVector<AppInfo> AppDatabase::searchApps(const QString &query) const {
    if (query.isEmpty()) return m_apps;

    QVector<AppInfo> results;
    QString lowerQuery = query.toLower();

    for (const auto &app : m_apps) {
        if (app.name.toLower().contains(lowerQuery) ||
            app.genericName.toLower().contains(lowerQuery) ||
            app.comment.toLower().contains(lowerQuery) ||
            app.exec.toLower().contains(lowerQuery)) {
            results.append(app);
        }
    }
    return results;
}

QStringList AppDatabase::availableCategories() const {
    QSet<QString> cats;
    cats.insert("all");
    for (const auto &app : m_apps) {
        for (const auto &xdgCat : app.categories) {
            QString mapped = mapCategory(xdgCat);
            cats.insert(mapped);
        }
    }
    return cats.values();
}

QString AppDatabase::resolveIconPath(const QString &iconName) const {
    if (iconName.isEmpty()) return QString();

    // Verifica cache
    if (m_iconCache.contains(iconName))
        return m_iconCache[iconName];

    // Se é um caminho absoluto, usa direto
    if (QFileInfo::exists(iconName)) {
        m_iconCache[iconName] = iconName;
        return iconName;
    }

    // Procura nos temas de ícone
    QStringList iconDirs = {
        "/usr/share/icons/Adwaita/48x48/apps",
        "/usr/share/icons/Adwaita/32x32/apps",
        "/usr/share/icons/hicolor/48x48/apps",
        "/usr/share/icons/hicolor/32x32/apps",
        "/usr/share/icons/hicolor/scalable/apps",
        "/usr/share/icons/gnome/48x48/apps",
        "/usr/share/icons/breeze/apps/48",
        "/usr/share/pixmaps",
        QDir::homePath() + "/.local/share/icons"
    };

    QStringList extensions = {".png", ".svg", ".xpm", ".jpg"};

    for (const auto &dir : iconDirs) {
        QDir d(dir);
        if (!d.exists()) continue;

        for (const auto &ext : extensions) {
            QString iconPath = d.absoluteFilePath(iconName + ext);
            if (QFileInfo::exists(iconPath)) {
                m_iconCache[iconName] = iconPath;
                return iconPath;
            }
        }

        // Tenta com o nome inteiro (já com extensão)
        QString iconPath = d.absoluteFilePath(iconName);
        if (QFileInfo::exists(iconPath)) {
            m_iconCache[iconName] = iconPath;
            return iconPath;
        }
    }

    return QString(); // Não encontrou
}

void AppDatabase::refresh() {
    scanDirectories();
    emit appsChanged();
}
