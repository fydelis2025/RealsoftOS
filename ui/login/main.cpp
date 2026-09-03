#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QGraphicsDropShadowEffect>
#include <QGraphicsBlurEffect>
#include <QPixmap>
#include <QPainter>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>
#include <QGraphicsOpacityEffect>
#include <QTimer>
#include <QComboBox>
#include <QDebug>
#include <QFileInfo>
#include <QDir>
#include <QProcess>
#include <QKeyEvent>
#include <QSettings>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QMenu>
#include <QDateTime>
#include <QFileDialog>

// ============================================================
// PAM — Usa o nome do serviço definido no CMake
// ============================================================
#include <security/pam_appl.h>
#include <security/pam_misc.h>
#include <cstdlib>
#include <cstring>
#include <string>

// ============================================================
// Cabeçalhos do Projeto
// ============================================================
#include "desktop/desktop.h"
#include "core/configmanager.h"
#include "ui/controlpanel.h"

// ============================================================
// Estrutura PAM
// ============================================================
struct PamData {
    std::string username;
    std::string password;
};

int pam_conversation_func(int num_msg, const struct pam_message **msg,
                         struct pam_response **resp, void *appdata_ptr) {
    auto* data = static_cast<PamData*>(appdata_ptr);
    struct pam_response* responses = (struct pam_response*)malloc(num_msg * sizeof(struct pam_response));
    if (!responses) return PAM_BUF_ERR;
    for (int i = 0; i < num_msg; ++i) {
        responses[i].resp_retcode = 0;
        responses[i].resp = nullptr;
        switch (msg[i]->msg_style) {
            case PAM_PROMPT_ECHO_OFF:
                responses[i].resp = strdup(data->password.c_str());
                break;
            case PAM_PROMPT_ECHO_ON:
                responses[i].resp = strdup(data->username.c_str());
                break;
            default:
                break;
        }
    }
    *resp = responses;
    return PAM_SUCCESS;
}

bool authenticateUser(const std::string& username, const std::string& password) {
    pam_handle_t* pamh = nullptr;
    PamData data{username, password};
    struct pam_conv conv = { &pam_conversation_func, &data };

    // ✅ Usa nome do serviço definido no CMake (realsoft-login)
    const char* service = "realsoft-login";
#ifdef PAM_SERVICE_NAME
    service = PAM_SERVICE_NAME;
#endif

    int retval = pam_start(service, username.c_str(), &conv, &pamh);
    if (retval == PAM_SUCCESS) retval = pam_authenticate(pamh, 0);
    if (retval == PAM_SUCCESS) retval = pam_acct_mgmt(pamh, 0);
    bool success = (retval == PAM_SUCCESS);
    pam_end(pamh, retval);
    return success;
}

// ============================================================
// CLASSE: LoginBackground (fundo com wallpaper + blur)
// ============================================================
class LoginBackground : public QWidget {
    Q_OBJECT
public:
    LoginBackground(QWidget *parent = nullptr) : QWidget(parent) {
        setStyleSheet("background-color: #0a0e1a;");
        loadWallpaper();
    }

    void loadWallpaper(const QString &customPath = QString()) {
        QString path = customPath.isEmpty()
            ? ConfigManager::instance()->getLoginBackground()
            : customPath;

        // ✅ Se não existir, usa caminho padrão dos wallpapers (definido no CMake)
        if (path.isEmpty() || !QFileInfo::exists(path)) {
#ifdef WALLPAPERS_PATH
            QString defaultWp = QString(WALLPAPERS_PATH) + "default.png";
            if (QFileInfo::exists(defaultWp)) {
                path = defaultWp;
            }
#endif
        }

        if (QFileInfo::exists(path)) {
            m_wallpaper = QPixmap(path);
            if (ConfigManager::instance()->getLoginBlurEnabled()) {
                applyBlur();
            }
        } else {
            m_wallpaper = QPixmap();
        }
        update();
    }

    void setBlurEnabled(bool enabled) {
        if (enabled && !m_wallpaper.isNull()) {
            applyBlur();
        } else {
            m_blurredWallpaper = QPixmap();
        }
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::SmoothPixmapTransform);

