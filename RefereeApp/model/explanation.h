#ifndef EXPLANATION_H
#define EXPLANATION_H

#include <QObject>
#include <QVector>
#include <QJsonArray>

class Explanation : public QObject
{
    Q_OBJECT
private:
    struct ExplanationItem {
        QString text;
        QString visualPath;
    };

    QVector<ExplanationItem> m_items;
public:
    explicit Explanation(QObject *parent = nullptr);

    /// \brief Constructs a new Explanation from a JSON array.
    /// \param json - the JSON array containing the text of the explanation
    Explanation(const QJsonArray& json, QObject *parent = nullptr);

    QString getText(int index) const;

    QString getVisualPath(int index) const;

    int getCount() const;

signals:
};

#endif // EXPLANATION_H
