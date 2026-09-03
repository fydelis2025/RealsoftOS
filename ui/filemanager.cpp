#include "filemanager.h"
#include <QDir>
#include <QFileDialog>
#include <QMessageBox>
#include <QInputDialog>
#include <QFile>
#include <QFileInfo>
#include <QDateTime>
#include <QDebug>
#include <QHeaderView>
#include <QDesktopServices>
#include <QUrl>
#include <QTextStream>

FileManager::FileManager(const QString &rootPath, QWidget *parent)
    : QWidget(parent), m_historyIndex(-1)
{
    m_currentPath = rootPath.isEmpty() ? QDir::homePath() : rootPath;
    m_fsModel = new QFileSystemModel(this);
    m_fsModel->setRootPath(QDir::rootPath());
    m_fsModel->setFilter(QDir::AllDirs | QDir::Files | QDir::NoDotAndDotDot);
    setupUI();
    m_fileView->setRootIndex(m_fsModel->index(m_currentPath));
    updatePathBar(m_currentPath);
}

void FileManager::setupUI() {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(2);

    QHBoxLayout *navLayout = new QHBoxLayout();
    m_toolBar = new QToolBar(this);

    QAction *actHome  = m_toolBar->addAction("🏠");
    QAction *actUp    = m_toolBar->addAction("⬆");
    QAction *actBack  = m_toolBar->addAction("◀");
    QAction *actFwd   = m_toolBar->addAction("▶");
    m_toolBar->addSeparator();
    QAction *actFresh = m_toolBar->addAction("🔄");
    QAction *actNewF  = m_toolBar->addAction("📁+");
    QAction *actNewFi = m_toolBar->addAction("📄+");
    QAction *actRen   = m_toolBar->addAction("✏ Renomear");
    QAction *actDel   = m_toolBar->addAction("🗑 Excluir");

    connect(actHome,  &QAction::triggered, this, &FileManager::goHome);
    connect(actUp,    &QAction::triggered, this, &FileManager::goUp);
    connect(actBack,  &QAction::triggered, this, &FileManager::goBack);
    connect(actFwd,   &QAction::triggered, this, &FileManager::goForward);
    connect(actFresh, &QAction::triggered, this, &FileManager::refreshView);
    connect(actNewF,  &QAction::triggered, this, &FileManager::createFolder);
    connect(actNewFi, &QAction::triggered, this, &FileManager::createFile);
    connect(actRen,   &QAction::triggered, this, &FileManager::renameItem);
    connect(actDel,   &QAction::triggered, this, &FileManager::deleteItem);

    m_toolBar->addSeparator();
    QAction *actTrashOpen  = m_toolBar->addAction("🗑️ Lixeira");
    QAction *actTrashSend  = m_toolBar->addAction("➡ Lixeira");
    QAction *actTrashRest  = m_toolBar->addAction("↩ Restaurar");
    QAction *actTrashEmpty = m_toolBar->addAction("🗑 Esvaziar");

    connect(actTrashOpen,  &QAction::triggered, this, &FileManager::openTrash);
    connect(actTrashSend,  &QAction::triggered, this, &FileManager::sendToTrash);
    connect(actTrashRest,  &QAction::triggered, this, &FileManager::restoreFromTrash);
    connect(actTrashEmpty, &QAction::triggered, this, &FileManager::emptyTrash);

    m_pathBar = new QLineEdit(this);
    m_pathBar->setPlaceholderText("Caminho...");
    connect(m_pathBar, &QLineEdit::returnPressed, this, &FileManager::onPathEdited);

    m_searchBar = new QLineEdit(this);
    m_searchBar->setPlaceholderText("🔍 Filtrar...");
    connect(m_searchBar, &QLineEdit::textEdited, this, &FileManager::filterFiles);

    navLayout->addWidget(m_toolBar);
    navLayout->addWidget(m_pathBar, 1);
    navLayout->addWidget(m_searchBar);

    QHBoxLayout *panels = new QHBoxLayout();

    m_treeView = new QTreeView(this);
    m_treeView->setModel(m_fsModel);
    m_treeView->setRootIndex(m_fsModel->index(QDir::rootPath()));
    m_treeView->setColumnHidden(1, true);
    m_treeView->setColumnHidden(2, true);
    m_treeView->setColumnHidden(3, true);
    m_treeView->setFixedWidth(220);
    connect(m_treeView, &QTreeView::clicked, this, [this](const QModelIndex &idx){
        m_inTrashView = false;
        m_currentPath = m_fsModel->filePath(idx);
        m_fileView->setRootIndex(idx);
        updatePathBar(m_currentPath);
    });

    m_fileView = new QTableView(this);
    m_fileView->setModel(m_fsModel);
    m_fileView->setRootIndex(m_fsModel->index(m_currentPath));
    m_fileView->setSortingEnabled(true);
    m_fileView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_fileView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_fileView->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_fileView, &QTableView::doubleClicked, this, &FileManager::openItem);
    connect(m_fileView, &QTableView::customContextMenuRequested, this, &FileManager::showContextMenu);

    panels->addWidget(m_treeView);
    panels->addWidget(m_fileView, 1);

    mainLayout->addLayout(navLayout);
    mainLayout->addLayout(panels);

    setStyleSheet(
        "FileManager { background-color: #0a0e1a; }"
        "QLineEdit { padding: 6px; border: 1px solid #2a1b4d; border-radius: 6px; background: rgba(18,25,45,200); color: #f0f0ff; }"
        "QToolBar { background: #0f1325; border: none; spacing: 4px; }"
        "QAction { color: white; }"
        "QTreeView, QTableView { background: rgba(12,18,34,200); border: 1px solid #2a1b4d; color: #e0e0ff; gridline-color: #2a1b4d; }"
        "QTreeView::item, QTableView::item { padding: 4px; }"
        "QTreeView::item:selected, QTableView::item:selected { background: rgba(138,43,226,80); }"
        "QHeaderView::section { background: #0f1325; color: #a0a0c0; padding: 6px; border: none; border-bottom: 1px solid #2a1b4d; }"
    );
}

