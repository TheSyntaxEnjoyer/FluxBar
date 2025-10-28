#include "hotkey.h"

Hotkey::Hotkey(QObject* parent) : QObject{parent} {}

bool Hotkey::nativeEventFilter(const QByteArray &eventType, void *message, qintptr *result)  {
    if (eventType == "windows_generic_MSG" || eventType == "windows_dispatcher_MSG") {
        MSG *msg = static_cast<MSG*>(message);
        if (msg->message == WM_HOTKEY) {
            emit hotkeyReceived();
            return true;
        }
    }
    return false;
}
