#include "soccerfieldwidget.h"

#include <QColor>
#include <QImage>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QJsonValue>
#include <QPainter>
#include <QPaintEvent>
#include <QPushButton>
#include <QRectF>
#include <QResizeEvent>
#include <QTransform>

namespace {

struct SceneViewConfig
{
    FieldOrientation orientation = FieldOrientation::Horizontal;
    QRectF focusRegionNormalized = QRectF(0.0, 0.0, 1.0, 1.0);
    float simulationDurationSeconds = 5.0f;
};

bool parseOrientation(const QJsonValue& value, FieldOrientation* outOrientation)
{
    if (outOrientation == nullptr || !value.isString()) {
        return false;
    }

    const QString orientationText = value.toString().trimmed().toLower();
    if (orientationText == "horizontal") {
        *outOrientation = FieldOrientation::Horizontal;
        return true;
    }
    if (orientationText == "vertical") {
        *outOrientation = FieldOrientation::Vertical;
        return true;
    }
    return false;
}

bool readNormalizedRect(const QJsonValue& value, QRectF* outRect)
{
    if (outRect == nullptr || !value.isObject()) {
        return false;
    }

    const QJsonObject object = value.toObject();
    if (!object.contains("x") || !object.contains("y") ||
        !object.contains("width") || !object.contains("height")) {
        return false;
    }

    const QJsonValue x = object.value("x");
    const QJsonValue y = object.value("y");
    const QJsonValue width = object.value("width");
    const QJsonValue height = object.value("height");
    if (!x.isDouble() || !y.isDouble() || !width.isDouble() || !height.isDouble()) {
        return false;
    }

    *outRect = QRectF(x.toDouble(), y.toDouble(), width.toDouble(), height.toDouble());
    return true;
}

bool parseSceneViewConfig(const QJsonObject& root, SceneViewConfig* outConfig, QString* errorMessage)
{
    if (outConfig == nullptr) {
        return false;
    }

    if (root.contains("view")) {
        if (!root.value("view").isObject()) {
            if (errorMessage != nullptr) {
                *errorMessage = "Invalid 'view' object in scene JSON.";
            }
            return false;
        }

        const QJsonObject viewObject = root.value("view").toObject();
        if (viewObject.contains("orientation") &&
            !parseOrientation(viewObject.value("orientation"), &outConfig->orientation)) {
            if (errorMessage != nullptr) {
                *errorMessage = "Invalid view.orientation. Use 'horizontal' or 'vertical'.";
            }
            return false;
        }

        if (viewObject.contains("focusRegionNormalized") &&
            !readNormalizedRect(viewObject.value("focusRegionNormalized"), &outConfig->focusRegionNormalized)) {
            if (errorMessage != nullptr) {
                *errorMessage = "Invalid view.focusRegionNormalized. Use object with x, y, width, height.";
            }
            return false;
        }
    }

    if (root.contains("simulationDurationSeconds")) {
        const QJsonValue durationValue = root.value("simulationDurationSeconds");
        if (!durationValue.isDouble() || durationValue.toDouble() <= 0.0) {
            if (errorMessage != nullptr) {
                *errorMessage = "Invalid simulationDurationSeconds. Use a positive number.";
            }
            return false;
        }
        outConfig->simulationDurationSeconds = static_cast<float>(durationValue.toDouble());
    }

    return true;
}

}

SoccerFieldWidget::SoccerFieldWidget(QWidget *parent)
    : QWidget{parent}
    , m_model(nullptr)
    , m_ownedModel(nullptr)
    , m_orientation(FieldOrientation::Horizontal)
    , m_focusRegionNormalized(0.0, 0.0, 1.0, 1.0)
    , m_backgroundPixelsPerMeter(20.0f)
    , m_cachedFieldWidth(-1.0f)
    , m_cachedFieldHeight(-1.0f)
    , m_cachedOrientation(FieldOrientation::Horizontal)
    , m_sceneSimulationDurationSeconds(5.0f)
    , m_hostReplayEnabled(false)
    , m_replayLocked(false)
    , m_replayUnlockTimer(new QTimer(this))
    , m_replayButton(new QPushButton("Replay", this))
{
    m_replayUnlockTimer->setSingleShot(true);
    connect(m_replayUnlockTimer, &QTimer::timeout, this, [this]() {
        m_replayLocked = false;
        applyReplayButtonEnabledState();
    });

    m_replayButton->setMinimumHeight(38);
    applyReplayButtonEnabledState();
    connect(m_replayButton, &QPushButton::clicked, this, &SoccerFieldWidget::replayRequested);
}