void FileManager::updatePathBar(const QString &path) {
    m_pathBar->setText(path);
}

void FileManager::onPathEdited() {
    QString path = m_pathBar->text().trimmed();
    QDir dir(path);
    if (dir.exists()) {
        m_inTrashView = false;
        m_backStack.append(m_currentPath);
        m_forwardStack.clear();
        m_historyIndex = m_backStack.size() - 1;
        m_currentPath = path;
        m_fileView->setRootIndex(m_fsModel->index(path));
        m_treeView->setCurrentIndex(m_fsModel->index(path));
    } else {
        QMessageBox::warning(this, "Caminho Inválido", "O diretório não existe.");
    }
}

void FileManager::goHome() {
    m_inTrashView = false;
    m_currentPath = QDir::homePath();
    m_fileView->setRootIndex(m_fsModel->index(m_currentPath));
    m_treeView->setCurrentIndex(m_fsModel->index(m_currentPath));
    updatePathBar(m_currentPath);
}

void FileManager::goUp() {
    if (m_inTrashView) {
        m_inTrashView = false;
        m_currentPath = m_originalPathBeforeTrash;
        m_fileView->setRootIndex(m_fsModel->index(m_currentPath));
        m_treeView->setCurrentIndex(m_fsModel->index(m_currentPath));
        updatePathBar(m_currentPath);
        return;
    }
    QDir dir(m_currentPath);
    if (dir.cdUp()) {
        m_currentPath = dir.absolutePath();
        m_fileView->setRootIndex(m_fsModel->index(m_currentPath));
        m_treeView->setCurrentIndex(m_fsModel->index(m_currentPath));
        updatePathBar(m_currentPath);
    }
}

void FileManager::goBack() {
    if (m_historyIndex >= 0) {
        m_forwardStack.prepend(m_currentPath);
        m_currentPath = m_backStack.takeAt(m_historyIndex--);
        m_fileView->setRootIndex(m_fsModel->index(m_currentPath));
        updatePathBar(m_currentPath);
    }
}

void FileManager::goForward() {
    if (!m_forwardStack.isEmpty()) {
        m_backStack.append(m_currentPath);
        m_currentPath = m_forwardStack.takeFirst();
        m_fileView->setRootIndex(m_fsModel->index(m_currentPath));
        updatePathBar(m_currentPath);
        m_historyIndex = m_backStack.size() - 1;
    }
}

