/*
    @Date: 04/20/2026
    @Description: The model class for a single question within a topic.
                   Manages question text, answer choices, correctness, and associated
                   visual scene paths.
 */

#ifndef QUESTION_H
#define QUESTION_H

#include <QObject>
#include <vector>
#include <QString>

using std::vector;

class Question : public QObject
{
    Q_OBJECT
public:
    /// \brief Constructs an empty question.
    explicit Question(QObject *parent = nullptr);


    /// \brief Constructs a new Question.
    /// \param questionString - the text of the question
    Question(QString questionString, QObject *parent = nullptr);

    /// \brief Returns the text of this Question.
    /// \return the text of this Question as a string
    QString getQuestionText();

    /// \brief Appends a possible answer choice.
    /// \param answerChoice - the text of the possible answer to add
    void addAnswerChoice(QString answerChoice);

    /// \brief Gets the answer choice at the given index.
    ///        The index must be within bounds of the list.
    /// \param index - the index of the desired answer choice in the list
    /// \return the answer choice's text, empty if index is outside of bounds
    QString getAnswerChoice(int index);

    /// \brief Sets the correct answer choice to the given index.
    ///        The index must be within bounds of the list.
    /// \param correctIndex - the index of the correct answer in the list
    void setCorrectAnswer(int correctIndex);

    /// \brief Checks if the answer at the given index is the correct answer.
    /// \param index - the index of the answer choice to check its correctness
    /// \return true if the index is that of the correct answer, false otherwise
    bool isCorrect(int index);

    /// \brief Sets the visual scene resource path associated with this question.
    /// \param visualScenePath - Qt resource path to a SoccerFieldLib scene JSON
    void setVisualScenePath(const QString& visualScenePath);

    /// \brief Returns the visual scene resource path associated with this question.
    /// \return Qt resource path to a SoccerFieldLib scene JSON
    QString getVisualScenePath() const;

private:
    /// \brief The question text itself.
    QString questionString;

    /// \brief The list of all possible answer choices.
    vector<QString> answerChoices;

    /// \brief The index indicating which answer choice is correct.
    int correctAnswer;

    /// \brief Qt resource path to this question's visual SoccerFieldLib scene JSON.
    QString visualScenePath;
};

#endif // QUESTION_H
