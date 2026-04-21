/*
    @Date: 04/20/2026
    @Description: The view class for displaying explanation content. Renders explanation
                   slides with optional visual scenes and manages navigation between slides.
                   Emits signals when explanations are finished.
 */

#ifndef EXPLANATIONSCREEN_H
#define EXPLANATIONSCREEN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QFrame>
#include "../model/topic.h"
#include "../../SoccerFieldLib/soccerfieldwidget.h"

class ExplanationScreen : public QWidget
{
    Q_OBJECT

public:
    /// \brief Constructs the explanation screen for a specific topic.
    /// \param topic - pointer to the topic containing explanation content
    /// \param topicIndex - index of the topic being displayed
    /// \param parent - parent widget
    explicit ExplanationScreen(Topic* topic, int topicIndex, QWidget *parent = nullptr);

    /// \brief Resets state so the topic can be replayed from the first slide.
    void resetForTopicStart();

signals:
    /// \brief Emitted after the final explanation slide.
    void explanationsFinished(int topicIndex);
    /// \brief Emitted when user taps Back.
    void backRequested();

private slots:
    /// \brief Moves to the next explanation slide.
    void onNextClicked();
    /// \brief Advances simulation for the currently loaded explanation scene.
    void onSimulationStep();
    /// \brief Replays the current explanation visual scene from initial state.
    void onReplayRequested();

private:
    /// \brief Pointer to the topic being displayed.
    Topic* topic;

    /// \brief Index of the topic in its parent module.
    int topicIndex;

    /// \brief Index of the current explanation slide being shown.
    int currentSlideIndex;

    /// \brief Label widget displaying explanation text.
    QLabel* textLabel;

    /// \brief Progress label showing current explanation slide.
    QLabel* progressLabel;

    /// \brief Widget for displaying soccer field visual scenes.
    SoccerFieldWidget* soccerField;

    /// \brief Card containing the soccer field so its size stays stable.
    QFrame* fieldCard;

    /// \brief Separate footer card containing the advance action.
    QFrame* actionCard;

    /// \brief Button for advancing to the next slide.
    QPushButton* nextButton;

    /// \brief Timer controlling scene simulation playback.
    QTimer simulationTimer;

    /// \brief Remaining time budget for current scene simulation in seconds.
    float simulationTimeRemainingSeconds;

    /// \brief Raw JSON bytes for the currently loaded scene (for replay reset).
    QByteArray currentSceneBytes;

    /// \brief Loads the explanation scene referenced by the current slide.
    void loadCurrentExplanationScene();
    /// \brief Starts timer-driven playback for the loaded scene.
    void startScenePlayback();
    /// \brief Refreshes slide text/progress labels for the current index.
    void updateSlideContent();
};

#endif // EXPLANATIONSCREEN_H
