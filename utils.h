#ifndef UTILS_H
#define UTILS_H

#include <QList>
#include <QDebug>

class Utils
{
public:
    Utils() {};
    template <typename T>
    static int max_element(const QList<T> &list, int begin = 0) {
        int maxIndex = 0;
        if (list.length() > 1) {
            for (int i = (begin + 1); i < list.length(); i++) {
                if (list[maxIndex]._sortEl < list[i]._sortEl) {
                    maxIndex = i;
                }
            }
        } else {
            return 0;
        }

        return maxIndex;
    }
};

#endif // UTILS_H
