#include "soccerfield.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>

#include <algorithm>
#include <cctype>

namespace {

constexpr float kBallRadiusFieldWidthRatio = 0.82f / 105.0f;
constexpr float kPlayerRadiusFieldWidthRatio = 0.95f / 105.0f;

void assignError(QString* errorMessage, const QString& message)
{
    if (errorMessage != nullptr) {
        *errorMessage = message;
    }
}

bool readVec2(const QJsonValue& value, b2Vec2* outVec)
{
    if (outVec == nullptr) {
        return false;
    }

    if (value.isArray()) {
        const QJsonArray array = value.toArray();
        if (array.size() != 2 || !array.at(0).isDouble() || !array.at(1).isDouble()) {
            return false;
        }
        outVec->Set(static_cast<float>(array.at(0).toDouble()),
                    static_cast<float>(array.at(1).toDouble()));
        return true;
    }

    if (value.isObject()) {
        const QJsonObject object = value.toObject();
        if (!object.contains("x") || !object.contains("y") ||
            !object.value("x").isDouble() || !object.value("y").isDouble()) {
            return false;
        }
        outVec->Set(static_cast<float>(object.value("x").toDouble()),
                    static_cast<float>(object.value("y").toDouble()));
        return true;
    }

    return false;
}

bool parseTeamId(const QJsonValue& value, TeamId* outTeam)
{
    if (outTeam == nullptr) {
        return false;
    }

    if (value.isDouble()) {
        const int teamValue = value.toInt(-1);
        if (teamValue == 0) {
            *outTeam = TeamId::Attacker;
            return true;
        }
        if (teamValue == 1) {
            *outTeam = TeamId::Defender;
            return true;
        }
        return false;
    }

    if (value.isString()) {
        const QString teamText = value.toString().trimmed().toLower();
        if (teamText == "attacker" || teamText == "home") {
            *outTeam = TeamId::Attacker;
            return true;
        }
        if (teamText == "defender" || teamText == "away") {
            *outTeam = TeamId::Defender;
            return true;
        }
    }

    return false;
}

bool parseBoundaryMode(const QJsonValue& value, BoundaryMode* outBoundaryMode)
{
    if (outBoundaryMode == nullptr) {
        return false;
    }

    if (value.isString()) {
        const QString modeText = value.toString().trimmed().toLower();
        if (modeText == "contained") {
            *outBoundaryMode = BoundaryMode::Contained;
            return true;
        }
        if (modeText == "open") {
            *outBoundaryMode = BoundaryMode::Open;
            return true;
        }
    }

    return false;
}

bool isAllDigits(const QString& text)
{
    if (text.isEmpty()) {
        return false;
    }

    for (const QChar character : text) {
        if (!character.isDigit()) {
            return false;
        }
    }

    return true;
}

bool parsePlayerNumber(const QJsonValue& value, QString* outNumber)
{
    if (outNumber == nullptr) {
        return false;
    }

    if (value.isDouble()) {
        const int numberValue = value.toInt(-1);
        if (numberValue < 0) {
            return false;
        }

        *outNumber = QString::number(numberValue);
        return true;
    }

    if (!value.isString()) {
        return false;
    }

    const QString rawText = value.toString().trimmed();
    if (rawText.compare("g", Qt::CaseInsensitive) == 0) {
        *outNumber = "G";
        return true;
    }

    if (isAllDigits(rawText)) {
        *outNumber = rawText;
        return true;
    }

    return false;
}

}

SoccerFieldModel::SoccerFieldModel(float fieldWidthMeters, float fieldHeightMeters)
    : m_world(b2Vec2(0.0f, 0.0f))
    , m_fieldWidthMeters(fieldWidthMeters)
    , m_fieldHeightMeters(fieldHeightMeters)
    , m_nextPlayerId(1)
    , m_boundaryMode(BoundaryMode::Contained)
    , m_boundaryBody(nullptr)
    , m_ballBody(nullptr)
    , m_ballRadius(defaultBallRadiusMeters())
{
    createFieldBoundary();

    const BodyPhysics ballPhysics = defaultBallPhysics();

    const b2Vec2 center(m_fieldWidthMeters * 0.5f, m_fieldHeightMeters * 0.5f);
    m_ballBody = createDynamicCircle(center, b2Vec2_zero, ballPhysics);
}

