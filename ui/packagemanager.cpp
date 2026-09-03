#include "packagemanager.h"
#include "core/appdatabase.h"

PackageManagerDialog::PackageManagerDialog(QWidget *parent) : QDialog(parent), m_activeProcess(nullptr) {
    setWindowTitle("📦 Gerenciador de Pacotes — RealSoft");
    setFixedSize(750, 550);
    setStyleSheet(
        "QDialog { background-color: #0a0e1a; color: #c9d1d9; }"
        "QGroupBox { font-weight: bold; color: #58a6ff; border: 1px solid rgba(138,43,226,50); border-radius: 8px; margin-top: 10px; padding: 10px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; }"
    );

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setSpacing(12);
    layout->setContentsMargins(16, 16, 16, 16);

    // ├── Área de Busca
    QGroupBox *searchGroup = new QGroupBox("Buscar Pacotes", this);
    QHBoxLayout *searchLayout = new QHBoxLayout(searchGroup);
    searchLayout->setContentsMargins(10, 10, 10, 10);
    searchLayout->setSpacing(10);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("🔍 Digite o nome do pacote...");
    m_searchEdit->setStyleSheet(
        "QLineEdit { background: rgba(0,0,0,40); border: 1px solid rgba(255,255,255,15); border-radius: 8px; "
        "padding: 10px 12px; font-size: 14px; color: #c9d1d9; }"
        "QLineEdit:focus { border: 1px solid #8a2be2; background: rgba(0,0,0,60); }"
    );

    QPushButton *searchBtn = new QPushButton("Buscar", this);
    searchBtn->setStyleSheet(
        "QPushButton { background: #8a2be2; color: white; border: none; border-radius: 8px; padding: 10px 20px; font-weight: bold; }"
        "QPushButton:hover { background: #9d4edd; }"
    );

    searchLayout->addWidget(m_searchEdit);
    searchLayout->addWidget(searchBtn);
    layout->addWidget(searchGroup);

    // ├── Lista de Pacotes
    m_packageList = new QListWidget(this);
    m_packageList->setStyleSheet(
        "QListWidget { background: rgba(15,19,37,80); border: 1px solid rgba(138,43,226,30); border-radius: 8px; padding: 6px; }"
        "QListWidget::item { padding: 6px; border-radius: 4px; }"
        "QListWidget::item:selected { background: rgba(138,43,226,40); color: white; }"
        "QListWidget::item:hover { background: rgba(138,43,226,15); }"
    );
    layout->addWidget(m_packageList, 1);

    // ├── Botões de Ação
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(10);

    m_installBtn = new QPushButton("⬇ Instalar", this);
    m_installBtn->setStyleSheet(
        "QPushButton { background: #238636; color: white; border: none; border-radius: 8px; padding: 10px 20px; font-weight: bold; }"
        "QPushButton:hover { background: #2ea043; }"
    );

    m_removeBtn = new QPushButton("🗑 Remover", this);
    m_removeBtn->setStyleSheet(
        "QPushButton { background: #da3633; color: white; border: none; border-radius: 8px; padding: 10px 20px; font-weight: bold; }"
        "QPushButton:hover { background: #f85149; }"
    );

    m_updateBtn = new QPushButton("🔄 Atualizar Lista", this);
    m_updateBtn->setStyleSheet(
        "QPushButton { background: #f0883e; color: white; border: none; border-radius: 8px; padding: 10px 20px; font-weight: bold; }"
        "QPushButton:hover { background: #ff9b4d; }"
    );

    btnLayout->addWidget(m_installBtn);
    btnLayout->addWidget(m_removeBtn);
    btnLayout->addWidget(m_updateBtn);
    layout->addLayout(btnLayout);

    // ├── Saída de Texto
    QLabel *outputLabel = new QLabel("📋 Saída:", this);
    outputLabel->setStyleSheet("color: #8b949e; font-size: 12px; margin-top: 6px;");
    layout->addWidget(outputLabel);

    m_outputText = new QTextEdit(this);
    m_outputText->setReadOnly(true);
    m_outputText->setMaximumHeight(120);
    m_outputText->setStyleSheet(
        "QTextEdit { background: rgba(0,0,0,50); border: 1px solid rgba(255,255,255,10); border-radius: 6px; "
        "padding: 8px; font-family: monospace; font-size: 12px; color: #94f9d5; }"
    );
    layout->addWidget(m_outputText);

    // ├── Conexões
    connect(searchBtn, &QPushButton::clicked, this, &PackageManagerDialog::searchPackages);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &PackageManagerDialog::searchPackages);
    connect(m_installBtn, &QPushButton::clicked, this, &PackageManagerDialog::installPackage);
    connect(m_removeBtn, &QPushButton::clicked, this, &PackageManagerDialog::removePackage);
    connect(m_updateBtn, &QPushButton::clicked, this, &PackageManagerDialog::updateSystem);

    m_outputText->append("✅ Pronto para buscar e gerenciar pacotes.");
}