void SoccerFieldWidget::setModel(SoccerFieldModel* model)
{
    m_ownedModel.reset();
    m_model = model;
    update();
}

SoccerFieldModel* SoccerFieldWidget::model() const
{
    return m_model;
}

void SoccerFieldWidget::setOrientation(FieldOrientation orientation)
{
    if (m_orientation == orientation) {
        return;
    }
    m_orientation = orientation;
    update();
}

FieldOrientation SoccerFieldWidget::orientation() const
{
    return m_orientation;
}

void SoccerFieldWidget::setFocusRegionNormalized(const QRectF& normalizedRegion)
{
    m_focusRegionNormalized = clampedNormalizedRegion(normalizedRegion);
    update();
}

QRectF SoccerFieldWidget::focusRegionNormalized() const
{
    return m_focusRegionNormalized;
}

bool SoccerFieldWidget::loadSceneFromJsonObject(const QJsonObject& sceneObject, QString* errorMessage)
{
    ensureModel();

    SceneViewConfig viewConfig;
    QString viewError;
    if (!parseSceneViewConfig(sceneObject, &viewConfig, &viewError)) {
        if (errorMessage != nullptr) {
            *errorMessage = viewError;
        }
        return false;
    }

    QString modelError;
    const QByteArray jsonBytes = QJsonDocument(sceneObject).toJson(QJsonDocument::Compact);
    if (!m_model->loadSceneFromJson(jsonBytes, &modelError)) {
        if (errorMessage != nullptr) {
            *errorMessage = modelError;
        }
        return false;
    }

    m_sceneSimulationDurationSeconds = viewConfig.simulationDurationSeconds;
    setOrientation(viewConfig.orientation);
    setFocusRegionNormalized(viewConfig.focusRegionNormalized);
    lockReplayUntilSceneCompletes();
    refresh();
    return true;
}

bool SoccerFieldWidget::loadSceneFromJson(const QByteArray& jsonBytes, QString* errorMessage)
{
    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(jsonBytes, &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        if (errorMessage != nullptr) {
            *errorMessage = QString("invalid JSON (%1)").arg(parseError.errorString());
        }
        return false;
    }

    return loadSceneFromJsonObject(document.object(), errorMessage);
}

float SoccerFieldWidget::sceneSimulationDurationSeconds() const
{
    return m_sceneSimulationDurationSeconds;
}

void SoccerFieldWidget::setReplayEnabled(bool enabled)
{
    m_hostReplayEnabled = enabled;
    applyReplayButtonEnabledState();
}

void SoccerFieldWidget::refresh()
{
    update();
}

void SoccerFieldWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    painter.fillRect(rect(), QColor(22, 93, 42));

    if (m_model == nullptr) {
        painter.setPen(Qt::white);
        painter.drawText(rect(), Qt::AlignCenter, "No field model connected");
        this->setVisible(false);
        return;
    }

    const float fieldWidth = m_model->fieldWidthMeters();
    const float fieldHeight = m_model->fieldHeightMeters();
    if (fieldWidth <= 0.0f || fieldHeight <= 0.0f) {
        return;
    }

    ensureFieldBackground(fieldWidth, fieldHeight);

    const QRectF fullOrientedRect = orientedFieldRect(fieldWidth, fieldHeight);

    QRectF focusedWorldRect(
        m_focusRegionNormalized.left() * fieldWidth,
        m_focusRegionNormalized.top() * fieldHeight,
        m_focusRegionNormalized.width() * fieldWidth,
        m_focusRegionNormalized.height() * fieldHeight);

    QRectF focusedOrientedRect;
    if (m_orientation == FieldOrientation::Horizontal) {
        focusedOrientedRect = focusedWorldRect;
    } else {
        // Convert world-space focus rectangle into the rotated oriented-space view.
        focusedOrientedRect = QRectF(
            focusedWorldRect.top(),
            fieldWidth - (focusedWorldRect.left() + focusedWorldRect.width()),
            focusedWorldRect.height(),
            focusedWorldRect.width());
    }

    constexpr int margin = 20;
    const QRectF available = rect().adjusted(margin, margin, -margin, -margin);
    const float fieldAspect = static_cast<float>(focusedOrientedRect.width() / focusedOrientedRect.height());
    const float availableAspect = static_cast<float>(available.width() / available.height());

    QRectF fieldRect = available;
    if (availableAspect > fieldAspect) {
        const float adjustedWidth = available.height() * fieldAspect;
        const float xOffset = (available.width() - adjustedWidth) * 0.5f;
        fieldRect = QRectF(available.left() + xOffset, available.top(), adjustedWidth, available.height());
    } else {
        const float adjustedHeight = available.width() / fieldAspect;
        const float yOffset = (available.height() - adjustedHeight) * 0.5f;
        fieldRect = QRectF(available.left(), available.top() + yOffset, available.width(), adjustedHeight);
    }

    const auto mapToScreen = [&](const b2Vec2& worldPoint) {
        // Project world coordinates into oriented coordinates, then normalize inside focus rect.
        const QPointF orientedPoint = toOrientedPoint(worldPoint, fieldWidth);
        const float xNormalized = (orientedPoint.x() - focusedOrientedRect.left()) / focusedOrientedRect.width();
        const float yNormalized = (orientedPoint.y() - focusedOrientedRect.top()) / focusedOrientedRect.height();
        const float x = fieldRect.left() + xNormalized * fieldRect.width();
        const float y = fieldRect.top() + yNormalized * fieldRect.height();
        return QPointF(x, y);
    };

    const auto metersToPixels = [&](float meters) {
        const float xScale = fieldRect.width() / focusedOrientedRect.width();
        const float yScale = fieldRect.height() / focusedOrientedRect.height();
        const float scale = qMin(xScale, yScale);
        return meters * scale;
    };

    const QRectF sourceRectPixels(
        (focusedOrientedRect.left() - fullOrientedRect.left()) * m_backgroundPixelsPerMeter,
        (focusedOrientedRect.top() - fullOrientedRect.top()) * m_backgroundPixelsPerMeter,
        focusedOrientedRect.width() * m_backgroundPixelsPerMeter,
        focusedOrientedRect.height() * m_backgroundPixelsPerMeter);

    // Draw only the focused portion of the pre-rendered static field background.
    painter.drawPixmap(fieldRect, m_fieldBackground, sourceRectPixels);

    for (const PlayerSnapshot& player : m_model->players()) {
        const QPointF position = mapToScreen(player.position);
        const float radius = metersToPixels(player.radius);

        const QColor fillColor = (player.team == TeamId::Attacker)
            ? QColor(220, 65, 65)
            : QColor(45, 105, 255);

        painter.setBrush(fillColor);
        painter.setPen(QPen(Qt::black, 1));
        painter.drawEllipse(position, radius, radius);

        QFont labelFont = painter.font();
        labelFont.setBold(true);
        labelFont.setPointSizeF(qMax(8.0, radius * 0.8));
        painter.setFont(labelFont);

        const QRectF labelRect(
            position.x() - radius,
            position.y() - radius,
            radius * 2.0,
            radius * 2.0);

        painter.setPen(QPen(Qt::black, 2));
        painter.drawText(labelRect.translated(1.0, 1.0), Qt::AlignCenter, player.number);
        painter.setPen(Qt::white);
        painter.drawText(labelRect, Qt::AlignCenter, player.number);
    }

    const BallSnapshot ball = m_model->ball();
    const QPointF ballPosition = mapToScreen(ball.position);
    const float ballRadius = metersToPixels(ball.radius);

    painter.setBrush(QColor(245, 245, 245));
    painter.setPen(QPen(Qt::black, 1));
    painter.drawEllipse(ballPosition, ballRadius, ballRadius);

}

void SoccerFieldWidget::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);

    constexpr int margin = 14;
    const QSize buttonSize = m_replayButton->sizeHint().expandedTo(QSize(120, 38));
    m_replayButton->resize(buttonSize);
    const int x = width() - m_replayButton->width() - margin;
    const int y = margin;
    m_replayButton->move(qMax(0, x), qMax(0, y));
}

