#include "questionscreen.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QFile>
#include <QDebug>

QuestionScreen::QuestionScreen(Topic* topic, int topicIndex, QWidget *parent)
    : QWidget{parent},
      topic(topic),
      topicIndex(topicIndex)
{
    currentQuestionIndex = 0;
    answerChoiceIndex = 0;
    correctAnswerCount = 0;
    hasAnsweredCurrentQuestion = false;
    simulationTimeRemainingSeconds = 0.0f;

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

    questionTextLabel = new QLabel(topSection);
    questionTextLabel->setWordWrap(true);
    questionTextLabel->setAlignment(Qt::AlignCenter);
    QFont qFont = questionTextLabel->font();
    qFont.setPointSize(14);
    questionTextLabel->setFont(qFont);
    if (topic->getQuestionCount() > 0)
        questionTextLabel->setText(topic->getQuestion(0)->getQuestionText());
    topLayout->addWidget(questionTextLabel);

    outerLayout->addWidget(topSection);

    // ── Middle section: soccer field ────────────────────────────────────────
    soccerField = new SoccerFieldWidget(this);
    outerLayout->addWidget(soccerField, 40);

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

    callOnTeam1 = new QPushButton("Team 1", bottomSection);
    callOnTeam2 = new QPushButton("Team 2", bottomSection);

    QFont btnFont = callOnTeam1->font();
    btnFont.setPointSize(13);
    callOnTeam1->setFont(btnFont);
    callOnTeam2->setFont(btnFont);
    callOnTeam1->setMinimumHeight(48);
    callOnTeam2->setMinimumHeight(48);

    teamButtonLayout->addWidget(callOnTeam1);
    teamButtonLayout->addWidget(callOnTeam2);
    bottomLayout->addLayout(teamButtonLayout);

    // Next button row, pinned to the right
    auto *nextRow = new QHBoxLayout();
    nextRow->addStretch();

    nextButton = new QPushButton("Next", bottomSection);
    nextButton->setFixedSize(100, 36);
    nextButton->setVisible(false);
    nextRow->addWidget(nextButton);

    bottomLayout->addLayout(nextRow);

    outerLayout->addWidget(bottomSection);
    // Signals / slots
    connect(callOnTeam1, &QPushButton::clicked, this, [this]()
    {
        answerChoiceIndex = 0;
        emit answerChoiceSelected(currentQuestionIndex, 0);
    });
    connect(callOnTeam2, &QPushButton::clicked, this, [this]()
    {
        answerChoiceIndex = 1;
        emit answerChoiceSelected(currentQuestionIndex, 1);
    });

    connect(this, &QuestionScreen::answerChoiceSelected, topic, &Topic::checkAnswerChoice);
    connect(this, &QuestionScreen::questionShuffleRequested, topic, &Topic::shuffleQuestionsForRun);
    connect(this, &QuestionScreen::topicScoreUpdateRequested, topic, &Topic::updateScore);
    connect(topic, &Topic::answerValidityChecked, this, &QuestionScreen::onAnswerValidityChecked);
    connect(nextButton, &QPushButton::clicked, this, &QuestionScreen::onNextClicked);
    connect(&simulationTimer, &QTimer::timeout, this, &QuestionScreen::onSimulationStep);
    connect(soccerField, &SoccerFieldWidget::replayRequested, this, &QuestionScreen::onReplayRequested);

    emit questionShuffleRequested();

    if (topic->getQuestionCount() > 0) 
    {
        callOnTeam1->setText(topic->getQuestion(0)->getAnswerChoice(0));
        callOnTeam2->setText(topic->getQuestion(0)->getAnswerChoice(1));
    }

    loadCurrentQuestionScene();
}

void QuestionScreen::resetForTopicStart()
{
    simulationTimer.stop();
    emit questionShuffleRequested();
    currentQuestionIndex = 0;
    answerChoiceIndex = 0;
    correctAnswerCount = 0;
    hasAnsweredCurrentQuestion = false;
    nextButton->setVisible(false);
    callOnTeam1->setEnabled(true);
    callOnTeam2->setEnabled(true);

    if (topic->getQuestionCount() > 0) 
    {
        questionTextLabel->setText(topic->getQuestion(0)->getQuestionText());
        callOnTeam1->setText(topic->getQuestion(0)->getAnswerChoice(0));
        callOnTeam2->setText(topic->getQuestion(0)->getAnswerChoice(1));
    }

    loadCurrentQuestionScene();
}

