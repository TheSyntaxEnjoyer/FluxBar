#ifndef ICONS_H
#define ICONS_H

#include <QQuickImageProvider>

class Icons : public QQuickImageProvider
{
public:
    Icons();
    QPixmap requestPixmap(const QString &id, QSize *size, const QSize &requestedSize) override;
};

#endif // ICONS_H