void SoccerFieldWidget::ensureModel()
{
    if (m_model != nullptr) {
        return;
    }

    m_ownedModel = std::make_unique<SoccerFieldModel>(105.0f, 68.0f);
    m_model = m_ownedModel.get();
}

QRectF SoccerFieldWidget::orientedFieldRect(float fieldWidth, float fieldHeight) const
{
    if (m_orientation == FieldOrientation::Horizontal) {
        return QRectF(0.0, 0.0, fieldWidth, fieldHeight);
    }
    return QRectF(0.0, 0.0, fieldHeight, fieldWidth);
}

QPointF SoccerFieldWidget::toOrientedPoint(const b2Vec2& worldPoint, float fieldWidth) const
{
    if (m_orientation == FieldOrientation::Horizontal) {
        return QPointF(worldPoint.x, worldPoint.y);
    }
    return QPointF(worldPoint.y, fieldWidth - worldPoint.x);
}

void SoccerFieldWidget::ensureFieldBackground(float fieldWidth, float fieldHeight)
{
    if (!m_fieldBackground.isNull() &&
        m_cachedFieldWidth == fieldWidth &&
        m_cachedFieldHeight == fieldHeight &&
        m_cachedOrientation == m_orientation) {
        // Reuse cached background while dimensions and orientation are unchanged.
        return;
    }

    rebuildFieldBackground(fieldWidth, fieldHeight);
}

void SoccerFieldWidget::rebuildFieldBackground(float fieldWidth, float fieldHeight)
{
    const QRectF fullOrientedRect = orientedFieldRect(fieldWidth, fieldHeight);
    const int widthPx = qMax(1, qRound(fullOrientedRect.width() * m_backgroundPixelsPerMeter));
    const int heightPx = qMax(1, qRound(fullOrientedRect.height() * m_backgroundPixelsPerMeter));

    QImage fieldImage(":/images/field.jpg");
    if (fieldImage.isNull()) {
        m_fieldBackground = QPixmap(widthPx, heightPx);
        m_fieldBackground.fill(QColor(37, 125, 56));
        m_cachedFieldWidth = fieldWidth;
        m_cachedFieldHeight = fieldHeight;
        m_cachedOrientation = m_orientation;
        return;
    }

    if (m_orientation == FieldOrientation::Vertical) {
        QTransform rotation;
        rotation.rotate(-90.0);
        fieldImage = fieldImage.transformed(rotation, Qt::SmoothTransformation);
    }

    m_fieldBackground = QPixmap::fromImage(
        fieldImage.scaled(widthPx, heightPx, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));

    m_cachedFieldWidth = fieldWidth;
    m_cachedFieldHeight = fieldHeight;
    m_cachedOrientation = m_orientation;
}

QRectF SoccerFieldWidget::clampedNormalizedRegion(const QRectF& normalizedRegion) const
{
    if (!normalizedRegion.isValid() || normalizedRegion.width() <= 0.0 || normalizedRegion.height() <= 0.0) {
        return QRectF(0.0, 0.0, 1.0, 1.0);
    }

    const qreal minX = qMax<qreal>(0.0, normalizedRegion.left());
    const qreal minY = qMax<qreal>(0.0, normalizedRegion.top());
    const qreal maxX = qMin<qreal>(1.0, normalizedRegion.right());
    const qreal maxY = qMin<qreal>(1.0, normalizedRegion.bottom());

    if (maxX <= minX || maxY <= minY) {
        return QRectF(0.0, 0.0, 1.0, 1.0);
    }

    return QRectF(QPointF(minX, minY), QPointF(maxX, maxY));
}

void SoccerFieldWidget::applyReplayButtonEnabledState()
{
    const bool enabled = m_hostReplayEnabled && !m_replayLocked;
    m_replayButton->setEnabled(enabled);
}

void SoccerFieldWidget::lockReplayUntilSceneCompletes()
{
    m_replayLocked = true;
    applyReplayButtonEnabledState();

    const int durationMs = qMax(0, qRound(m_sceneSimulationDurationSeconds * 1000.0f));
    if (durationMs == 0) {
        m_replayLocked = false;
        applyReplayButtonEnabledState();
        return;
    }

    m_replayUnlockTimer->start(durationMs);
}