float SoccerFieldModel::fieldWidthMeters() const
{
    return m_fieldWidthMeters;
}

float SoccerFieldModel::fieldHeightMeters() const
{
    return m_fieldHeightMeters;
}

int SoccerFieldModel::addPlayer(const PlayerCreateInfo& player)
{
    const int playerId = m_nextPlayerId++;
    const BodyPhysics playerPhysics = defaultPlayerPhysics();
    b2Body* body = createDynamicCircle(player.position, player.velocity, playerPhysics);

    QString playerNumber = player.number.trimmed();
    if (playerNumber.compare("g", Qt::CaseInsensitive) == 0) {
        playerNumber = "G";
    }

    m_players.emplace(playerId, PlayerBody{player.team, playerPhysics.radius, playerNumber, body});
    return playerId;
}

void SoccerFieldModel::removePlayer(int playerId)
{
    const auto playerIt = m_players.find(playerId);
    if (playerIt == m_players.end()) {
        return;
    }

    m_world.DestroyBody(playerIt->second.body);
    m_players.erase(playerIt);
}

void SoccerFieldModel::clearPlayers()
{
    for (const auto& [_, player] : m_players) {
        m_world.DestroyBody(player.body);
    }
    m_players.clear();
}

void SoccerFieldModel::setPlayerVelocity(int playerId, const b2Vec2& velocity)
{
    const auto playerIt = m_players.find(playerId);
    if (playerIt == m_players.end()) {
        return;
    }

    playerIt->second.body->SetLinearVelocity(velocity);
}

void SoccerFieldModel::setPlayerPosition(int playerId, const b2Vec2& position)
{
    const auto playerIt = m_players.find(playerId);
    if (playerIt == m_players.end()) {
        return;
    }

    playerIt->second.body->SetTransform(position, playerIt->second.body->GetAngle());
}

void SoccerFieldModel::applyPlayerForce(int playerId, const b2Vec2& force)
{
    const auto playerIt = m_players.find(playerId);
    if (playerIt == m_players.end()) {
        return;
    }

    playerIt->second.body->ApplyForceToCenter(force, true);
}

void SoccerFieldModel::applyPlayerImpulse(int playerId, const b2Vec2& impulse)
{
    const auto playerIt = m_players.find(playerId);
    if (playerIt == m_players.end()) {
        return;
    }

    playerIt->second.body->ApplyLinearImpulse(impulse, playerIt->second.body->GetWorldCenter(), true);
}

void SoccerFieldModel::setBallPosition(const b2Vec2& position)
{
    if (m_ballBody == nullptr) {
        return;
    }
    m_ballBody->SetTransform(position, m_ballBody->GetAngle());
}

void SoccerFieldModel::setBallVelocity(const b2Vec2& velocity)
{
    if (m_ballBody == nullptr) {
        return;
    }
    m_ballBody->SetLinearVelocity(velocity);
}

void SoccerFieldModel::setBallPhysics(const BodyPhysics& physics)
{
    Q_UNUSED(physics)
}

bool SoccerFieldModel::loadSceneFromJsonFile(const QString& filePath, QString* errorMessage)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        assignError(errorMessage, QStringLiteral("Failed to open scene file: %1").arg(filePath));
        return false;
    }

    return loadSceneFromJson(file.readAll(), errorMessage);
}

