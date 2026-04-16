#ifndef TOPIC_H
#define TOPIC_H

#include <QObject>
#include <vector>
#include <QString>
#include <QJsonObject>
#include "explanation.h"
#include "question.h"

using std::vector;

class Topic : public QObject
{
    Q_OBJECT

private:
    // member variables
    Explanation* explanation;
    vector<Question*> questions; // list of questions contained for the topic
    bool topicPassed = false; // indicates if the user has passed the topic
    int score; // score for the topic
    const double requiredScore = .8; // score percentage needed to pass a topic
    QString title;


public:
    /// \brief Constructs an empty topic.
    explicit Topic(QObject *parent = nullptr);
    
    /// \brief Constructs a Topic from a JSON object.
    Topic(const QJsonObject& json, QObject *parent = nullptr);

    /// \brief returns if the user has passed this topic.
    /// \return boolean representing if the user has passed the topic.
    bool passed() const;

    /// \brief returns the user's best score.
    /// \return returns the best score in double format.
    double getBestAccuracy() const;

    /// \brief returns the title of this topic.
    /// \return returns the title as a QString.
    QString getTitle() const;

    /// \brief Returns the explanation for this topic.
    /// \return pointer to the Explanation object.
    Explanation* getExplanation() const;

    /// \brief Returns the Question at the given index.
    /// \param index - the index of the Question
    /// \return pointer to the Question stored at the given index
    Question* getQuestion(int index) const;

    /// \brief Returns the number of questions for this topic.
    /// \return the number of questions for this topic
    int getQuestionCount() const;

    /// \brief Randomizes question order for a new topic attempt.
    void shuffleQuestionsForRun();

signals:
    /// \brief returns if the user has passed this topic.
    void userPassedTopic(Topic* topic);

    /// \brief Emitted when a Question's answer choice validity was checked.
    /// /param isCorrect - true if answer choice was correct, false if not
    void answerValidityChecked(bool isCorrect);

public slots:
    /// \brief returns if the user has passed this topic.
    /// \param score to update the topic to.
    void updateScore(int score);

    /// \brief Checks if the answer chosen for the given Question was correct or not.
    /// \param currentQuestionIndex - the index of the current Question
    /// \param answerChoiceIndex - the index of the answer chosen
    void checkAnswerChoice(int currentQuestionIndex, int answerChoiceIndex);
};

#endif // TOPIC_H
