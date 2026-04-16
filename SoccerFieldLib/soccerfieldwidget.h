#ifndef SOCCERFIELDWIDGET_H
#define SOCCERFIELDWIDGET_H

#include <QWidget>
#include <QRectF>
#include <QPixmap>

#include <QTimer>

#include <memory>

class QPushButton;
class QJsonObject;

#include "soccerfield.h"

/// \brief Defines how the field is oriented when rendered.
enum class FieldOrientation
{
    /// \brief Field width is shown along the horizontal axis.
    Horizontal,
    /// \brief Field is rotated for vertical presentation.
    Vertical
};

/// \brief QWidget renderer for SoccerFieldModel snapshots.
class SOCCERFIELDLIB_EXPORT SoccerFieldWidget : public QWidget
{
    Q_OBJECT

public:
    /// \brief Creates the field widget and replay control.
    explicit SoccerFieldWidget(QWidget *parent = nullptr);

    /// \brief Sets the model to render.
    void setModel(SoccerFieldModel* model);
    /// \brief Returns the currently attached model.
    SoccerFieldModel* model() const;

    /// \brief Sets rendering orientation.
    void setOrientation(FieldOrientation orientation);
    /// \brief Returns current rendering orientation.
    FieldOrientation orientation() const;

    /// \brief Sets visible focus region in normalized field coordinates.
    void setFocusRegionNormalized(const QRectF& normalizedRegion);
    /// \brief Returns visible focus region in normalized coordinates.
    QRectF focusRegionNormalized() const;
    /// \brief Loads a scene directly from a scenario JSON object.
    bool loadSceneFromJsonObject(const QJsonObject& sceneObject, QString* errorMessage = nullptr);
    /// \brief Loads a scene directly from raw scenario JSON bytes.
    bool loadSceneFromJson(const QByteArray& jsonBytes, QString* errorMessage = nullptr);
    /// \brief Returns the last parsed simulation duration from loaded scene metadata.
    float sceneSimulationDurationSeconds() const;
    /// \brief Enables or disables the replay button.
    void setReplayEnabled(bool enabled);

signals:
    /// \brief Emitted when the replay button is pressed.
    void replayRequested();

public slots:
    /// \brief Requests a repaint of the current simulation frame.
    void refresh();

protected:
    /// \brief Paints the field background and dynamic entities.
    void paintEvent(QPaintEvent *event) override;
    /// \brief Repositions replay button after resize.
    void resizeEvent(QResizeEvent* event) override;

private:
    /// \brief Creates an internal model if no external model is attached.
    void ensureModel();
    /// \brief Clamps an input region into a valid normalized rectangle.
    QRectF clampedNormalizedRegion(const QRectF& normalizedRegion) const;
    /// \brief Returns full oriented field rectangle in meters.
    QRectF orientedFieldRect(float fieldWidth, float fieldHeight) const;


    /// \brief Converts world coordinates to oriented coordinates.
    QPointF toOrientedPoint(const b2Vec2& worldPoint, float fieldWidth) const;
    /// \brief Ensures cached static field background is up to date.
    void ensureFieldBackground(float fieldWidth, float fieldHeight);
    /// \brief Rebuilds cached static field markings pixmap.
    void rebuildFieldBackground(float fieldWidth, float fieldHeight);
    /// \brief Re-applies replay button enabled state using host + lock constraints.
    void applyReplayButtonEnabledState();
    /// \brief Locks replay button for the loaded scene duration.
    void lockReplayUntilSceneCompletes();

    /// \brief Model used as the render data source.
    SoccerFieldModel* m_model;
    /// \brief Optional internally-owned model used for plug-and-play loading.
    std::unique_ptr<SoccerFieldModel> m_ownedModel;
    /// \brief Current rendering orientation mode.
    FieldOrientation m_orientation;
    /// \brief Visible region of the field in normalized coordinates.
    QRectF m_focusRegionNormalized;
    /// \brief Cached static field background image.
    QPixmap m_fieldBackground;
    /// \brief Background cache density in pixels per meter.
    float m_backgroundPixelsPerMeter;
    /// \brief Cached field width used to validate background cache.
    float m_cachedFieldWidth;
    /// \brief Cached field height used to validate background cache.
    float m_cachedFieldHeight;
    /// \brief Cached orientation used to validate background cache.
    FieldOrientation m_cachedOrientation;
    /// \brief Last parsed simulation duration from scene metadata.
    float m_sceneSimulationDurationSeconds;
    /// \brief Host-controlled replay enable preference.
    bool m_hostReplayEnabled;
    /// \brief Temporary replay lock active while scenario is expected to be running.
    bool m_replayLocked;
    /// \brief Timer used to release replay lock after scenario duration.
    QTimer* m_replayUnlockTimer;
    /// \brief Overlay replay button anchored to top-right.
    QPushButton* m_replayButton;
};

#endif