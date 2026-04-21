#include "explanation.h"
#include <QJsonObject>
#include <QJsonValue>

Explanation::Explanation(QObject *parent)
    : QObject{parent}
{}

Explanation::Explanation(const QJsonArray& json, QObject *parent)
    : QObject{parent}
{
    for (const QJsonValue& val : json)
    {
        // Preferred schema: { "text": "...", "visualPath": ":/..." }
        if (val.isObject())
        {
            const QJsonObject object = val.toObject();
            const QString text = object["text"].toString();
            if (!text.isEmpty())
            {
                items.append({text, object["visualPath"].toString()});
            }
            continue;
        }
    }
}

QString Explanation::getText(int index) const
{
    if (index < 0 || index >= items.size())
    {
        return "";
    }

    return items[index].text;
}

QString Explanation::getVisualPath(int index) const
{
    if (index < 0 || index >= items.size())
    {
        return "";
    }

    return items[index].visualPath;
}

int Explanation::getCount() const
{
    return items.count();
}
