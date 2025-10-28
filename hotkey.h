#ifndef HOTKEY_H
#define HOTKEY_H

#include <QAbstractNativeEventFilter>
#include <QObject>
#include <QString>
#include <windows.h>
#include <winuser.h>

class Hotkey : public QObject, public QAbstractNativeEventFilter
{
    Q_OBJECT

public:
    explicit Hotkey(QObject* parent = nullptr);
    bool nativeEventFilter(const QByteArray &eventType,
                           void *message,
                           qintptr *result) override;

signals:
    void hotkeyReceived();
};

#endif // HOTKEY_H