void FileManager::refreshView() {
    m_fsModel->setRootPath("");
    m_fsModel->setRootPath(QDir::rootPath());
    m_fileView->setRootIndex(m_fsModel->index(m_currentPath));
}

void FileManager::createFolder() {
    bool ok;
    QString name = QInputDialog::getText(this, "Nova Pasta", "Nome:", QLineEdit::Normal, "", &ok);
    if (ok && !name.trimmed().isEmpty()) {
        QDir dir(m_currentPath);
        if (!dir.mkdir(name))
            QMessageBox::warning(this, "Erro", "Não foi possível criar a pasta.");
    }
}

void FileManager::createFile() {
    bool ok;
    QString name = QInputDialog::getText(this, "Novo Arquivo", "Nome:", QLineEdit::Normal, "", &ok);
    if (ok && !name.trimmed().isEmpty()) {
        QFile f(m_currentPath + "/" + name);
        if (!f.open(QIODevice::WriteOnly | QIODevice::Text))
            QMessageBox::warning(this, "Erro", "Não foi possível criar o arquivo.");
    }
}

void FileManager::renameItem() {
    QString path = selectedPath();
    if (path.isEmpty()) return;
    QFileInfo info(path);
    bool ok;
    QString novo = QInputDialog::getText(this, "Renomear", "Novo nome:", QLineEdit::Normal, info.fileName(), &ok);
    if (ok && !novo.trimmed().isEmpty()) {
        QDir dir(info.absolutePath());
        if (!dir.rename(info.fileName(), novo.trimmed()))
            QMessageBox::warning(this, "Erro", "Não foi possível renomear.");
    }
}

void FileManager::deleteItem() {
    QString path = selectedPath();
    if (path.isEmpty()) return;
    auto r = QMessageBox::question(this, "Excluir Permanentemente", "Tem certeza?\n" + path + "\n\nEsta ação não pode ser desfeita!");
    if (r == QMessageBox::Yes) {
        QFileInfo info(path);
        if (info.isDir()) {
            QDir dir(path);
            if (!dir.removeRecursively())
                QMessageBox::warning(this, "Erro", "Não foi possível excluir a pasta.");
        } else {
            QFile f(path);
            if (!f.remove())
                QMessageBox::warning(this, "Erro", "Não foi possível excluir.");
        }
    }
}

void FileManager::copyItem() {
    m_clipboardPath = selectedPath();
}

void FileManager::pasteItem() {
    if (m_clipboardPath.isEmpty()) return;
    QFileInfo info(m_clipboardPath);
    QString destino = m_currentPath + "/" + info.fileName();
    if (info.isDir()) {
        QMessageBox::information(this, "Aviso", "Copiar pastas em desenvolvimento.");
        return;
    }
    if (QFile::copy(m_clipboardPath, destino))
        refreshView();
    else
        QMessageBox::warning(this, "Erro", "Não foi possível copiar.");
}

void FileManager::openItem(const QModelIndex &index) {
    QString path = m_fsModel->filePath(index);
    QFileInfo info(path);
    if (info.isDir()) {
        m_backStack.append(m_currentPath);
        m_forwardStack.clear();
        m_historyIndex = m_backStack.size() - 1;
        m_currentPath = path;
        m_fileView->setRootIndex(index);
        updatePathBar(path);
        m_treeView->setCurrentIndex(index);
    } else {
        QDesktopServices::openUrl(QUrl::fromLocalFile(path));
    }
}

void FileManager::filterFiles(const QString &text) {
    m_fsModel->setNameFilters(QStringList() << "*" + text + "*");
    m_fsModel->setNameFilterDisables(text.isEmpty());
}

void FileManager::showContextMenu(const QPoint &pos) {
    QMenu menu(this);
    menu.addAction("📁 Nova Pasta",   this, &FileManager::createFolder);
    menu.addAction("📄 Novo Arquivo", this, &FileManager::createFile);
    menu.addSeparator();
    menu.addAction("📋 Copiar",  this, &FileManager::copyItem);
    menu.addAction("📂 Colar",  this, &FileManager::pasteItem);
    menu.addAction("✏ Renomear",this, &FileManager::renameItem);

    if (m_inTrashView) {
        menu.addAction("↩ Restaurar", this, &FileManager::restoreFromTrash);
        menu.addSeparator();
        menu.addAction("🗑 Esvaziar Lixeira", this, &FileManager::emptyTrash);
    } else {
        menu.addAction("➡ Enviar para Lixeira", this, &FileManager::sendToTrash);
        menu.addAction("🗑 Excluir Permanentemente", this, &FileManager::deleteItem);
    }

    menu.exec(m_fileView->mapToGlobal(pos));
}

