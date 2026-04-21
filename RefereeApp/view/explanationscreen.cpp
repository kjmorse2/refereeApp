#include "explanationscreen.h"

#include <QDebug>
#include <QFile>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSizePolicy>
#include <QVBoxLayout>

ExplanationScreen::ExplanationScreen(Topic* topic, int topicIndex, QWidget *parent)
    : QWidget(parent),
      topic(topic),
      topicIndex(topicIndex)
{
    setObjectName("lessonScreen");

    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(28, 24, 28, 24);
    outerLayout->setSpacing(18);

    auto *headerLayout = new QHBoxLayout();
    headerLayout->setSpacing(12);

    auto *backBtn = new QPushButton("< Exit Topic", this);
    backBtn->setObjectName("secondaryButton");
    connect(backBtn, &QPushButton::clicked, this, &ExplanationScreen::backRequested);
    headerLayout->addWidget(backBtn, 0, Qt::AlignLeft | Qt::AlignTop);
    headerLayout->addStretch();

    auto *titleStack = new QVBoxLayout();
    titleStack->setSpacing(6);

    auto *eyebrow = new QLabel("TRAINING DRILL", this);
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

    currentSlideIndex = 0;
    simulationTimeRemainingSeconds = 0.0f;

    auto *textCard = new QFrame(this);
    textCard->setObjectName("lessonCard");
    auto *textLayout = new QVBoxLayout(textCard);
    textLayout->setContentsMargins(24, 22, 24, 22);
    textLayout->setSpacing(12);

    auto *textTitle = new QLabel("Play Breakdown", textCard);
    textTitle->setObjectName("sectionHeading");

    textLabel = new QLabel(textCard);
    textLabel->setObjectName("bodyLabel");
    textLabel->setWordWrap(true);
    textLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    textLayout->addWidget(textTitle);
    textLayout->addWidget(textLabel);

    fieldCard = new QFrame(this);
    fieldCard->setObjectName("fieldCard");
    fieldCard->setMinimumHeight(410);
    fieldCard->setMaximumHeight(410);
    auto *fieldLayout = new QVBoxLayout(fieldCard);
    fieldLayout->setContentsMargins(18, 18, 18, 18);
    fieldLayout->setSpacing(12);

    auto *fieldHeader = new QHBoxLayout();
    auto *fieldTitle = new QLabel("Scenario Replay", fieldCard);
    fieldTitle->setObjectName("sectionHeading");
    auto *fieldHint = new QLabel("Watch the positioning on the pitch.", fieldCard);
    fieldHint->setObjectName("supportLabel");

    fieldHeader->addWidget(fieldTitle);
    fieldHeader->addStretch();
    fieldHeader->addWidget(fieldHint);

    soccerField = new SoccerFieldWidget(fieldCard);
    soccerField->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    soccerField->setMinimumHeight(320);

    fieldLayout->addLayout(fieldHeader);
    fieldLayout->addWidget(soccerField, 1);

    actionCard = new QFrame(this);
    actionCard->setObjectName("lessonCard");
    auto *actionRow = new QHBoxLayout(actionCard);
    actionRow->setContentsMargins(20, 16, 20, 16);
    actionRow->addStretch();

    nextButton = new QPushButton("Next Play", actionCard);
    nextButton->setObjectName("primaryButton");
    actionRow->addWidget(nextButton);

    outerLayout->addStretch(1);
    outerLayout->addWidget(textCard);
    outerLayout->addWidget(fieldCard);
    outerLayout->addWidget(actionCard);
    outerLayout->addStretch(1);

    connect(nextButton, &QPushButton::clicked, this, &ExplanationScreen::onNextClicked);
    connect(&simulationTimer, &QTimer::timeout, this, &ExplanationScreen::onSimulationStep);
    connect(soccerField, &SoccerFieldWidget::replayRequested, this, &ExplanationScreen::onReplayRequested);

    updateSlideContent();
    loadCurrentExplanationScene();
}

void ExplanationScreen::resetForTopicStart()
{
    simulationTimer.stop();
    currentSlideIndex = 0;
    updateSlideContent();
    loadCurrentExplanationScene();
}

void ExplanationScreen::onNextClicked()
{
    simulationTimer.stop();
    currentSlideIndex++;
    if (currentSlideIndex >= topic->getExplanation()->getCount())
    {
        emit explanationsFinished(topicIndex);
    }
    else
    {
        updateSlideContent();
        loadCurrentExplanationScene();
    }
}

void ExplanationScreen::updateSlideContent()
{
    const int slideCount = topic->getExplanation()->getCount();
    textLabel->setText(topic->getExplanation()->getText(currentSlideIndex));
    const bool hasVisual = !topic->getExplanation()->getVisualPath(currentSlideIndex).isEmpty();
    fieldCard->setVisible(hasVisual);
    actionCard->setContentsMargins(0, hasVisual ? 0 : 8, 0, 0);

    if (slideCount > 0)
    {
        progressLabel->setText(QString("Slide %1 of %2").arg(currentSlideIndex + 1).arg(slideCount));
        nextButton->setText((currentSlideIndex == slideCount - 1) ? "Start Questions" : "Next Play");
    }
    else
    {
        progressLabel->setText("No slides loaded");
        nextButton->setText("Start Questions");
    }
}

void ExplanationScreen::loadCurrentExplanationScene()
{
    const QString scenePath = topic->getExplanation()->getVisualPath(currentSlideIndex);
    if (scenePath.isEmpty())
    {
        currentSceneBytes.clear();
        fieldCard->setVisible(false);
        soccerField->setReplayEnabled(false);
        soccerField->refresh();
        return;
    }

    fieldCard->setVisible(true);

    QFile sceneFile(scenePath);
    if (!sceneFile.open(QIODevice::ReadOnly))
    {
        qWarning() << "Failed to open explanation scene" << scenePath;
        currentSceneBytes.clear();
        fieldCard->setVisible(false);
        soccerField->setReplayEnabled(false);
        return;
    }

    currentSceneBytes = sceneFile.readAll();

    QString errorMessage;
    if (!soccerField->loadSceneFromJson(currentSceneBytes, &errorMessage))
    {
        qWarning() << "Failed to load explanation scene" << scenePath << errorMessage;
        currentSceneBytes.clear();
        fieldCard->setVisible(false);
        soccerField->setReplayEnabled(false);
        return;
    }

    soccerField->setReplayEnabled(true);
    soccerField->setVisible(true);
    startScenePlayback();
}

void ExplanationScreen::startScenePlayback()
{
    simulationTimeRemainingSeconds = soccerField->sceneSimulationDurationSeconds();
    simulationTimer.start(16);
}

void ExplanationScreen::onSimulationStep()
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

void ExplanationScreen::onReplayRequested()
{
    if (currentSceneBytes.isEmpty())
    {
        return;
    }

    QString errorMessage;
    if (!soccerField->loadSceneFromJson(currentSceneBytes, &errorMessage))
    {
        qWarning() << "Failed to replay explanation scene:" << errorMessage;
        return;
    }

    startScenePlayback();
}
