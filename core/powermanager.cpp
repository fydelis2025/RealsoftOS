#include "powermanager.h"
#include <QFile>
#include <QProcess>
#include <QDebug>

PowerManager* PowerManager::m_inst = nullptr;

PowerManager* PowerManager::instance() {
    if (!m_inst) m_inst = new PowerManager();
    return m_inst;
}

PowerManager::PowerManager() {
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &PowerManager::refresh);
    m_timer->start(10000);
    refresh();
}

void PowerManager::refresh() {
    QFile file("/sys/class/power_supply/BAT0/capacity");
    if (!file.open(QIODevice::ReadOnly)) {
        m_hasBattery = false;
        emit powerDataChanged();
        return;
    }
    m_hasBattery = true;
    m_percent = file.readAll().trimmed().toInt();
    file.close();

    QFile status("/sys/class/power_supply/BAT0/status");
    if (status.open(QIODevice::ReadOnly)) {
        m_charging = status.readAll().trimmed() == "Charging";
        status.close();
    }
    emit powerDataChanged();
}

bool PowerManager::batteryPresent() const { return m_hasBattery; }
int PowerManager::batteryPercent() const { return m_percent; }
bool PowerManager::isCharging() const { return m_charging; }
QString PowerManager::batteryStatusText() const {
    if (!m_hasBattery) return "🔌 Sem bateria";
    return QString("%1% %2").arg(m_percent).arg(m_charging ? "⚡ Carregando" : "");
}

void PowerManager::suspend()     { QProcess::startDetached("systemctl", {"suspend"}); }
void PowerManager::reboot()      { QProcess::startDetached("systemctl", {"reboot"}); }
void PowerManager::powerOff()    { QProcess::startDetached("systemctl", {"poweroff"}); }
void PowerManager::hibernate()   { QProcess::startDetached("systemctl", {"hibernate"}); }