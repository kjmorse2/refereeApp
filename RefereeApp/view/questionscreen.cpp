#include "questionscreen.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QFile>
#include <QDebug>

QuestionScreen::QuestionScreen(Topic* topic, int topicIndex, QWidget *parent)
    : QWidget{parent}
{
    m_topic = topic;
    m_topicIndex = topicIndex;
    m_currentQuestionIndex = 0;
    m_answerChoiceIndex = 0;
    m_correctAnswerCount = 0;
    m_hasAnsweredCurrentQuestion = false;
    m_simulationTimeRemainingSeconds = 0.0f;

    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setSpacing(0);
    outerLayout->setContentsMargins(0, 0, 0, 0);

    // ── Top section: question text ──────────────────────────────────────────
    auto *topSection = new QWidget(this);
    topSection->setObjectName("topSection");
    topSection->setStyleSheet("#topSection {background: palette(window); "
                              "border-bottom: 1px solid palette(mid);}");
    auto *topLayout = new QVBoxLayout(topSection);
    topLayout->setContentsMargins(24, 20, 24, 20);

    // Back button
    auto *backBtn = new QPushButton("← Exit Topic", this);
    connect(backBtn, &QPushButton::clicked, this, &QuestionScreen::backRequested);
    topLayout->addWidget(backBtn, 0, Qt::AlignLeft);

    m_questionTextLabel = new QLabel(topSection);
    m_questionTextLabel->setWordWrap(true);
    m_questionTextLabel->setAlignment(Qt::AlignCenter);
    QFont qFont = m_questionTextLabel->font();
    qFont.setPointSize(14);
    m_questionTextLabel->setFont(qFont);
    if (m_topic->getQuestionCount() > 0) {
        m_questionTextLabel->setText(m_topic->getQuestion(0)->getQuestionText());
    }
    topLayout->addWidget(m_questionTextLabel);

    outerLayout->addWidget(topSection);

    // ── Middle section: soccer field ────────────────────────────────────────
    m_soccerField = new SoccerFieldWidget(this);
    outerLayout->addWidget(m_soccerField, 40);

    // ── Bottom section: team buttons + next ─────────────────────────────────
    auto *bottomSection = new QWidget(this);
    bottomSection->setObjectName("bottomSection");
    bottomSection->setStyleSheet("#bottomSection {background: palette(window); "
                                 "border-top: 1px solid palette(mid);}");
    auto *bottomLayout = new QVBoxLayout(bottomSection);
    bottomLayout->setContentsMargins(24, 20, 24, 20);
    bottomLayout->setSpacing(16);

    // Team selection buttons row
    auto *teamButtonLayout = new QHBoxLayout();
    teamButtonLayout->setSpacing(16);

    m_callOnTeam1 = new QPushButton("Team 1", bottomSection);
    m_callOnTeam2 = new QPushButton("Team 2", bottomSection);

    QFont btnFont = m_callOnTeam1->font();
    btnFont.setPointSize(13);
    m_callOnTeam1->setFont(btnFont);
    m_callOnTeam2->setFont(btnFont);
    m_callOnTeam1->setMinimumHeight(48);
    m_callOnTeam2->setMinimumHeight(48);

    teamButtonLayout->addWidget(m_callOnTeam1);
    teamButtonLayout->addWidget(m_callOnTeam2);
    bottomLayout->addLayout(teamButtonLayout);

    // Next button row, pinned to the right
    auto *nextRow = new QHBoxLayout();
    nextRow->addStretch();

    m_nextButton = new QPushButton("Next", bottomSection);
    m_nextButton->setFixedSize(100, 36);
    m_nextButton->setVisible(false);
    nextRow->addWidget(m_nextButton);

    bottomLayout->addLayout(nextRow);

    outerLayout->addWidget(bottomSection);
    // Signals / slots
    connect(m_callOnTeam1, &QPushButton::clicked, this, [this]()
    {
        m_answerChoiceIndex = 0;
        emit answerChoiceSelected(m_currentQuestionIndex, 0);
    });
    connect(m_callOnTeam2, &QPushButton::clicked, this, [this]()
    {
        m_answerChoiceIndex = 1;
        emit answerChoiceSelected(m_currentQuestionIndex, 1);
    });

    connect(this, &QuestionScreen::answerChoiceSelected, m_topic, &Topic::checkAnswerChoice);
    connect(this, &QuestionScreen::questionShuffleRequested, m_topic, &Topic::shuffleQuestionsForRun);
    connect(this, &QuestionScreen::topicScoreUpdateRequested, m_topic, &Topic::updateScore);
    connect(m_topic, &Topic::answerValidityChecked, this, &QuestionScreen::onAnswerValidityChecked);
    connect(m_nextButton, &QPushButton::clicked, this, &QuestionScreen::onNextClicked);
    connect(&m_simulationTimer, &QTimer::timeout, this, &QuestionScreen::onSimulationStep);
    connect(m_soccerField, &SoccerFieldWidget::replayRequested, this, &QuestionScreen::onReplayRequested);

    emit questionShuffleRequested();

    if (m_topic->getQuestionCount() > 0) {
        m_callOnTeam1->setText(m_topic->getQuestion(0)->getAnswerChoice(0));
        m_callOnTeam2->setText(m_topic->getQuestion(0)->getAnswerChoice(1));
    }

    loadCurrentQuestionScene();
}

