#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <qqmlcontext.h>
#include "icons.h"
#include "hotkey.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.addImageProvider("icons", new Icons);

    Hotkey filter;
    app.installNativeEventFilter(&filter);
    engine.rootContext()->setContextProperty("hotkey", &filter);

    engine.loadFromModule("FluxBar", "Main");

    return app.exec();
}
