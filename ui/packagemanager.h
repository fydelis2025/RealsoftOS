#ifndef PACKAGEMANAGER_H
#define PACKAGEMANAGER_H

#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QProcess>
#include <QTextEdit>
#include <QProgressBar>
#include <QGroupBox>

class PackageManagerDialog : public QDialog {
    Q_OBJECT
public:
    explicit PackageManagerDialog(QWidget *parent = nullptr);

private slots:
    void searchPackages();
    void installPackage();
    void removePackage();
    void updateSystem();
    void onProcessOutput();
    void onProcessFinished(int exitCode);

private:
    QLineEdit *m_searchEdit;
    QListWidget *m_packageList;
    QTextEdit *m_outputText;
    QPushButton *m_installBtn;
    QPushButton *m_removeBtn;
    QPushButton *m_updateBtn;
    QProcess *m_activeProcess;
};

#endif // PACKAGEMANAGER_H