#ifndef QUESTION_H
#define QUESTION_H

#include <QObject>
#include <vector>
#include <string>

using std::string;
using std::vector;

class Question : public QObject
{ 
    Q_OBJECT
public:
    explicit Question(QObject *parent = nullptr);


    /// \brief Constructs a new Question.
    /// \param questionString - the text of the question
    Question(string questionString);

    /// \brief Adds a possible answer choice.
    /// \param answerChoice - the text of the possible answer to add
    void addAnswerChoice(string answerChoice);

    /// \brief Sets the correct answer choice.
    /// \param correctIndex - the index of the correct answer in the list
    void setCorrectAnswer(int correctIndex);

    /// \brief Checks if the answer at the given index is the correct answer.
    /// \param index - the index of the answer choice to check its correctness
    /// \return true if the index is that of the correct answer, false otherwise
    bool isCorrect(int index);

    /// \brief Gets the answer choice at the given index.
    /// \param index - the index of the desired answer choice in the list
    /// \return the answer choice's text
    string getAnswerChoice(int index);

private:
    /// \brief The question itself.
    string questionString;

    /// \brief The list of possible answer choices.
    vector<string> answerChoices;

    /// \brief The index of the correct answer choice.
    int correctAnswer;
};

#endif // QUESTION_H
