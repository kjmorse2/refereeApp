#ifndef SOCCERFIELD_H
#define SOCCERFIELD_H

#include "SoccerFieldLib_global.h"

#include <QByteArray>
#include <QString>
#include <unordered_map>
#include <vector>
#include <Box2D/Box2D.h>

enum class TeamId
{
    Home = 0,
    Away = 1
};

enum class BoundaryMode
{
    Contained,
    Open
};

struct BodyPhysics
{
    float radius = 0.8f;
    float density = 1.0f;
    float friction = 0.5f;
    float restitution = 0.2f;
    float linearDamping = 3.0f;
    float angularDamping = 6.0f;
};

struct PlayerSnapshot
{
    int id = -1;
    TeamId team = TeamId::Home;
    b2Vec2 position = b2Vec2_zero;
    b2Vec2 velocity = b2Vec2_zero;
    float radius = 0.8f;
};

struct BallSnapshot
{
    b2Vec2 position = b2Vec2_zero;
    b2Vec2 velocity = b2Vec2_zero;
    float radius = 0.22f;
};

struct PlayerCreateInfo
{
    TeamId team = TeamId::Home;
    b2Vec2 position = b2Vec2_zero;
    b2Vec2 velocity = b2Vec2_zero;
    BodyPhysics physics;
};

class SOCCERFIELDLIB_EXPORT SoccerFieldModel
{
public:
    SoccerFieldModel(float fieldWidthMeters = 105.0f, float fieldHeightMeters = 68.0f);
    ~SoccerFieldModel() = default;

    SoccerFieldModel(const SoccerFieldModel&) = delete;
    SoccerFieldModel& operator=(const SoccerFieldModel&) = delete;
    SoccerFieldModel(SoccerFieldModel&&) = delete;
    SoccerFieldModel& operator=(SoccerFieldModel&&) = delete;

    float fieldWidthMeters() const;
    float fieldHeightMeters() const;

    int addPlayer(const PlayerCreateInfo& player);
    void removePlayer(int playerId);
    void clearPlayers();
    void setPlayerVelocity(int playerId, const b2Vec2& velocity);
    void setPlayerPosition(int playerId, const b2Vec2& position);
    void applyPlayerForce(int playerId, const b2Vec2& force);
    void applyPlayerImpulse(int playerId, const b2Vec2& impulse);

    void setBallPosition(const b2Vec2& position);
    void setBallVelocity(const b2Vec2& velocity);
    void setBallPhysics(const BodyPhysics& physics);
    void applyBallForce(const b2Vec2& force);
    void applyBallImpulse(const b2Vec2& impulse);

    bool loadSceneFromJsonFile(const QString& filePath, QString* errorMessage = nullptr);
    bool loadSceneFromJson(const QByteArray& jsonBytes, QString* errorMessage = nullptr);

    void setBoundaryMode(BoundaryMode mode);
    BoundaryMode boundaryMode() const;

    bool isPointOutOfBounds(const b2Vec2& point) const;
    bool isBallOutOfBounds() const;
    bool didBallTouchPlayer() const;
    void resetBallTouchPlayerFlag();

    std::vector<PlayerSnapshot> players() const;
    BallSnapshot ball() const;

    void step(float deltaTimeSeconds, int velocityIterations = 8, int positionIterations = 3);
    void runSimulation(float durationSeconds, float fixedStepSeconds = 1.0f / 60.0f,
                       int velocityIterations = 8, int positionIterations = 3);

    b2World& world();
    const b2World& world() const;

private:
    struct PlayerBody
    {
        TeamId team;
        float radius;
        b2Body* body;
    };

    b2Body* createDynamicCircle(const b2Vec2& position, const b2Vec2& velocity, const BodyPhysics& physics);
    void createFieldBoundary();
    void updateBallTouchPlayerFlag();
    bool isPlayerBody(const b2Body* body) const;
    BodyPhysics defaultBallPhysics() const;
    BodyPhysics defaultPlayerPhysics() const;
    float defaultBallRadiusMeters() const;
    float defaultPlayerRadiusMeters() const;

    b2World m_world;
    float m_fieldWidthMeters;
    float m_fieldHeightMeters;

    int m_nextPlayerId;
    std::unordered_map<int, PlayerBody> m_players;
    BoundaryMode m_boundaryMode;

    b2Body* m_boundaryBody;
    b2Body* m_ballBody;
    float m_ballRadius;
    bool m_ballTouchedPlayer;
};

#endif