#include "explanation.h"
#include <QJsonValue>

Explanation::Explanation(QObject *parent)
    : QObject{parent}
{}

Explanation::Explanation(const QJsonArray& json, QObject *parent)
    : QObject{parent}
{
    for (const QJsonValue& val : json) {
        textStrings.append(val.toString());
    }
}

QString Explanation::getText(int index) const
{
    return textStrings[index];
}

int Explanation::getCount() const
{
    return textStrings.count();
}