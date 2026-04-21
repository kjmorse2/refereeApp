/*
    @Date: 04/20/2026
    @Description: The model class for a single topic within a module. Manages topic state
                   including pass/fail status, scoring, and question management. Emits signals
                   when topics are passed and answer validity is checked.
 */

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
    /// \brief The explanation content for this topic.
    Explanation* explanation;

    /// \brief List of questions contained for the topic.
    vector<Question*> questions;

    /// \brief Flag indicating if the user has passed the topic (score >= 80%).
    bool topicPassed = false;

    /// \brief Current score for the topic (number of correct answers).
    int score;

    /// \brief Score percentage needed to pass a topic.
    const double requiredScore = .8;

    /// \brief The title of this topic.
    QString title;


public:
    /// \brief Constructs an empty topic.
    explicit Topic(QObject *parent = nullptr);
    
    /// \brief Constructs a Topic from a JSON object.
    /// \param json - the JSON object containing topic data
    Topic(const QJsonObject& json, QObject *parent = nullptr);

    /// \brief Returns whether the user has passed this topic.
    /// \return true if the user's score is >= 80%, false otherwise
    bool passed() const;

    /// \brief Returns the user's best score on this topic.
    /// \return the best accuracy as a percentage in double format
    double getBestAccuracy() const;

    /// \brief Returns the title of this topic.
    /// \return the title as a QString
    QString getTitle() const;

    /// \brief Returns the explanation for this topic.
    /// \return pointer to the Explanation object
    Explanation* getExplanation() const;

    /// \brief Returns the Question at the given index.
    /// \param index - the index of the Question to retrieve
    /// \return pointer to the Question stored at the given index
    Question* getQuestion(int index) const;

    /// \brief Returns the number of questions for this topic.
    /// \return the count of questions contained in this topic
    int getQuestionCount() const;

    /// \brief Randomizes question order for a new topic attempt.
    void shuffleQuestionsForRun();

signals:
    /// \brief Emitted when the user has passed this topic (score >= 80%).
    /// \param topic - the topic that was passed
    void userPassedTopic(Topic* topic);

    /// \brief Emitted when a Question's answer choice validity was checked.
    /// \param isCorrect - true if answer choice was correct, false if not
    void answerValidityChecked(bool isCorrect);

public slots:
    /// \brief Updates topic score and sets passed state based on threshold.
    /// \param score - number of correct answers scored in this attempt
    void updateScore(int score);

    /// \brief Checks if the answer chosen for the given Question was correct.
    /// \param currentQuestionIndex - the index of the current Question
    /// \param answerChoiceIndex - the index of the answer chosen
    void checkAnswerChoice(int currentQuestionIndex, int answerChoiceIndex);
};

#endif // TOPIC_H
