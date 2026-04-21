#include "topic.h"
#include <QJsonArray>
#include <QDebug>
#include <QRandomGenerator>

#include <algorithm>

Topic::Topic(QObject *parent)
    : QObject{parent}, explanation(nullptr), score(0)
{}

Topic::Topic(const QJsonObject& json, QObject *parent)
    : QObject{parent}, score(0)
{
    title = json["title"].toString();
    explanation = new Explanation(json["explanations"].toArray(), this);

    // Each question entry is self-contained in JSON (text, visualPath, answers, correctAnswer).
    QJsonArray questionArray = json["questions"].toArray();
    for (const QJsonValue& value : questionArray)
    {
        if (!value.isObject())
        {
            continue;
        }

        QJsonObject questionObj = value.toObject();

        QString questionText = questionObj["question"].toString();
        if (questionText.isEmpty())
        {
            continue;
        }

        Question* q = new Question(questionText, this);
        q->setVisualScenePath(questionObj["visualPath"].toString());

        int addedAnswerCount = 0;
        QJsonArray answers = questionObj["answers"].toArray();
        for (const QJsonValue& answerValue : answers)
        {
            const QString answerText = answerValue.toString();
            if (!answerText.isEmpty())
            {
                q->addAnswerChoice(answerText);
                ++addedAnswerCount;
            }
        }

        // Enforce minimum viable multiple-choice payload.
        if (addedAnswerCount < 2)
        {
            delete q;
            continue;
        }

        q->setCorrectAnswer(questionObj["correctAnswer"].toInt());

        questions.push_back(q);
    }
}

bool Topic::passed() const
{
    return this->topicPassed;
}

void Topic::updateScore(int score)
{
    if (questions.empty())
    {
        this->score = 0;
        topicPassed = false;
        return;
    }

    this->score = qBound(0, score, getQuestionCount());

    // Get a score for the topic so we can see if the user passed or not
    double percentage = static_cast<double>(this->score) / static_cast<double>(this->questions.size());

    topicPassed = (percentage >= requiredScore);

    if(topicPassed)
        emit userPassedTopic(this);
}

QString Topic::getTitle() const
{
    return title;
}

double Topic::getBestAccuracy() const
{
    if (questions.empty())
        return 0.0;
    return static_cast<double>(score) / static_cast<double>(questions.size());
}

Explanation* Topic::getExplanation() const
{
    return explanation;
}

Question* Topic::getQuestion(int index) const
{
    return questions[index];
}

int Topic::getQuestionCount() const
{
    return static_cast<int>(questions.size());
}

void Topic::shuffleQuestionsForRun()
{
    if (questions.size() <= 1)
    {
        return;
    }

    std::shuffle(questions.begin(), questions.end(), *QRandomGenerator::global());
}

void Topic::checkAnswerChoice(int currentQuestionIndex, int answerChoiceIndex)
{
    if (currentQuestionIndex < 0 || currentQuestionIndex >= static_cast<int>(questions.size()))
    {
        qDebug() << "Invalid question index";
        return;
    }

    Question* q = questions[currentQuestionIndex];

    if (q == nullptr)
    {
        qDebug() << "Questions pointer is null";
        return;
    }

    emit answerValidityChecked(q -> isCorrect(answerChoiceIndex));
}
