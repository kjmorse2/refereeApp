#ifndef EXPLANATION_H
#define EXPLANATION_H

#include <QObject>
#include <string>

using std::string;

class Explanation : public QObject
{
    Q_OBJECT
public:
    explicit Explanation(QObject *parent = nullptr);

    /// \brief Constructs a new Explanation.
    /// \param explanationString - the text of the explanation
    Explanation(string explanationString);

signals:
};

#endif // EXPLANATION_H