bool SoccerFieldModel::loadSceneFromJson(const QByteArray& jsonBytes, QString* errorMessage)
{
    // Parse and validate the root object once, then fail fast with explicit messages.
    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(jsonBytes, &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        assignError(errorMessage, QStringLiteral("Invalid scene JSON: %1").arg(parseError.errorString()));
        return false;
    }

    const QJsonObject root = document.object();

    BoundaryMode sceneBoundaryMode = m_boundaryMode;
    if (root.contains("boundaryMode")) {
        if (!parseBoundaryMode(root.value("boundaryMode"), &sceneBoundaryMode)) {
            assignError(errorMessage, QStringLiteral("Invalid boundaryMode. Use 'contained' or 'open'."));
            return false;
        }
    }

    if (!root.contains("ball") || !root.value("ball").isObject()) {
        assignError(errorMessage, QStringLiteral("Scene must contain a 'ball' object."));
        return false;
    }

    const QJsonObject ballObject = root.value("ball").toObject();
    b2Vec2 ballPosition;
    if (!ballObject.contains("position") || !readVec2(ballObject.value("position"), &ballPosition)) {
        assignError(errorMessage, QStringLiteral("Ball position is missing or invalid."));
        return false;
    }

    b2Vec2 ballVelocity = b2Vec2_zero;
    if (ballObject.contains("velocity") && !readVec2(ballObject.value("velocity"), &ballVelocity)) {
        assignError(errorMessage, QStringLiteral("Ball velocity is invalid."));
        return false;
    }

    std::vector<PlayerCreateInfo> parsedPlayers;
    if (root.contains("players")) {
        if (!root.value("players").isArray()) {
            assignError(errorMessage, QStringLiteral("'players' must be an array."));
            return false;
        }

        const QJsonArray playersArray = root.value("players").toArray();
        parsedPlayers.reserve(playersArray.size());

        for (int index = 0; index < playersArray.size(); ++index) {
            if (!playersArray.at(index).isObject()) {
                assignError(errorMessage, QStringLiteral("Player entry %1 is not an object.").arg(index));
                return false;
            }

            const QJsonObject playerObject = playersArray.at(index).toObject();
            PlayerCreateInfo playerInfo;

            if (!playerObject.contains("position") || !readVec2(playerObject.value("position"), &playerInfo.position)) {
                assignError(errorMessage, QStringLiteral("Player %1 position is missing or invalid.").arg(index));
                return false;
            }

            if (playerObject.contains("velocity") && !readVec2(playerObject.value("velocity"), &playerInfo.velocity)) {
                assignError(errorMessage, QStringLiteral("Player %1 velocity is invalid.").arg(index));
                return false;
            }

            if (playerObject.contains("team") && !parseTeamId(playerObject.value("team"), &playerInfo.team)) {
                assignError(errorMessage, QStringLiteral("Player %1 team is invalid.").arg(index));
                return false;
            }

            if (!playerObject.contains("number") ||
                !parsePlayerNumber(playerObject.value("number"), &playerInfo.number)) {
                assignError(errorMessage, QStringLiteral("Player %1 number is invalid. Use a non-negative integer or 'G'.").arg(index));
                return false;
            }

            parsedPlayers.push_back(playerInfo);
        }
    }

    // Apply scene atomically: clear old state, then rebuild from parsed values.
    clearPlayers();
    setBoundaryMode(sceneBoundaryMode);

    if (m_ballBody != nullptr) {
        m_world.DestroyBody(m_ballBody);
        m_ballBody = nullptr;
    }

    const BodyPhysics ballPhysics = defaultBallPhysics();
    m_ballRadius = ballPhysics.radius;
    m_ballBody = createDynamicCircle(ballPosition, ballVelocity, ballPhysics);
    m_ballBody->SetAngularVelocity(0.0f);
    m_ballBody->SetAwake(true);

    for (const PlayerCreateInfo& player : parsedPlayers) {
        addPlayer(player);
    }

    m_world.ClearForces();

    if (errorMessage != nullptr) {
        errorMessage->clear();
    }
    return true;
}

void SoccerFieldModel::applyBallForce(const b2Vec2& force)
{
    if (m_ballBody == nullptr) {
        return;
    }
    m_ballBody->ApplyForceToCenter(force, true);
}

void SoccerFieldModel::applyBallImpulse(const b2Vec2& impulse)
{
    if (m_ballBody == nullptr) {
        return;
    }
    m_ballBody->ApplyLinearImpulse(impulse, m_ballBody->GetWorldCenter(), true);
}

void SoccerFieldModel::setBoundaryMode(BoundaryMode mode)
{
    if (mode == m_boundaryMode || m_boundaryBody == nullptr) {
        m_boundaryMode = mode;
        return;
    }

    m_boundaryMode = mode;
    m_boundaryBody->SetActive(m_boundaryMode == BoundaryMode::Contained);
}

BoundaryMode SoccerFieldModel::boundaryMode() const
{
    return m_boundaryMode;
}

std::vector<PlayerSnapshot> SoccerFieldModel::players() const
{
    std::vector<PlayerSnapshot> snapshots;
    snapshots.reserve(m_players.size());

    for (const auto& [id, player] : m_players) {
        snapshots.push_back(PlayerSnapshot{
            id,
            player.team,
            player.body->GetPosition(),
            player.body->GetLinearVelocity(),
            player.radius,
            player.number
        });
    }

    std::sort(snapshots.begin(), snapshots.end(), [](const PlayerSnapshot& left, const PlayerSnapshot& right) {
        return left.id < right.id;
    });

    return snapshots;
}