        if (!m_blurredWallpaper.isNull()) {
            painter.drawPixmap(rect(), m_blurredWallpaper,
                               m_blurredWallpaper.rect());
        } else if (!m_wallpaper.isNull()) {
            painter.drawPixmap(rect(), m_wallpaper.scaled(
                size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
        } else {
            QLinearGradient grad(0, 0, 0, height());
            grad.setColorAt(0.0, QColor("#0a0e1a"));
            grad.setColorAt(0.5, QColor("#0f1325"));
            grad.setColorAt(1.0, QColor("#0a0e1a"));
            painter.fillRect(rect(), grad);
        }
        painter.fillRect(rect(), QColor(0, 0, 0, 60));
    }

private:
    QPixmap m_wallpaper;
    QPixmap m_blurredWallpaper;

    void applyBlur() {
        int radius = ConfigManager::instance()->getLoginBlurRadius();
        if (radius <= 0) {
            m_blurredWallpaper = m_wallpaper;
            return;
        }
        QGraphicsBlurEffect *blur = new QGraphicsBlurEffect();
        blur->setBlurRadius(radius);
        QPixmap scaled = m_wallpaper.scaled(size() * 0.25,
                            Qt::KeepAspectRatioByExpanding,
                            Qt::SmoothTransformation);
        QGraphicsScene scene;
        QGraphicsPixmapItem item(scaled);
        item.setGraphicsEffect(blur);
        scene.addItem(&item);
        m_blurredWallpaper = QPixmap(scaled.size());
        m_blurredWallpaper.fill(Qt::transparent);
        QPainter p(&m_blurredWallpaper);
        scene.render(&p);
        p.end();
        m_blurredWallpaper = m_blurredWallpaper.scaled(
            size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    }
};

// ============================================================
// CLASSE: LoginWindow
// ============================================================
class LoginWindow : public QWidget {
    Q_OBJECT
public:
    LoginWindow(QWidget *parent = nullptr) : QWidget(parent) {
        setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
        showFullScreen();

        QVBoxLayout *mainLayout = new QVBoxLayout(this);
        mainLayout->setContentsMargins(0, 0, 0, 0);

        m_background = new LoginBackground(this);
        QVBoxLayout *bgLayout = new QVBoxLayout(m_background);
        bgLayout->setAlignment(Qt::AlignCenter);

        // Painel Superior
        QHBoxLayout *topBar = new QHBoxLayout();
        topBar->setContentsMargins(20, 10, 20, 0);

        QPushButton *wallpaperBtn = new QPushButton("🌄", m_background);
        wallpaperBtn->setToolTip("Alterar papel de parede da tela de login");
        wallpaperBtn->setFixedSize(40, 40);
        wallpaperBtn->setStyleSheet(
            "QPushButton { background: rgba(255,255,255,20); border: 1px solid rgba(255,255,255,30); "
            "border-radius: 20px; font-size: 18px; color: white; }"
            "QPushButton:hover { background: rgba(138,43,226,80); border: 1px solid #8a2be2; }"
        );
        connect(wallpaperBtn, &QPushButton::clicked, this, &LoginWindow::selectWallpaper);

        QPushButton *settingsBtn = new QPushButton("⚙", m_background);
        settingsBtn->setToolTip("Configurações do sistema");
        settingsBtn->setFixedSize(40, 40);
        settingsBtn->setStyleSheet(wallpaperBtn->styleSheet());
        connect(settingsBtn, &QPushButton::clicked, this, [this]() {
            ControlPanelWindow *panel = new ControlPanelWindow();
            panel->show();
        });

        topBar->addWidget(wallpaperBtn);
        topBar->addWidget(settingsBtn);
        topBar->addStretch();

        QLabel *loginClock = new QLabel(m_background);
        loginClock->setStyleSheet("color: rgba(255,255,255,180); font-size: 14px; background: transparent; border: none;");
        QTimer *clockTimer = new QTimer(this);
        connect(clockTimer, &QTimer::timeout, [loginClock]() {
            loginClock->setText(QDateTime::currentDateTime().toString("HH:mm  •  dddd, dd/MM/yyyy"));
        });
        clockTimer->start(1000);
        loginClock->setText(QDateTime::currentDateTime().toString("HH:mm  •  dddd, dd/MM/yyyy"));
        topBar->addWidget(loginClock);

        bgLayout->addLayout(topBar);
        bgLayout->addStretch();

        // ========== CARD DE LOGIN ==========
        QWidget *card = new QWidget(m_background);
        card->setFixedSize(420, 460);
        card->setAttribute(Qt::WA_StyledBackground, true);
        card->setAutoFillBackground(true);

        QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
        shadow->setBlurRadius(60);
        shadow->setOffset(0, 10);
        shadow->setColor(QColor(0, 0, 0, 180));
        card->setGraphicsEffect(shadow);

        int opacity = ConfigManager::instance()->getLoginCardOpacity();
        card->setStyleSheet(QString(
            "background-color: rgba(13, 17, 23, %1);"
            "border: 1px solid rgba(138, 43, 226, 80);"
            "border-radius: 16px;"
        ).arg(opacity));

        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(40, 35, 40, 35);
        cardLayout->setSpacing(18);

        bool showLogo = ConfigManager::instance()->getLoginShowLogo();
        if (showLogo) {
            QLabel *iconLogo = new QLabel("◈", card);
            iconLogo->setStyleSheet("font-size: 42px; color: #8a2be2; border: none; background: transparent;");
            iconLogo->setAlignment(Qt::AlignCenter);
            cardLayout->addWidget(iconLogo);
        }

        QLabel *titleLabel = new QLabel(ConfigManager::instance()->getLoginLogoText(), card);
        titleLabel->setStyleSheet("font-size: 28px; font-weight: bold; color: #58a6ff; border: none; background: transparent;");
        titleLabel->setAlignment(Qt::AlignCenter);

        QLabel *subtitleLabel = new QLabel(ConfigManager::instance()->getLoginSubtitle(), card);
        subtitleLabel->setStyleSheet("font-size: 13px; color: rgba(255,255,255,120); border: none; background: transparent;");
        subtitleLabel->setAlignment(Qt::AlignCenter);

        cardLayout->addWidget(titleLabel);
        cardLayout->addWidget(subtitleLabel);
        cardLayout->addSpacing(5);

        m_userLineEdit = new QLineEdit(card);
        m_userLineEdit->setPlaceholderText("Usuário do Sistema");
        m_userLineEdit->setStyleSheet(
            "QLineEdit {"
            "  background-color: rgba(0,0,0,60);"
            "  border: 1px solid rgba(255,255,255,15);"
            "  border-radius: 8px;"
            "  padding: 12px 14px;"
            "  font-size: 14px;"
            "  color: #f0f0ff;"
            "}"
            "QLineEdit:focus {"
            "  border: 1px solid #8a2be2;"
            "  background-color: rgba(0,0,0,80);"
            "}"
            "QLineEdit::placeholder { color: rgba(255,255,255,60); }"
        );

        m_passwordLineEdit = new QLineEdit(card);
        m_passwordLineEdit->setPlaceholderText("Senha");
        m_passwordLineEdit->setEchoMode(QLineEdit::Password);
        m_passwordLineEdit->setStyleSheet(m_userLineEdit->styleSheet());

        cardLayout->addWidget(m_userLineEdit);
        cardLayout->addWidget(m_passwordLineEdit);

        m_errorLabel = new QLabel("", card);
        m_errorLabel->setStyleSheet("color: #ff1744; font-size: 12px; border: none; background: transparent;");
        m_errorLabel->setAlignment(Qt::AlignCenter);
        cardLayout->addWidget(m_errorLabel);

        QPushButton *loginBtn = new QPushButton("Entrar no Sistema", card);
        loginBtn->setCursor(Qt::PointingHandCursor);
        loginBtn->setStyleSheet(
            "QPushButton {"
            "  background-color: #8a2be2;"
            "  color: white;"
            "  border: none;"
            "  border-radius: 8px;"
            "  padding: 13px;"
            "  font-size: 14px;"
            "  font-weight: bold;"
            "}"
            "QPushButton:hover {"
            "  background-color: #9d4edd;"
            "}"
            "QPushButton:pressed {"
            "  background-color: #7b2cbf;"
            "}"
        );
        cardLayout->addWidget(loginBtn);

        QHBoxLayout *actionBar = new QHBoxLayout();
        actionBar->setSpacing(8);

        QPushButton *suspendBtn = new QPushButton("⏾ Suspender", card);
        suspendBtn->setStyleSheet(
            "QPushButton { background: transparent; color: rgba(255,255,255,100); border: 1px solid rgba(255,255,255,15); "
            "border-radius: 6px; padding: 6px 12px; font-size: 11px; }"
            "QPushButton:hover { background: rgba(255,255,255,10); color: white; }"
        );
        connect(suspendBtn, &QPushButton::clicked, []() {
            QProcess::startDetached("systemctl", QStringList() << "suspend");
        });

        QPushButton *restartBtn = new QPushButton("↻ Reiniciar", card);
        restartBtn->setStyleSheet(suspendBtn->styleSheet());
        connect(restartBtn, &QPushButton::clicked, []() {
            QProcess::startDetached("systemctl", QStringList() << "reboot");
        });

        QPushButton *shutdownBtn = new QPushButton("⏻ Desligar", card);
        shutdownBtn->setStyleSheet(
            "QPushButton { background: transparent; color: rgba(255,23,68,150); border: 1px solid rgba(255,23,68,40); "
            "border-radius: 6px; padding: 6px 12px; font-size: 11px; }"
            "QPushButton:hover { background: rgba(255,23,68,60); color: #ff1744; }"
        );
        connect(shutdownBtn, &QPushButton::clicked, []() {
            QProcess::startDetached("systemctl", QStringList() << "poweroff");
        });

        actionBar->addWidget(suspendBtn);
        actionBar->addWidget(restartBtn);
        actionBar->addWidget(shutdownBtn);
        cardLayout->addLayout(actionBar);

        bgLayout->addWidget(card);
        bgLayout->addStretch();

        QLabel *bottomText = new QLabel("RealSoft OS  •  FydelisTech", m_background);
        bottomText->setStyleSheet("color: rgba(255,255,255,60); font-size: 11px; border: none; background: transparent;");
        bottomText->setAlignment(Qt::AlignCenter);

        QHBoxLayout *bottomLayout = new QHBoxLayout();
        bottomLayout->setContentsMargins(20, 0, 20, 15);
        bottomLayout->addStretch();
        bottomLayout->addWidget(bottomText);
        bgLayout->addLayout(bottomLayout);

        mainLayout->addWidget(m_background);

        connect(loginBtn, &QPushButton::clicked, this, &LoginWindow::handleLogin);
        connect(m_passwordLineEdit, &QLineEdit::returnPressed, this, &LoginWindow::handleLogin);
        connect(m_userLineEdit, &QLineEdit::returnPressed, this, [this]() {
            m_passwordLineEdit->setFocus();
        });

        m_userLineEdit->setFocus();
    }

private slots:
    void handleLogin() {
        QString user = m_userLineEdit->text().trimmed();
        QString pass = m_passwordLineEdit->text();

        if (user.isEmpty() || pass.isEmpty()) {
            m_errorLabel->setText("Preencha todos os campos.");
            return;
        }
        m_errorLabel->setText("");

        if (authenticateUser(user.toStdString(), pass.toStdString())) {
            qDebug() << "✅ Autenticação bem-sucedida:" << user;
            QGraphicsOpacityEffect *fadeEffect = new QGraphicsOpacityEffect(this);
            setGraphicsEffect(fadeEffect);
            QPropertyAnimation *anim = new QPropertyAnimation(fadeEffect, "opacity");
            anim->setDuration(300);
            anim->setStartValue(1.0);
            anim->setEndValue(0.0);
            connect(anim, &QPropertyAnimation::finished, this, [this, user]() {
                DesktopWindow *desktop = new DesktopWindow();
                desktop->show();
                this->close();
            });
            anim->start(QAbstractAnimation::DeleteWhenStopped);
        } else {
            m_errorLabel->setText("❌ Usuário ou senha incorretos.");
            m_passwordLineEdit->clear();
            m_passwordLineEdit->setFocus();
        }
    }

    void selectWallpaper() {
        QStringList wallpapers = ConfigManager::instance()->getAvailableWallpapers();
        QStringList valid;
        for (const auto &wp : wallpapers) {
            if (QFileInfo::exists(wp))
                valid.append(wp);
        }

        if (valid.isEmpty()) {
            QString defaultPath = "/usr/share/realsoft/wallpapers/";
#ifdef WALLPAPERS_PATH
            defaultPath = WALLPAPERS_PATH;
#endif
            QString file = QFileDialog::getOpenFileName(this,
                "Selecionar papel de parede para login",
                defaultPath,
                "Imagens (*.png *.jpg *.jpeg *.bmp *.svg)");
            if (!file.isEmpty()) {
                ConfigManager::instance()->addWallpaper(file);
                ConfigManager::instance()->setCurrentWallpaper(file);
                m_background->loadWallpaper(file);
            }
            return;
        }

        QMenu menu;
        for (const auto &wp : valid) {
            QFileInfo fi(wp);
            QAction *action = menu.addAction(fi.fileName());
            action->setData(wp);
        }
        menu.addSeparator();
        QAction *browseAction = menu.addAction("Procurar...");
        QAction *chosen = menu.exec(QCursor::pos());

        if (chosen) {
            if (chosen == browseAction) {
                QString defaultPath = "/usr/share/realsoft/wallpapers/";
#ifdef WALLPAPERS_PATH
                defaultPath = WALLPAPERS_PATH;
#endif
                QString file = QFileDialog::getOpenFileName(this,
                    "Selecionar papel de parede",
                    defaultPath,
                    "Imagens (*.png *.jpg *.jpeg *.bmp *.svg)");
                if (!file.isEmpty()) {
                    ConfigManager::instance()->addWallpaper(file);
                    m_background->loadWallpaper(file);
                }
            } else {
                QString path = chosen->data().toString();
                m_background->loadWallpaper(path);
            }
        }
    }

private:
    LoginBackground *m_background;
    QLineEdit *m_userLineEdit;
    QLineEdit *m_passwordLineEdit;
    QLabel *m_errorLabel;
};

#include "main.moc"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("RealSoft Login");
    app.setOrganizationName("RealSoft");

    // ✅ Inicializa configuração
    ConfigManager::instance()->load();

    // ✅ Abre Tela de Login → Desktop após autenticação
    LoginWindow window;
    window.show();

    return app.exec();
}