void PackageManagerDialog::searchPackages() {
    QString query = m_searchEdit->text().trimmed();
    if (query.isEmpty()) {
        m_outputText->append("⚠ Digite um termo para buscar.");
        return;
    }

    m_packageList->clear();
    m_outputText->append(QString("\n🔍 Buscando por: \"%1\"...").arg(query));

    if (m_activeProcess) delete m_activeProcess;
    m_activeProcess = new QProcess(this);

    connect(m_activeProcess, &QProcess::readyReadStandardOutput, this, [this]() {
        QString out = QString::fromUtf8(m_activeProcess->readAllStandardOutput());
        QStringList lines = out.split('\n', Qt::SkipEmptyParts);
        for (const QString &line : lines) {
            m_packageList->addItem(line.trimmed());
        }
    });

    connect(m_activeProcess, &QProcess::readyReadStandardError, this, [this]() {
        QString err = QString::fromUtf8(m_activeProcess->readAllStandardError()).trimmed();
        if (!err.isEmpty()) m_outputText->append("⚠ " + err);
    });

    connect(m_activeProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [this](int code, QProcess::ExitStatus) {
        if (code == 0) {
            m_outputText->append(QString("✅ Concluído — %1 pacote(s) encontrado(s).").arg(m_packageList->count()));
        } else {
            m_outputText->append(QString("❌ Código de saída: %1").arg(code));
        }
    });

    m_activeProcess->start("apt-cache", QStringList() << "search" << query);
}

void PackageManagerDialog::installPackage() {
    auto items = m_packageList->selectedItems();
    if (items.isEmpty()) {
        m_outputText->append("⚠ Selecione um pacote na lista.");
        return;
    }

    QString pkg = items.first()->text().split(" - ").first().trimmed();
    m_outputText->append(QString("\n⬇ Instalando: %1...").arg(pkg));

    QProcess::startDetached("pkexec", QStringList() << "apt" << "install" << "-y" << pkg);
    m_outputText->append("⏳ Aguardando conclusão...");
}

void PackageManagerDialog::removePackage() {
    auto items = m_packageList->selectedItems();
    if (items.isEmpty()) {
        m_outputText->append("⚠ Selecione um pacote na lista.");
        return;
    }

    QString pkg = items.first()->text().split(" - ").first().trimmed();
    m_outputText->append(QString("\n🗑 Removendo: %1...").arg(pkg));

    QProcess::startDetached("pkexec", QStringList() << "apt" << "remove" << "-y" << "--autoremove" << pkg);
    m_outputText->append("⏳ Aguardando conclusão...");
}

void PackageManagerDialog::updateSystem() {
    m_outputText->append("\n🔄 Atualizando lista de pacotes...");
    QProcess::startDetached("pkexec", QStringList() << "apt" << "update");
    m_outputText->append("✅ Executado! Use a busca para ver os pacotes atualizados.");
}