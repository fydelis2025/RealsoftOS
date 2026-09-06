#ifndef APPDATABASE_H
#define APPDATABASE_H

#include <QObject>
#include <QVector>
#include <QString>
#include <QFileSystemWatcher>
#include <QDir>
#include <QFileInfo>
#include <QSettings>
#include <QDebug>
#include <QIcon>
#include <QPixmap>
#include <QStandardPaths>

// Estrutura que representa um aplicativo descoberto do sistema
struct AppInfo {
    QString name;           
    QString genericName;    
    QString exec;           
    QString icon;           
    QString comment;        
    QStringList categories; 
    QString desktopFile;    
    bool noDisplay;         
    QString terminal;       

    bool isValid() const {
        return !name.isEmpty() && !exec.isEmpty() && !noDisplay;
    }

    // Adicione este operador para permitir a comparação vetorial
    bool operator==(const AppInfo &other) const {
        return desktopFile == other.desktopFile && name == other.name && exec == other.exec;
    }
    bool operator!=(const AppInfo &other) const {
        return !(*this == other);
    }
};

// Mapeamento de categorias do .desktop para nossas categorias internas
static QMap<QString, QString> s_categoryMapping = {
    {"Network",           "internet"},
    {"WebBrowser",        "internet"},
    {"Email",             "internet"},
    {"InstantMessaging",  "internet"},
    {"FileTransfer",      "internet"},

    {"System",            "system"},
    {"Utility",           "system"},
    {"Monitor",           "system"},
    {"TerminalEmulator",  "system"},
    {"FileManager",       "system"},
    {"PackageManager",    "system"},

    {"Development",       "dev"},
    {"IDE",               "dev"},
    {"TextEditor",        "dev"},
    {"Debugger",          "dev"},

    {"Audio",             "entertainment"},
    {"Video",             "entertainment"},
    {"Player",            "entertainment"},
    {"Graphics",          "entertainment"},

    {"Network",           "network"},
    {"RemoteAccess",      "network"},

    {"Office",            "tools"},
    {"Calculator",        "tools"},
    {"Archiving",         "tools"},
    {"Screenshot",        "tools"},

    {"Settings",          "settings"},
    {"HardwareSettings",  "settings"},
    {"DesktopSettings",   "settings"},
    {"Security",          "settings"}
};

// ============================================================
// AppDatabase: singleton que descobre e monitora apps
// ============================================================
class AppDatabase : public QObject {
    Q_OBJECT
public:
    static AppDatabase* instance();

    // Lista todos os apps (com cache)
    QVector<AppInfo> allApps() const;
    
    // Filtrados por categoria
    QVector<AppInfo> appsByCategory(const QString &category) const;
    
    // Busca por texto
    QVector<AppInfo> searchApps(const QString &query) const;

    // Obtém as categorias disponíveis (dinâmicas)
    QStringList availableCategories() const;

    // Atualiza manualmente (força rescaneamento)
    void refresh();

    // Obtém o caminho do ícone de um app
    QString resolveIconPath(const QString &iconName) const;

signals:
    void appsChanged();          // Disparado quando apps são instalados/removidos
    void appInstalled(const AppInfo &app);
    void appRemoved(const QString &desktopFile);

private:
    explicit AppDatabase(QObject *parent = nullptr);
    static AppDatabase *m_instance;

    void scanDirectories();
    AppInfo parseDesktopFile(const QString &path);
    QString mapCategory(const QString &xdgCategory) const;
    void setupWatcher();

    QVector<AppInfo> m_apps;
    QFileSystemWatcher *m_watcher;
    QStringList m_watchedDirectories;

    // Cache de ícones
    mutable QMap<QString, QString> m_iconCache;

    // Diretórios padrão do XDG
    QStringList m_scanDirectories;
};

#endif // APPDATABASE_H
