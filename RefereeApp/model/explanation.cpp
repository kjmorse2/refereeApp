#include "explanation.h"
#include <QJsonObject>
#include <QJsonValue>

Explanation::Explanation(QObject *parent)
    : QObject{parent}
{}

Explanation::Explanation(const QJsonArray& json, QObject *parent)
    : QObject{parent}
{
    for (const QJsonValue& val : json) {
        if (val.isObject()) {
            const QJsonObject object = val.toObject();
            const QString text = object["text"].toString();
            if (!text.isEmpty()) {
                m_items.append({text, object["visualPath"].toString()});
            }
            continue;
        }

        const QString text = val.toString();
        if (!text.isEmpty()) {
            m_items.append({text, ""});
        }
    }
}

QString Explanation::getText(int index) const
{
    if (index < 0 || index >= m_items.size()) {
        return "";
    }

    return m_items[index].text;
}

QString Explanation::getVisualPath(int index) const
{
    if (index < 0 || index >= m_items.size()) {
        return "";
    }

    return m_items[index].visualPath;
}

int Explanation::getCount() const
{
    return m_items.count();
}