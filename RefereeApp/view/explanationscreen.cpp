#include "explanationscreen.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFile>
#include <QDebug>

ExplanationScreen::ExplanationScreen(Topic* topic, int topicIndex, QWidget *parent)
    : QWidget(parent),
      topic(topic),
      topicIndex(topicIndex)
{
    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setAlignment(Qt::AlignCenter);
    outerLayout->setSpacing(20);

    // Back button
    auto *backBtn = new QPushButton("← Exit Topic", this);
    connect(backBtn, &QPushButton::clicked, this, &ExplanationScreen::backRequested);
    outerLayout->addWidget(backBtn, 0, Qt::AlignLeft);

    auto *heading = new QLabel("Explanation", this);
    heading->setAlignment(Qt::AlignCenter);
    QFont hFont = heading->font();
    hFont.setPointSize(20);
    hFont.setBold(true);
    heading->setFont(hFont);
    outerLayout->addWidget(heading);

    currentSlideIndex = 0;
    simulationTimeRemainingSeconds = 0.0f;

    textLabel = new QLabel(this);
    textLabel->setWordWrap(true);
    textLabel->setText(topic->getExplanation()->getText(currentSlideIndex));

    soccerField = new SoccerFieldWidget(this);

    nextButton = new QPushButton("Next", this);

    outerLayout->addWidget(textLabel);
    outerLayout->addWidget(soccerField, 1);
    outerLayout->addWidget(nextButton);

    connect(nextButton, &QPushButton::clicked, this, &ExplanationScreen::onNextClicked);
    connect(&simulationTimer, &QTimer::timeout, this, &ExplanationScreen::onSimulationStep);
    connect(soccerField, &SoccerFieldWidget::replayRequested, this, &ExplanationScreen::onReplayRequested);

    loadCurrentExplanationScene();
}

void ExplanationScreen::resetForTopicStart()
{
    simulationTimer.stop();
    currentSlideIndex = 0;
    textLabel->setText(topic->getExplanation()->getText(currentSlideIndex));
    loadCurrentExplanationScene();
}

void ExplanationScreen::onNextClicked()
{
    simulationTimer.stop();
    currentSlideIndex++;
    if (currentSlideIndex >= topic->getExplanation()->getCount())
        emit explanationsFinished(topicIndex);
    else
    {
        textLabel->setText(topic->getExplanation()->getText(currentSlideIndex));
        loadCurrentExplanationScene();
    }
}

void ExplanationScreen::loadCurrentExplanationScene()
{
    const QString scenePath = topic->getExplanation()->getVisualPath(currentSlideIndex);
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
        qWarning() << "Failed to open explanation scene" << scenePath;
        currentSceneBytes.clear();
        soccerField->setReplayEnabled(false);
        return;
    }

    currentSceneBytes = sceneFile.readAll();

    QString errorMessage;
    if (!soccerField->loadSceneFromJson(currentSceneBytes, &errorMessage))
    {
        qWarning() << "Failed to load explanation scene" << scenePath << errorMessage;
        currentSceneBytes.clear();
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
        simulationTimer.stop();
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
