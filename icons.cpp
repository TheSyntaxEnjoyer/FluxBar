#include "icons.h"
#include "keyboardinput.h"
#include "utils.h"

Icons::Icons()
    : QQuickImageProvider(QQuickImageProvider::Pixmap)
{}

QPixmap Icons::requestPixmap(const QString &id, QSize *size, const QSize &requestedSize)
{
    int width = 50;
    int height = 50;

    if (size)
        *size = QSize(width, height);

    // QPixmap *pixmap;
    QList<Entry> entries = KeyboardInput::entries;

    for (auto entry : entries) {
        if (id == QString::number(entry.icon.cacheKey())) {
            return entry.icon;
        }
    }
}
