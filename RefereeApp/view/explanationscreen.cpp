#include "explanationscreen.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFile>
#include <QDebug>

ExplanationScreen::ExplanationScreen(Topic* topic, int topicIndex, QWidget *parent) :QWidget(parent)
{
    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setAlignment(Qt::AlignCenter);
    outerLayout->setSpacing(20);

    // Back button
    auto *backBtn = new QPushButton("← Exit Topic", this);
    connect(backBtn, &QPushButton::clicked, this, &ExplanationScreen::backRequested);
   outerLayout->addWidget(backBtn, 0, Qt::AlignLeft);

    auto *heading = new QLabel("Explanations", this);
    heading->setAlignment(Qt::AlignCenter);
    QFont hFont = heading->font();
    hFont.setPointSize(20);
    hFont.setBold(true);
    heading->setFont(hFont);
    outerLayout->addWidget(heading);

    m_topic = topic;
    m_topicIndex = topicIndex;
    m_currentSlideIndex = 0;
   m_simulationTimeRemainingSeconds = 0.0f;

    m_textLabel = new QLabel(this);
    m_textLabel->setWordWrap(true);
    m_textLabel->setText(m_topic->getExplanation()->getText(m_currentSlideIndex));

   m_soccerField = new SoccerFieldWidget(this);

    m_nextButton = new QPushButton("Next", this);

    outerLayout->addWidget(m_textLabel);
   outerLayout->addWidget(m_soccerField, 1);
    outerLayout->addWidget(m_nextButton);

    connect(m_nextButton, &QPushButton::clicked, this, &ExplanationScreen::onNextClicked);
   connect(&m_simulationTimer, &QTimer::timeout, this, &ExplanationScreen::onSimulationStep);
   connect(m_soccerField, &SoccerFieldWidget::replayRequested, this, &ExplanationScreen::onReplayRequested);

   loadCurrentExplanationScene();
}

void ExplanationScreen::resetForTopicStart()
{
   m_simulationTimer.stop();
   m_currentSlideIndex = 0;
   m_textLabel->setText(m_topic->getExplanation()->getText(m_currentSlideIndex));
   loadCurrentExplanationScene();
}

void ExplanationScreen::onNextClicked()
{
    m_simulationTimer.stop();
     m_currentSlideIndex++;
     if (m_currentSlideIndex >= m_topic->getExplanation()->getCount())
     {
        emit explanationsFinished(m_topicIndex);
     }
     else
     {
        m_textLabel->setText(m_topic->getExplanation()->getText(m_currentSlideIndex));
      loadCurrentExplanationScene();
     }

}

void ExplanationScreen::loadCurrentExplanationScene()
{
   const QString scenePath = m_topic->getExplanation()->getVisualPath(m_currentSlideIndex);
   if (scenePath.isEmpty()) {
      m_currentSceneBytes.clear();
      m_soccerField->setReplayEnabled(false);
      m_soccerField->refresh();
      return;
   }

   QFile sceneFile(scenePath);
   if (!sceneFile.open(QIODevice::ReadOnly)) {
      qWarning() << "Failed to open explanation scene" << scenePath;
      m_currentSceneBytes.clear();
      m_soccerField->setReplayEnabled(false);
      return;
   }

   m_currentSceneBytes = sceneFile.readAll();

   QString errorMessage;
   if (!m_soccerField->loadSceneFromJson(m_currentSceneBytes, &errorMessage)) {
      qWarning() << "Failed to load explanation scene" << scenePath << errorMessage;
      m_currentSceneBytes.clear();
      m_soccerField->setReplayEnabled(false);
      return;
   }

   m_soccerField->setReplayEnabled(true);
   m_soccerField->setVisible(true);
   startScenePlayback();
}

void ExplanationScreen::startScenePlayback()
{
   m_simulationTimeRemainingSeconds = m_soccerField->sceneSimulationDurationSeconds();
   m_simulationTimer.start(16);
}

void ExplanationScreen::onSimulationStep()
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

void ExplanationScreen::onReplayRequested()
{
   if (m_currentSceneBytes.isEmpty()) {
      return;
   }

   QString errorMessage;
   if (!m_soccerField->loadSceneFromJson(m_currentSceneBytes, &errorMessage)) {
      qWarning() << "Failed to replay explanation scene:" << errorMessage;
      return;
   }

   startScenePlayback();
}
