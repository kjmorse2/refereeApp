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

    /// \brief Removes the answer choice at the given index.
    ///        The index must be within bounds of the list.
    /// \param index - the index of the list to remove
    void removeAnswerChoice(int index);

    /// \brief Modifies the current answer at the given index with
    ///        the given new answer choice text.
    ///        The index must be within bounds of the list.
    /// \param index - the index of the answer choice to modify
    /// \param newAnswerChoice - the text of the new answer choice
    void modifyAnswerChoice(int index, QString newAnswerChoice);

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

private:
    /// \brief The question itself.
    QString questionString;

    /// \brief The list of possible answer choices.
    vector<QString> answerChoices;

    /// \brief The index of the correct answer choice.
    int correctAnswer;
};

#endif // QUESTION_H
