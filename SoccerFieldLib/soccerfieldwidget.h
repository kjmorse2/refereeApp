#ifndef SOCCERFIELDWIDGET_H
#define SOCCERFIELDWIDGET_H

#include <QWidget>
#include <QRectF>
#include <QPixmap>

class QPushButton;
class QMouseEvent;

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
    /// \brief Creates the field widget and internal replay control.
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
    /// \brief Enables or disables the replay button.
    void setReplayEnabled(bool enabled);
        /// \brief Enables direct on-canvas editing of positions and velocities.
        void setInteractiveEditingEnabled(bool enabled);
        /// \brief Returns whether direct on-canvas editing is enabled.
        bool interactiveEditingEnabled() const;

signals:
    /// \brief Emitted when the replay button is clicked.
    void replayRequested();

public slots:
    /// \brief Requests a repaint of the current simulation frame.
    void refresh();

protected:
    /// \brief Paints the field background and dynamic entities.
    void paintEvent(QPaintEvent *event) override;
    /// \brief Repositions replay button after resize.
    void resizeEvent(QResizeEvent* event) override;
        /// \brief Starts interactive dragging when an editable handle is clicked.
        void mousePressEvent(QMouseEvent* event) override;
        /// \brief Updates active drag target while the pointer moves.
        void mouseMoveEvent(QMouseEvent* event) override;
        /// \brief Ends active interactive drag operation.
        void mouseReleaseEvent(QMouseEvent* event) override;

private:
    /// \brief Clamps an input region into a valid normalized rectangle.
    QRectF clampedNormalizedRegion(const QRectF& normalizedRegion) const;
    /// \brief Returns full oriented field rectangle in meters.
    QRectF orientedFieldRect(float fieldWidth, float fieldHeight) const;
        /// \brief Captures geometry used for world/screen coordinate transforms.
        struct ViewTransform
        {
            QRectF fieldRect;
            QRectF focusedOrientedRect;
            float fieldWidth = 0.0f;
            float fieldHeight = 0.0f;
            bool valid = false;
        };

        /// \brief Active draggable target type in editor mode.
        enum class DragTarget
        {
            None,
            BallPosition,
            BallVelocity,
            PlayerPosition,
            PlayerVelocity
        };

    /// \brief Converts world coordinates to oriented coordinates.
    QPointF toOrientedPoint(const b2Vec2& worldPoint, float fieldWidth) const;
        /// \brief Converts oriented coordinates to world coordinates.
        b2Vec2 orientedToWorldPoint(const QPointF& orientedPoint, float fieldWidth) const;
        /// \brief Builds screen/world transform info for current render state.
        ViewTransform computeViewTransform() const;
        /// \brief Projects world coordinates into widget pixel coordinates.
        QPointF worldToScreenPoint(const b2Vec2& worldPoint, const ViewTransform& transform) const;
        /// \brief Projects widget pixel coordinates into world coordinates.
        b2Vec2 screenToWorldPoint(const QPointF& screenPoint, const ViewTransform& transform) const;
        /// \brief Converts meter distances to pixels for current transform.
        float metersToPixels(float meters, const ViewTransform& transform) const;
        /// \brief Draws velocity arrows and drag handles for editor mode.
        void drawVelocityOverlays(QPainter& painter, const ViewTransform& transform);
        /// \brief Picks the editable drag target under the cursor.
        void beginDragAt(const QPointF& screenPoint, const ViewTransform& transform);
        /// \brief Applies drag motion to currently active target.
        void updateDragAt(const QPointF& screenPoint, const ViewTransform& transform);
        /// \brief Returns velocity-handle point for an entity in world-space.
        b2Vec2 velocityHandleWorldPoint(const b2Vec2& position, const b2Vec2& velocity) const;
    /// \brief Ensures cached static field background is up to date.
    void ensureFieldBackground(float fieldWidth, float fieldHeight);
    /// \brief Rebuilds cached static field markings pixmap.
    void rebuildFieldBackground(float fieldWidth, float fieldHeight);

    /// \brief Model used as the render data source.
    SoccerFieldModel* m_model;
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
    /// \brief Overlay replay button anchored to top-right.
    QPushButton* m_replayButton;
        /// \brief Enables drag-based editing of entities on the canvas.
        bool m_interactiveEditingEnabled;
        /// \brief Current active drag target while mouse is pressed.
        DragTarget m_activeDragTarget;
        /// \brief Player id used when dragging a specific player target.
        int m_activePlayerId;
        /// \brief Scale factor converting velocity to arrow length in world units.
        float m_velocityHandleSeconds;
};

#endif