BallSnapshot SoccerFieldModel::ball() const
{
    if (m_ballBody == nullptr) {
        return BallSnapshot{};
    }

    BallSnapshot snapshot;
    snapshot.position = m_ballBody->GetPosition();
    snapshot.velocity = m_ballBody->GetLinearVelocity();
    snapshot.radius = m_ballRadius;
    return snapshot;
}

void SoccerFieldModel::step(float deltaTimeSeconds, int velocityIterations, int positionIterations)
{
    if (deltaTimeSeconds <= 0.0f) {
        return;
    }
    m_world.Step(deltaTimeSeconds, velocityIterations, positionIterations);
}

void SoccerFieldModel::runSimulation(float durationSeconds, float fixedStepSeconds,
                                     int velocityIterations, int positionIterations)
{
    if (durationSeconds <= 0.0f || fixedStepSeconds <= 0.0f) {
        return;
    }

    float remaining = durationSeconds;
    while (remaining > 0.0f) {
        const float stepDt = remaining > fixedStepSeconds ? fixedStepSeconds : remaining;
        step(stepDt, velocityIterations, positionIterations);
        remaining -= stepDt;
    }
}

b2World& SoccerFieldModel::world()
{
    return m_world;
}

const b2World& SoccerFieldModel::world() const
{
    return m_world;
}

b2Body* SoccerFieldModel::createDynamicCircle(const b2Vec2& position, const b2Vec2& velocity, const BodyPhysics& physics)
{
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = position;
    bodyDef.linearVelocity = velocity;
    bodyDef.linearDamping = physics.linearDamping;
    bodyDef.angularDamping = physics.angularDamping;

    b2Body* body = m_world.CreateBody(&bodyDef);

    b2CircleShape circleShape;
    circleShape.m_radius = physics.radius;

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &circleShape;
    fixtureDef.density = physics.density;
    fixtureDef.friction = physics.friction;
    fixtureDef.restitution = physics.restitution;

    body->CreateFixture(&fixtureDef);
    return body;
}

void SoccerFieldModel::createFieldBoundary()
{
    b2BodyDef bodyDef;
    m_boundaryBody = m_world.CreateBody(&bodyDef);

    b2ChainShape perimeter;
    const b2Vec2 vertices[4] = {
        b2Vec2(0.0f, 0.0f),
        b2Vec2(m_fieldWidthMeters, 0.0f),
        b2Vec2(m_fieldWidthMeters, m_fieldHeightMeters),
        b2Vec2(0.0f, m_fieldHeightMeters)
    };
    perimeter.CreateLoop(vertices, 4);

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &perimeter;
    // A slightly bouncy perimeter helps visibly confirm boundary interactions in demos.
    fixtureDef.friction = 0.2f;
    fixtureDef.restitution = 0.6f;

    m_boundaryBody->CreateFixture(&fixtureDef);
}

BodyPhysics SoccerFieldModel::defaultBallPhysics() const
{
    BodyPhysics physics;
    // Ball and player sizes are derived from field width so small/large fields scale consistently.
    physics.radius = defaultBallRadiusMeters();
    physics.density = 0.6f;
    physics.friction = 0.2f;
    physics.restitution = 0.55f;
    physics.linearDamping = 0.8f;
    physics.angularDamping = 1.2f;
    return physics;
}

BodyPhysics SoccerFieldModel::defaultPlayerPhysics() const
{
    BodyPhysics physics;
    physics.radius = defaultPlayerRadiusMeters();
    // High damping keeps players effectively stationary unless actively driven.
    physics.density = 85.0f;
    physics.friction = 0.9f;
    physics.restitution = 0.0f;
    physics.linearDamping = 12.0f;
    physics.angularDamping = 12.0f;
    return physics;
}

float SoccerFieldModel::defaultBallRadiusMeters() const
{
    return m_fieldWidthMeters * kBallRadiusFieldWidthRatio;
}

float SoccerFieldModel::defaultPlayerRadiusMeters() const
{
    return m_fieldWidthMeters * kPlayerRadiusFieldWidthRatio;
}