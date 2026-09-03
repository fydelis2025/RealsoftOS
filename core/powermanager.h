#ifndef POWERMANAGER_H
#define POWERMANAGER_H
#include <QObject>
#include <QTimer>

class PowerManager : public QObject {
    Q_OBJECT
public:
    static PowerManager* instance();

    bool batteryPresent() const;
    int batteryPercent() const;
    bool isCharging() const;
    QString batteryStatusText() const;

public slots:
    void refresh();
    void suspend();
    void reboot();
    void powerOff();
    void hibernate();

signals:
    void powerDataChanged();

private:
    PowerManager();
    static PowerManager *m_inst;
    bool m_hasBattery = false;
    int m_percent = 100;
    bool m_charging = false;
    QTimer *m_timer;
};
#endif