#include "questionscreen.h"

#include <QDebug>
#include <QFile>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSizePolicy>
#include <QTimer>
#include <QVBoxLayout>

QuestionScreen::QuestionScreen(Topic* topic, int topicIndex, QWidget *parent)
    : QWidget{parent},
      topic(topic),
      topicIndex(topicIndex)
{
    setObjectName("lessonScreen");

    currentQuestionIndex = 0;
    answerChoiceIndex = 0;
    correctAnswerCount = 0;
    hasAnsweredCurrentQuestion = false;
    simulationTimeRemainingSeconds = 0.0f;

    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(28, 24, 28, 24);
    outerLayout->setSpacing(18);

    auto *headerLayout = new QHBoxLayout();
    headerLayout->setSpacing(12);

    auto *backBtn = new QPushButton("< Exit Topic", this);
    backBtn->setObjectName("secondaryButton");
    connect(backBtn, &QPushButton::clicked, this, &QuestionScreen::backRequested);
    headerLayout->addWidget(backBtn, 0, Qt::AlignLeft | Qt::AlignTop);
    headerLayout->addStretch();

    auto *titleStack = new QVBoxLayout();
    titleStack->setSpacing(6);

    auto *eyebrow = new QLabel("MATCH DECISION", this);
    eyebrow->setObjectName("eyebrowLabel");
    eyebrow->setAlignment(Qt::AlignCenter);

    auto *heading = new QLabel(topic->getTitle(), this);
    heading->setObjectName("titleLabel");
    heading->setAlignment(Qt::AlignCenter);
    QFont headingFont = heading->font();
    headingFont.setPointSize(22);
    headingFont.setBold(true);
    heading->setFont(headingFont);

    progressLabel = new QLabel(this);
    progressLabel->setObjectName("progressPill");
    progressLabel->setAlignment(Qt::AlignCenter);

    titleStack->addWidget(eyebrow, 0, Qt::AlignHCenter);
    titleStack->addWidget(heading, 0, Qt::AlignHCenter);
    titleStack->addWidget(progressLabel, 0, Qt::AlignHCenter);

    headerLayout->addLayout(titleStack, 1);
    headerLayout->addStretch();
    headerLayout->addSpacing(backBtn->sizeHint().width());

    outerLayout->addLayout(headerLayout);

    auto *questionCard = new QFrame(this);
    questionCard->setObjectName("lessonCard");
    auto *questionLayout = new QVBoxLayout(questionCard);
    questionLayout->setContentsMargins(24, 22, 24, 22);
    questionLayout->setSpacing(12);

    auto *questionPrompt = new QLabel("Who gets the call?", questionCard);
    questionPrompt->setObjectName("sectionHeading");

    questionTextLabel = new QLabel(questionCard);
    questionTextLabel->setObjectName("bodyLabel");
    questionTextLabel->setWordWrap(true);
    questionTextLabel->setAlignment(Qt::AlignCenter);

    questionLayout->addWidget(questionPrompt);
    questionLayout->addWidget(questionTextLabel);

    fieldCard = new QFrame(this);
    fieldCard->setObjectName("fieldCard");
    fieldCard->setMinimumHeight(390);
    fieldCard->setMaximumHeight(390);
    auto *fieldLayout = new QVBoxLayout(fieldCard);
    fieldLayout->setContentsMargins(18, 18, 18, 18);
    fieldLayout->setSpacing(12);

    auto *fieldHeader = new QHBoxLayout();
    auto *fieldTitle = new QLabel("Live Scenario", fieldCard);
    fieldTitle->setObjectName("sectionHeading");
    auto *fieldHint = new QLabel("Study the field before making the call.", fieldCard);
    fieldHint->setObjectName("supportLabel");

    fieldHeader->addWidget(fieldTitle);
    fieldHeader->addStretch();
    fieldHeader->addWidget(fieldHint);

    soccerField = new SoccerFieldWidget(fieldCard);
    soccerField->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    soccerField->setMinimumHeight(300);

    fieldLayout->addLayout(fieldHeader);
    fieldLayout->addWidget(soccerField, 1);

    auto *answerCard = new QFrame(this);
    answerCard->setObjectName("lessonCard");
    auto *bottomLayout = new QVBoxLayout(answerCard);
    bottomLayout->setContentsMargins(24, 22, 24, 22);
    bottomLayout->setSpacing(16);

    auto *answerLabel = new QLabel("Make your decision", answerCard);
    answerLabel->setObjectName("sectionHeading");
    bottomLayout->addWidget(answerLabel);

    auto *teamButtonLayout = new QHBoxLayout();
    teamButtonLayout->setSpacing(16);

    optionButton1 = new QPushButton("Team 1", answerCard);
    optionButton1->setObjectName("choiceButton");
    optionButton2 = new QPushButton("Team 2", answerCard);
    optionButton2->setObjectName("choiceButton");

    QFont btnFont = optionButton1->font();
    btnFont.setPointSize(13);
    btnFont.setBold(true);
    optionButton1->setFont(btnFont);
    optionButton2->setFont(btnFont);
    optionButton1->setMinimumHeight(56);
    optionButton2->setMinimumHeight(56);

    teamButtonLayout->addWidget(optionButton1);
    teamButtonLayout->addWidget(optionButton2);
    bottomLayout->addLayout(teamButtonLayout);

    auto *nextRow = new QHBoxLayout();
    nextRow->addStretch();

    nextButton = new QPushButton("Next Question", answerCard);
    nextButton->setObjectName("primaryButton");
    nextButton->setMinimumSize(150, 44);
    nextButton->setVisible(false);
    nextRow->addWidget(nextButton);

    bottomLayout->addLayout(nextRow);

    outerLayout->addWidget(questionCard);
    outerLayout->addWidget(fieldCard);
    outerLayout->addWidget(answerCard);

    connect(optionButton1, &QPushButton::clicked, this, [this]()
    {
        answerChoiceIndex = 0;
        emit answerChoiceSelected(currentQuestionIndex, 0);
    });
    connect(optionButton2, &QPushButton::clicked, this, [this]()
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
    updateQuestionContent();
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
    optionButton1->setEnabled(true);
    optionButton2->setEnabled(true);

    updateQuestionContent();
    loadCurrentQuestionScene();
}

void QuestionScreen::updateQuestionContent()
{
    const int questionCount = topic->getQuestionCount();
    if (questionCount <= 0)
    {
        progressLabel->setText("No questions loaded");
        questionTextLabel->setText("Questions for this topic could not be loaded.");
        optionButton1->setText("Team 1");
        optionButton2->setText("Team 2");
        nextButton->setText("Finish");
        return;
    }

    Question* currentQuestion = topic->getQuestion(currentQuestionIndex);
    questionTextLabel->setText(currentQuestion->getQuestionText());
    optionButton1->setText(currentQuestion->getAnswerChoice(0));
    optionButton2->setText(currentQuestion->getAnswerChoice(1));
    progressLabel->setText(QString("Question %1 of %2").arg(currentQuestionIndex + 1).arg(questionCount));
    nextButton->setText((currentQuestionIndex == questionCount - 1) ? "Finish Topic" : "Next Question");
}

void QuestionScreen::flashButton(QPushButton *button, const QString &color, const QString &text)
{
    constexpr int kFeedbackDisplayMs = 1500;
    const QString originalText = button->text();
    const QString originalStyle = button->styleSheet();

    button->setText(text);
    button->setStyleSheet(QString("QPushButton { background-color: %1; color: white; border: none; }").arg(color));

    QTimer::singleShot(kFeedbackDisplayMs, this, [button, originalText, originalStyle]()
    {
        button->setText(originalText);
        button->setStyleSheet(originalStyle);
    });
}

void QuestionScreen::onAnswerValidityChecked(bool isCorrect)
{
    if (hasAnsweredCurrentQuestion)
    {
        return;
    }

    hasAnsweredCurrentQuestion = true;
    const QString feedbackColor = isCorrect ? "#2fb65d" : "#ef5a4c";
    const QString feedbackText = isCorrect ? "Correct" : "Incorrect";

    QPushButton *chosenButton = (answerChoiceIndex == 0) ? optionButton1 : optionButton2;
    flashButton(chosenButton, feedbackColor, feedbackText);

    if (isCorrect)
    {
        ++correctAnswerCount;
    }

    optionButton1->setEnabled(false);
    optionButton2->setEnabled(false);

    constexpr int kFeedbackDisplayMs = 1500;
    QTimer::singleShot(kFeedbackDisplayMs, this, [this]()
    {
        nextButton->setVisible(true);
    });

    if (currentQuestionIndex == topic->getQuestionCount() - 1)
    {
        emit topicScoreUpdateRequested(correctAnswerCount);
    }
}

void QuestionScreen::onNextClicked()
{
    simulationTimer.stop();

    currentQuestionIndex++;
    if (currentQuestionIndex >= topic->getQuestionCount())
    {
        emit questionsFinished(topicIndex);
    }
    else
    {
        hasAnsweredCurrentQuestion = false;
        optionButton1->setEnabled(true);
        optionButton2->setEnabled(true);
        nextButton->setVisible(false);
        updateQuestionContent();
        loadCurrentQuestionScene();
    }
}

void QuestionScreen::loadCurrentQuestionScene()
{
    if (currentQuestionIndex < 0 || currentQuestionIndex >= topic->getQuestionCount())
    {
        currentSceneBytes.clear();
        soccerField->setReplayEnabled(false);
        return;
    }

    Question* currentQuestion = topic->getQuestion(currentQuestionIndex);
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
    {
        simulationTimer.stop();
    }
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
