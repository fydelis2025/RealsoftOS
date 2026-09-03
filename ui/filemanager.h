#ifndef FILEMANAGER_H
#define FILEMANAGER_H
#include <QWidget>
#include <QLineEdit>
#include <QTreeView>
#include <QFileSystemModel>
#include <QTableView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QToolBar>
#include <QAction>
#include <QMenu>
#include <QModelIndex>
#include <QDir>

class FileManager : public QWidget {
    Q_OBJECT
public:
    explicit FileManager(const QString &rootPath = QString(), QWidget *parent = nullptr);

public slots:
    void goHome();
    void goUp();
    void goBack();
    void goForward();
    void refreshView();
    void createFolder();
    void createFile();
    void renameItem();
    void deleteItem();
    void copyItem();
    void pasteItem();
	void sendToTrash();       // ✅ Enviar para Lixeira
    void openTrash();         // ✅ Abrir Lixeira
    void restoreFromTrash();  // ✅ Restaurar da Lixeira
    void emptyTrash();        // ✅ Esvaziar Lixeira

    void openItem(const QModelIndex &index);
    void filterFiles(const QString &text);

private slots:
    void onPathEdited();
    void showContextMenu(const QPoint &pos);

private:
    void setupUI();
    void updatePathBar(const QString &path);
    QString selectedPath() const;

    QLineEdit        *m_pathBar;
    QLineEdit        *m_searchBar;
    QToolBar         *m_toolBar;
    QTreeView        *m_treeView;
    QTableView       *m_fileView;
    QFileSystemModel *m_fsModel;
    QString           m_currentPath;
    QString           m_clipboardPath;
    QStringList       m_backStack;
    QStringList       m_forwardStack;
    int               m_historyIndex;
	
	QString m_trashPath = QDir::homePath() + "/.local/share/Trash/files/";
    QString m_trashInfoPath = QDir::homePath() + "/.local/share/Trash/info/";
    bool m_inTrashView = false;
    QString m_originalPathBeforeTrash;
    QString generateTrashName(const QString &name);
};

#endif // FILEMANAGER_H