QString FileManager::selectedPath() const {
    auto idx = m_fileView->selectionModel()->currentIndex();
    if (!idx.isValid()) return QString();
    return m_fsModel->filePath(idx);
}

QString FileManager::generateTrashName(const QString &name) {
    QString base = name;
    QString ext;
    int dot = name.lastIndexOf('.');
    if (dot > 0) {
        base = name.left(dot);
        ext = name.mid(dot);
    }
    QString candidate = name;
    int counter = 1;
    while (QFile::exists(m_trashPath + candidate)) {
        candidate = QString("%1_%2%3").arg(base).arg(counter++).arg(ext);
    }
    return candidate;
}

void FileManager::sendToTrash() {
    QString path = selectedPath();
    if (path.isEmpty()) return;
    QFileInfo info(path);
    if (!info.exists()) return;

    QDir dir;
    dir.mkpath(m_trashPath);
    dir.mkpath(m_trashInfoPath);

    QString trashName = generateTrashName(info.fileName());
    QString destFile = m_trashPath + trashName;

    if (!QFile::rename(path, destFile)) {
        QMessageBox::warning(this, "Erro", "Não foi possível mover para a lixeira.\nVerifique permissões.");
        return;
    }

    QFile infoFile(m_trashInfoPath + trashName + ".trashinfo");
    if (infoFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&infoFile);
        QString date = QDateTime::currentDateTime().toString("yyyy-MM-dd'T'HH:mm:ss");
        out << "[Trash Info]\n";
        out << "Path=" << path << "\n";
        out << "DeletionDate=" << date << "\n";
        infoFile.close();
    }

    refreshView();
    QMessageBox::information(this, "Lixeira", "Arquivo enviado para a lixeira ✅");
}

void FileManager::openTrash() {
    m_inTrashView = true;
    m_originalPathBeforeTrash = m_currentPath;
    m_currentPath = m_trashPath;
    m_fileView->setRootIndex(m_fsModel->index(m_currentPath));
    updatePathBar("🗑️ Lixeira");
}

void FileManager::restoreFromTrash() {
    QString fileName = QFileInfo(selectedPath()).fileName();
    QString infoFilePath = m_trashInfoPath + fileName + ".trashinfo";
    QFile infoFile(infoFilePath);
    if (!infoFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Erro", "Não foi possível ler as informações.");
        return;
    }

    QString originalPath;
    QTextStream in(&infoFile);
    while (!in.atEnd()) {
        QString line = in.readLine();
        if (line.startsWith("Path=")) {
            originalPath = line.mid(5);
            break;
        }
    }
    infoFile.close();

    if (originalPath.isEmpty()) {
        QMessageBox::warning(this, "Erro", "Caminho original desconhecido.");
        return;
    }

    QString currentTrashPath = m_trashPath + fileName;
    if (QFile::rename(currentTrashPath, originalPath)) {
        QFile::remove(infoFilePath);
        refreshView();
        QMessageBox::information(this, "Restaurado", "Arquivo restaurado com sucesso! ✅");
    } else {
        QMessageBox::warning(this, "Erro", "Não foi possível restaurar.");
    }
}

void FileManager::emptyTrash() {
    if (QMessageBox::question(this, "Esvaziar Lixeira", "Tem certeza?\nTodos os itens serão removidos permanentemente!") != QMessageBox::Yes)
        return;

    int removed = 0;
    QDir trashDir(m_trashPath);
    auto items = trashDir.entryInfoList(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot);
    for (const auto &item : items) {
        bool ok = false;
        if (item.isDir()) {
            QDir dir(item.absoluteFilePath());
            ok = dir.removeRecursively();
        } else {
            QFile f(item.absoluteFilePath());
            ok = f.remove();
        }
        if (ok) {
            QFile::remove(m_trashInfoPath + item.fileName() + ".trashinfo");
            removed++;
        }
    }

    refreshView();
    QMessageBox::information(this, "Concluído", QString("Itens removidos: %1").arg(removed));
}