/*
    @Date: 04/20/2026
    @Description: The model class for explanation content. Stores and provides access
                   to explanation slides with associated visual scene paths.
 */

#ifndef EXPLANATION_H
#define EXPLANATION_H

#include <QObject>
#include <QVector>
#include <QJsonArray>

class Explanation : public QObject
{
    Q_OBJECT
private:
    /// \brief Structure representing a single explanation slide.
    struct ExplanationItem
    {
        QString text;       ///< The text content of the slide.
        QString visualPath; ///< The resource path to the visual JSON scene.
    };

    /// \brief Collection of explanation slides.
    QVector<ExplanationItem> items;
public:
    /// \brief Constructs an empty explanation collection.
    explicit Explanation(QObject *parent = nullptr);

    /// \brief Constructs a new Explanation from a JSON array.
    /// \param json - the JSON array containing the text of the explanation
    Explanation(const QJsonArray& json, QObject *parent = nullptr);

    /// \brief Returns explanation text by slide index.
    /// \param index - zero-based slide index
    /// \return explanation sentence text, or empty string when out of range
    QString getText(int index) const;

    /// \brief Returns visual scene resource path by slide index.
    /// \param index - zero-based slide index
    /// \return Qt resource path, or empty string when unset/out of range
    QString getVisualPath(int index) const;

    /// \brief Returns the number of explanation slides.
    /// \return number of slides in this explanation
    int getCount() const;
};

#endif // EXPLANATION_H
