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
    /// \brief Constructs an empty explanation collection.
    explicit Explanation(QObject *parent = nullptr);

    /// \brief Constructs a new Explanation from a JSON array.
    /// \param json - the JSON array containing the text of the explanation
    Explanation(const QJsonArray& json, QObject *parent = nullptr);

    /// \brief Returns explanation text by slide index.
    /// \param index Zero-based slide index.
    /// \return Explanation sentence text, or empty string when out of range.
    QString getText(int index) const;

    /// \brief Returns visual scene resource path by slide index.
    /// \param index Zero-based slide index.
    /// \return Qt resource path, or empty string when unset/out of range.
    QString getVisualPath(int index) const;

    /// \brief Returns number of explanation slides.
    int getCount() const;

signals:
};

#endif // EXPLANATION_H