void QuestionScreen::flashButton(QPushButton *button, const QString &color, const QString &text)
{
    constexpr int kFeedbackDisplayMs = 1500;
    const QString originalText = button->text();
    const QString originalStyle = button->styleSheet();

    button->setText(text);
    button->setStyleSheet(QString("QPushButton {background-color: %1; color: white;}").arg(color));

    QTimer::singleShot(kFeedbackDisplayMs, this, [button, originalText, originalStyle]()
    {
        button->setText(originalText);
        button->setStyleSheet(originalStyle);
    });
}

void QuestionScreen::onAnswerValidityChecked(bool isCorrect)
{
    if (hasAnsweredCurrentQuestion)
        return;

    hasAnsweredCurrentQuestion = true;
    const QString feedbackColor = isCorrect ? "#28a745" : "#dc3545";
    const QString feedbackText  = isCorrect ? "Correct"  : "Incorrect";

    QPushButton *chosenButton = (answerChoiceIndex == 0) ? callOnTeam1 : callOnTeam2;
    flashButton(chosenButton, feedbackColor, feedbackText);

    if (isCorrect)
        ++correctAnswerCount;

    callOnTeam1->setEnabled(false);
    callOnTeam2->setEnabled(false);

    constexpr int kFeedbackDisplayMs = 1500;
    QTimer::singleShot(kFeedbackDisplayMs, this, [this]()
    {
        nextButton->setVisible(true);
    });

    if (currentQuestionIndex == topic->getQuestionCount() - 1)
        emit topicScoreUpdateRequested(correctAnswerCount);
}

void QuestionScreen::onNextClicked()
{
    simulationTimer.stop();

    currentQuestionIndex++;
    if (currentQuestionIndex >= topic->getQuestionCount())
        emit questionsFinished(topicIndex);
    else
    {
        hasAnsweredCurrentQuestion = false;
        callOnTeam1->setEnabled(true);
        callOnTeam2->setEnabled(true);
        nextButton->setVisible(false);
        questionTextLabel->setText(topic->getQuestion(currentQuestionIndex)->getQuestionText());
        callOnTeam1->setText(topic->getQuestion(currentQuestionIndex)->getAnswerChoice(0));
        callOnTeam2->setText(topic->getQuestion(currentQuestionIndex)->getAnswerChoice(1));
        loadCurrentQuestionScene();
    }
}

void QuestionScreen::loadCurrentQuestionScene()
{
    // Guard against stale index values during transitions.
    if (currentQuestionIndex < 0 || currentQuestionIndex >= topic->getQuestionCount())
    {
        currentSceneBytes.clear();
        soccerField->setReplayEnabled(false);
        return;
    }

    Question* currentQuestion = topic->getQuestion(currentQuestionIndex);
    // Visuals are sourced directly from course.json question.visualPath.
    const QString scenePath = (currentQuestion != nullptr) ? currentQuestion->getVisualScenePath() : "";
    if (scenePath.isEmpty())
    {
        currentSceneBytes.clear();
        soccerField->setReplayEnabled(false);
        soccerField->refresh();
        return;
    }

    QFile sceneFile(scenePath);
    if (!sceneFile.open(QIODevice::ReadOnly))
    {
        qWarning() << "Failed to open question scene" << scenePath;
        currentSceneBytes.clear();
        soccerField->setReplayEnabled(false);
        return;
    }

    currentSceneBytes = sceneFile.readAll();

    QString errorMessage;
    if (!soccerField->loadSceneFromJson(currentSceneBytes, &errorMessage))
    {
        qWarning() << "Failed to load question scene" << scenePath << errorMessage;
        currentSceneBytes.clear();
        soccerField->setReplayEnabled(false);
        return;
    }

    soccerField->setReplayEnabled(true);
    soccerField->setVisible(true);
    startScenePlayback();
}

void QuestionScreen::startScenePlayback()
{
    simulationTimeRemainingSeconds = soccerField->sceneSimulationDurationSeconds();
    simulationTimer.start(16);
}

void QuestionScreen::onSimulationStep()
{
    SoccerFieldModel* fieldModel = soccerField->model();
    if (fieldModel == nullptr)
    {
        simulationTimer.stop();
        return;
    }

    constexpr float kTimeStepSeconds = 1.0f / 60.0f;
    fieldModel->step(kTimeStepSeconds);
    soccerField->refresh();

    simulationTimeRemainingSeconds -= kTimeStepSeconds;
    if (simulationTimeRemainingSeconds <= 0.0f)
      simulationTimer.stop();
}

void QuestionScreen::onReplayRequested()
{
    if (currentSceneBytes.isEmpty())
    {
        return;
    }

    QString errorMessage;
    if (!soccerField->loadSceneFromJson(currentSceneBytes, &errorMessage))
    {
        qWarning() << "Failed to replay question scene:" << errorMessage;
        return;
    }

    startScenePlayback();
}
