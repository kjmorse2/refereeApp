#include "topic.h"
#include <QJsonArray>
#include <QDir>
#include <QDebug>

namespace {

QStringList listSceneResources(const QString& directoryPath)
{
    QDir dir(directoryPath);
    if (!dir.exists()) {
        return {};
    }

    const QStringList fileNames = dir.entryList({"*.json"}, QDir::Files, QDir::Name);
    QStringList absoluteResourcePaths;
    absoluteResourcePaths.reserve(fileNames.size());
    for (const QString& fileName : fileNames) {
        absoluteResourcePaths.append(dir.filePath(fileName));
    }

    return absoluteResourcePaths;
}

}

Topic::Topic(QObject *parent)
    : QObject{parent}, explanation(nullptr), score(0), m_visualTopicNumber(-1)
{}

Topic::Topic(const QJsonObject& json, QObject *parent)
    : QObject{parent}, score(0), m_visualTopicNumber(-1)
{
    title = json["title"].toString();
    explanation = new Explanation(json["explanations"].toArray(), this);
    
    // Future: Parse questions array here if present
    QJsonArray questionArray = json["questions"].toArray();
    for (const QJsonValue& value : questionArray)
    {
        QJsonObject questionObj = value.toObject();

        QString questionText = questionObj["question"].toString();
        Question* q = new Question(questionText, this);

        QJsonArray answers = questionObj["answers"].toArray();
        for (const QJsonValue& answerValue : answers)
            q ->addAnswerChoice(answerValue.toString());

        q -> setCorrectAnswer(questionObj["correctAnswer"].toInt());

        questions.push_back(q);
    }
}

bool Topic::passed() const {
    return this->topicPassed;
}

void Topic::updateScore(int score) {
    if (questions.empty()) {
        this->score = 0;
        topicPassed = false;
        return;
    }

    this->score = qBound(0, score, getQuestionCount());

    // get a score for the topic so we can see if the user passed or not
    double percentage = static_cast<double>(this->score) / static_cast<double>(this->questions.size());

    topicPassed = (percentage >= requiredScore);

    if(topicPassed)
        emit userPassedTopic(this);
}

QString Topic::getTitle() const{
    return title;
}

double Topic::getBestAccuracy() const{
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

void Topic::setVisualTopicNumber(int visualTopicNumber)
{
    if (visualTopicNumber <= 0) {
        return;
    }

    m_visualTopicNumber = visualTopicNumber;
    loadVisualPathsForTopic(visualTopicNumber);
    rebuildPlaceholderQuestionsFromVisuals();
}

QString Topic::getExplanationVisualPathForSlide(int slideIndex) const
{
    if (slideIndex < 0 || slideIndex >= m_explanationVisualPaths.size()) {
        return "";
    }

    return m_explanationVisualPaths[slideIndex];
}

QString Topic::getQuestionVisualPath(int questionIndex) const
{
    if (questionIndex < 0 || questionIndex >= m_questionVisualPaths.size()) {
        return "";
    }

    return m_questionVisualPaths[questionIndex];
}

void Topic::loadVisualPathsForTopic(int visualTopicNumber)
{
    const QString topicBase = QString(":/visuals/Topic%1").arg(visualTopicNumber);
    m_explanationVisualPaths = listSceneResources(topicBase + "/Explinations");
    m_questionVisualPaths = listSceneResources(topicBase + "/Questions");
}

void Topic::rebuildPlaceholderQuestionsFromVisuals()
{
    if (m_questionVisualPaths.isEmpty()) {
        return;
    }

    qDeleteAll(questions);
    questions.clear();

    for (int i = 0; i < m_questionVisualPaths.size(); ++i) {
        Question* q = new Question(QString("Question %1").arg(i + 1), this);
        q->addAnswerChoice("red");
        q->addAnswerChoice("blue");
        q->setCorrectAnswer(0);
        questions.push_back(q);
    }
}

void Topic::checkAnswerChoice(int currentQuestionIndex, int answerChoiceIndex)
{
    //emit answerValidityChecked(questions[currentQuestionIndex]->isCorrect(answerChoiceIndex));
    if (currentQuestionIndex < 0 || currentQuestionIndex >= static_cast<int>(questions.size())) {
        qDebug() << "Invalid question index";
        return;
    }

    Question* q = questions[currentQuestionIndex];

    if (q == nullptr){
        qDebug() << "Questions pointer is null";
        return;
    }

    emit answerValidityChecked(q -> isCorrect(answerChoiceIndex));
}
