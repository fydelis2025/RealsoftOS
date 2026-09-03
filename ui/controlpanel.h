#ifndef CONTROLPANEL_H
#define CONTROLPANEL_H

#include <QDialog>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSlider>
#include <QPushButton>
#include <QCheckBox>
#include <QComboBox>
#include <QGroupBox>
#include <QProcess>
#include <QFile>
#include <QDebug>
#include <QMessageBox>
#include <QGraphicsDropShadowEffect>
#include <QSpacerItem>
#include <QIcon>

#include "core/configmanager.h"
#include "wallpaperselector.h"

class SoundPanel : public QWidget {
    Q_OBJECT
public:
    explicit SoundPanel(QWidget *parent = nullptr);
};

class DisplayPanel : public QWidget {
    Q_OBJECT
public:
    explicit DisplayPanel(QWidget *parent = nullptr);
};

class PowerPanel : public QWidget {
    Q_OBJECT
public:
    explicit PowerPanel(QWidget *parent = nullptr);
};

class AppearancePanel : public QWidget {
    Q_OBJECT
public:
    explicit AppearancePanel(QWidget *parent = nullptr);
};

class ControlPanelWindow : public QDialog {
    Q_OBJECT
public:
    explicit ControlPanelWindow(QWidget *parent = nullptr);
};

#endif // CONTROLPANEL_H