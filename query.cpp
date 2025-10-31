#include "utils.h"
#include "keyboardinput.h"

QList<Entry> KeyboardInput::entries;

KeyboardInput::KeyboardInput(QObject *parent)
    : QObject{parent}
{
    QStringList paths = {"C:/ProgramData/Microsoft/Windows/Start Menu/Programs", QString::fromStdString((std::ostringstream{} << "C:/Users/" << std::getenv("username") << "/AppData/Roaming/Microsoft/Windows/Start Menu/Programs").str())};
    for (const QString &path : paths) {
        scanDirectories(path);
    }

    this->registerHotkey();
}

void KeyboardInput::scanDirectories(QString path) {
    qInfo() << "Scanning " << path << "\n";
    QDirListing rootDir(path, QStringList{"*.lnk", "*.exe"}, QDirListing::IteratorFlag::Recursive);

    QRegularExpression re("uninstall", QRegularExpression::CaseInsensitiveOption);

    for (auto entry : rootDir) {
        if (!QRegularExpressionMatch{re.match(entry.fileInfo().completeBaseName())}.hasMatch()) {
            QFileInfo file(entry.fileInfo().symLinkTarget());
            QFileSystemModel model;
            model.setRootPath(file.path());
            QPixmap icon = model.fileIcon(model.index(file.filePath())).pixmap(50, 50);
            QStringList aliases;
            QStringList tokens = entry.fileInfo().completeBaseName().split(QRegularExpression("[-/|_]"), Qt::SkipEmptyParts);

            for (const QString &token : tokens) {
                // qInfo() << "tokens: " << tokens;
                QStringList subTokens = token.split(QRegularExpression("\\W+"), Qt::SkipEmptyParts);

                if (subTokens.length() > 1) {
                    QString initials;
                    QString aliasTail;
                    QString aliasHead;
                    for (const QString& subToken : subTokens) {
                        initials.append(subToken[0]);
                        (initials.length() == subTokens.length()) ? aliasTail.append(subToken) : aliasTail.append(subToken[0]);
                        (initials.length() == 1) ? aliasHead.append(subToken) : aliasHead.append(subToken[0]);
                    }
                    aliases.append({initials, aliasTail, aliasHead, file.completeBaseName()});
                    qInfo() << initials << ", " << aliasTail << ", " << aliasHead << ", " << file.completeBaseName() << " => " << entry.fileInfo().completeBaseName();
                }
            }

            entries.append({entry.fileInfo().completeBaseName(), entry.fileInfo().readSymLink(), icon, aliases});

        }
    }
}

void KeyboardInput::search(QString key) {
    QRegularExpression re(key, QRegularExpression::CaseInsensitiveOption);
    QList<matchedEntry> matchedEntries;
    QList<int> scores;
    int threshold = 50;

    if (key != "") {
        // int i = 0;
        for (const auto &entry : std::as_const(KeyboardInput::entries)) {
            // i ++;
            // qInfo() << entry.filename << " => " << entry.aliases << " index: " << i << " => " << entries.length();
            QRegularExpressionMatch match = re.match(entry.filename);
            if (match.hasMatch()) {
                // qInfo() << "hasmatch";
                // double regexScore = (key.length() / entry.filename.length()) * 100;
                double score = rapidfuzz::fuzz::token_sort_ratio(key.toLower().toStdString(), entry.filename.toLower().toStdString());
                // double score = std::max(fuzzScore, regexScore) + regexBoost;

                matchedEntries.append({entry.filename, entry.exec, QString::number(entry.icon.cacheKey()), score});

            } else {
                // qInfo() << "else";
                for (const QString& alias : entry.aliases) {
                    // qInfo() << "else-for";
                    QRegularExpressionMatch aliasMatch = re.match(alias);
                    // double regexScore = (key.length() / entry.filename.length()) * 100;
                    double fuzzScore = rapidfuzz::fuzz::token_sort_ratio(key.toLower().toStdString(), alias.toLower().toStdString());
                    double score = fuzzScore + (fuzzScore / (entry.filename.length() - key.length()));
                    // double fuzzScore = aliasScore;
                    // double regexScore = (key.toLower().length() / alias.toLower().length()) * 100;
                    // double initScore = std::max(fuzzScore, regexScore);
                    // double score = initScore + (initScore / (entry.filename.length() - key.length()));
                    if (aliasMatch.hasMatch()) {
                        matchedEntries.append({entry.filename, entry.exec, QString::number(entry.icon.cacheKey()), score});
                        // scores.append(score);
                        break;
                    }
                    // } else if (score >= threshold) {
                    //     // qInfo() << entry.filename << " | alias -> " << alias;
                    //     matchedEntries.append({entry.filename, entry.exec, QString::number(entry.icon.cacheKey()), score});
                    //     break;
                    // }
                }
            }
            if (entry.filename == std::as_const(KeyboardInput::entries).last().filename && matchedEntries.length() > 0) {
                // qInfo() << "alldone";
                sortEntries(matchedEntries, scores);
            }
        }
    }
}

void KeyboardInput::sortEntries(QList<matchedEntry> matchedEntries, QList<int> scores) {
    qInfo() << "starting sort.";
    QList<matchedEntry> unsorted = matchedEntries;
    QList<matchedEntry> sorted;

    for (int i = 0; i < matchedEntries.length(); i++) {
        int index = Utils::max_element(unsorted);
        sorted.append({unsorted[index]});
        unsorted.remove(index);
    }

    // // qInfo() << "TOP: " << Utils::max_element(matchedEntries)._sortEl << "\n";

    for (auto const &el : sorted) {
        // qInfo() << el._sortEl << " => " << el.filename << "\n";
        emit entryEmitted(el.filename, el.exec, el.icon);
    }

    // for (int i : ranking) {
    //     sorted.append(matchedEntries[i]);
    // }

    // emit entriesEmitted(sorted);
}

void KeyboardInput::execApp(QString path) {
    QDesktopServices::openUrl(QUrl::fromLocalFile(path));
}

void KeyboardInput::registerHotkey() {
    if (RegisterHotKey(NULL, 1, MOD_ALT | MOD_NOREPEAT, VK_SPACE)) {
        qInfo() << "Hotkey ALT+SPACE registered." << "\n";
    }
}


void KeyboardInput::watchKeyboard(QString key) {
    qInfo() << "Key pressed: " << key << "\n";
    search(key);
}



