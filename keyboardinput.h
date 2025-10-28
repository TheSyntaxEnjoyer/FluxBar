#ifndef KEYBOARDINPUT_H
#define KEYBOARDINPUT_H

#include <QObject>
#include <QtQML>
#include <QString>
#include <QDebug>
#include <QRegularExpression>
#include <QStringList>
#include <QList>
#include <QWindow>
#include <cstdlib>
#include <QDirListing>
#include <QFileInfo>
#include <QFileSystemModel>
#include <QIcon>
#include <QUrl>
#include <QDesktopServices>
#include <windows.h>
#include <winuser.h>
#include <rapidfuzz/fuzz.hpp>

struct Entry {
    QString filename;
    QString exec;
    QPixmap icon;
    QStringList aliases;
};

struct matchedEntry {
    QString filename;
    QString exec;
    QString icon;
    double _sortEl;
};

class KeyboardInput : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    static QList<Entry> entries;

    explicit KeyboardInput(QObject *parent = nullptr);
    Q_INVOKABLE void watchKeyboard(QString key);
    Q_INVOKABLE void execApp(QString path);
    void scanDirectories(QString paths);
    void search(QString key);
    void registerHotkey();
    void sortEntries(QList<matchedEntry> matchedEntries, QList<int> scores);

    static void hotkeyActive();

signals:
    void entryEmitted(QString filename, QString exec, QString iconIndex);
};



#endif // KEYBOARDINPUT_H
