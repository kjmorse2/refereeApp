#ifndef EXPLANATION_H
#define EXPLANATION_H

#include <QObject>
#include <QStringList>
#include <QJsonArray>

class Explanation : public QObject
{
    Q_OBJECT
private:
    QStringList textStrings;
public:
    explicit Explanation(QObject *parent = nullptr);

    /// \brief Constructs a new Explanation from a JSON array.
    /// \param json - the JSON array containing the text of the explanation
    Explanation(const QJsonArray& json, QObject *parent = nullptr);

signals:
};

#endif // EXPLANATION_H