void QuestionScreen::resetForTopicStart()
{
    m_simulationTimer.stop();
    emit questionShuffleRequested();
    m_currentQuestionIndex = 0;
    m_answerChoiceIndex = 0;
    m_correctAnswerCount = 0;
    m_hasAnsweredCurrentQuestion = false;
    m_nextButton->setVisible(false);
    m_callOnTeam1->setEnabled(true);
    m_callOnTeam2->setEnabled(true);

    if (m_topic->getQuestionCount() > 0) {
        m_questionTextLabel->setText(m_topic->getQuestion(0)->getQuestionText());
        m_callOnTeam1->setText(m_topic->getQuestion(0)->getAnswerChoice(0));
        m_callOnTeam2->setText(m_topic->getQuestion(0)->getAnswerChoice(1));
    }

    loadCurrentQuestionScene();
}

void QuestionScreen::flashButton(QPushButton *button, const QString &color, const QString &text)
{
    const QString originalText = button->text();
    const QString originalStyle = button->styleSheet();

    button->setText(text);
    button->setStyleSheet(QString("QPushButton {background-color: %1; color: white;}").arg(color));

    QTimer::singleShot(1500, this, [button, originalText, originalStyle]()
    {
        button->setText(originalText);
        button->setStyleSheet(originalStyle);
    });
}

void QuestionScreen::onAnswerValidityChecked(bool isCorrect)
{
    if (m_hasAnsweredCurrentQuestion) {
        return;
    }

    m_hasAnsweredCurrentQuestion = true;
    const QString feedbackColor = isCorrect ? "#28a745" : "#dc3545";
    const QString feedbackText  = isCorrect ? "Correct"  : "Incorrect";

    QPushButton *chosenButton = (m_answerChoiceIndex == 0) ? m_callOnTeam1 : m_callOnTeam2;
    flashButton(chosenButton, feedbackColor, feedbackText);

    if (isCorrect) {
        ++m_correctAnswerCount;
    }

    m_callOnTeam1->setEnabled(false);
    m_callOnTeam2->setEnabled(false);

    m_nextButton->setVisible(true);

    if (m_currentQuestionIndex == m_topic->getQuestionCount() - 1) {
        emit topicScoreUpdateRequested(m_correctAnswerCount);
    }
}

void QuestionScreen::onNextClicked()
{
    m_simulationTimer.stop();

    m_currentQuestionIndex++;
    if (m_currentQuestionIndex >= m_topic->getQuestionCount())
    {
        emit questionsFinished(m_topicIndex);
    }
    else
    {
        m_hasAnsweredCurrentQuestion = false;
        m_callOnTeam1->setEnabled(true);
        m_callOnTeam2->setEnabled(true);
        m_nextButton->setVisible(false);
        m_questionTextLabel->setText(m_topic->getQuestion(m_currentQuestionIndex)->getQuestionText());
        m_callOnTeam1->setText(m_topic->getQuestion(m_currentQuestionIndex)->getAnswerChoice(0));
        m_callOnTeam2->setText(m_topic->getQuestion(m_currentQuestionIndex)->getAnswerChoice(1));
        loadCurrentQuestionScene();
    }
}

void QuestionScreen::loadCurrentQuestionScene()
{
    // Guard against stale index values during transitions.
    if (m_currentQuestionIndex < 0 || m_currentQuestionIndex >= m_topic->getQuestionCount()) {
        m_currentSceneBytes.clear();
        m_soccerField->setReplayEnabled(false);
        return;
    }

    Question* currentQuestion = m_topic->getQuestion(m_currentQuestionIndex);
    // Visuals are sourced directly from course.json question.visualPath.
    const QString scenePath = (currentQuestion != nullptr) ? currentQuestion->getVisualScenePath() : "";
    if (scenePath.isEmpty()) {
        m_currentSceneBytes.clear();
        m_soccerField->setReplayEnabled(false);
        m_soccerField->refresh();
        return;
    }

    QFile sceneFile(scenePath);
    if (!sceneFile.open(QIODevice::ReadOnly)) {
        qWarning() << "Failed to open question scene" << scenePath;
        m_currentSceneBytes.clear();
        m_soccerField->setReplayEnabled(false);
        return;
    }

    m_currentSceneBytes = sceneFile.readAll();

    QString errorMessage;
    if (!m_soccerField->loadSceneFromJson(m_currentSceneBytes, &errorMessage)) {
        qWarning() << "Failed to load question scene" << scenePath << errorMessage;
        m_currentSceneBytes.clear();
        m_soccerField->setReplayEnabled(false);
        return;
    }

    m_soccerField->setReplayEnabled(true);
    m_soccerField->setVisible(true);
    startScenePlayback();
}

void QuestionScreen::startScenePlayback()
{
    m_simulationTimeRemainingSeconds = m_soccerField->sceneSimulationDurationSeconds();
    m_simulationTimer.start(16);
}

void QuestionScreen::onSimulationStep()
{
    SoccerFieldModel* fieldModel = m_soccerField->model();
    if (fieldModel == nullptr) {
        m_simulationTimer.stop();
        return;
    }

    constexpr float kTimeStepSeconds = 1.0f / 60.0f;
    fieldModel->step(kTimeStepSeconds);
    m_soccerField->refresh();

    m_simulationTimeRemainingSeconds -= kTimeStepSeconds;
    if (m_simulationTimeRemainingSeconds <= 0.0f) {
        m_simulationTimer.stop();
    }
}

void QuestionScreen::onReplayRequested()
{
    if (m_currentSceneBytes.isEmpty()) {
        return;
    }

    QString errorMessage;
    if (!m_soccerField->loadSceneFromJson(m_currentSceneBytes, &errorMessage)) {
        qWarning() << "Failed to replay question scene:" << errorMessage;
        return;
    }

    startScenePlayback();
}
