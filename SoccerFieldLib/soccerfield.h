#ifndef SOCCERFIELD_H
#define SOCCERFIELD_H

#include "SoccerFieldLib_global.h"

#include <QByteArray>
#include <QString>
#include <unordered_map>
#include <vector>
#include <Box2D/Box2D.h>

/// \brief Identifies which team a player belongs to.
enum class TeamId
{
    /// \brief Home team.
    Home = 0,
    /// \brief Away team.
    Away = 1
};

/// \brief Configures how the field boundary behaves.
enum class BoundaryMode
{
    /// \brief Ball and players collide with the field perimeter.
    Contained,
    /// \brief Ball and players can leave the field area.
    Open
};

/// \brief Physics parameters for a circular body in the simulation.
struct BodyPhysics
{
    /// \brief Circle radius in meters.
    float radius = 0.8f;
    /// \brief Fixture density used for mass calculation.
    float density = 1.0f;
    /// \brief Surface friction coefficient.
    float friction = 0.5f;
    /// \brief Bounciness coefficient.
    float restitution = 0.2f;
    /// \brief Linear damping applied every physics step.
    float linearDamping = 3.0f;
    /// \brief Angular damping applied every physics step.
    float angularDamping = 6.0f;
};

/// \brief Read-only player state returned by the model.
struct PlayerSnapshot
{
    /// \brief Stable player identifier assigned by the model.
    int id = -1;
    /// \brief Team assignment.
    TeamId team = TeamId::Home;
    /// \brief Current world position in meters.
    b2Vec2 position = b2Vec2_zero;
    /// \brief Current linear velocity in meters per second.
    b2Vec2 velocity = b2Vec2_zero;
    /// \brief Render and collision radius in meters.
    float radius = 0.8f;
};

/// \brief Read-only ball state returned by the model.
struct BallSnapshot
{
    /// \brief Current world position in meters.
    b2Vec2 position = b2Vec2_zero;
    /// \brief Current linear velocity in meters per second.
    b2Vec2 velocity = b2Vec2_zero;
    /// \brief Ball radius in meters.
    float radius = 0.22f;
};

/// \brief Input data used when creating a new player body.
struct PlayerCreateInfo
{
    /// \brief Team assignment.
    TeamId team = TeamId::Home;
    /// \brief Initial world position in meters.
    b2Vec2 position = b2Vec2_zero;
    /// \brief Initial linear velocity in meters per second.
    b2Vec2 velocity = b2Vec2_zero;
    /// \brief Optional physics values for player creation.
    BodyPhysics physics;
};

/// \brief Owns soccer-field physics state and simulation controls.
class SOCCERFIELDLIB_EXPORT SoccerFieldModel
{
public:
    /// \brief Constructs a model for a field with the given dimensions.
    SoccerFieldModel(float fieldWidthMeters = 105.0f, float fieldHeightMeters = 68.0f);
    /// \brief Destroys the model and all Box2D bodies it owns.
    ~SoccerFieldModel() = default;

    /// \brief Deleted copy constructor to enforce unique world ownership.
    SoccerFieldModel(const SoccerFieldModel&) = delete;
    /// \brief Deleted copy assignment to enforce unique world ownership.
    SoccerFieldModel& operator=(const SoccerFieldModel&) = delete;
    /// \brief Deleted move constructor to keep stable body ownership semantics.
    SoccerFieldModel(SoccerFieldModel&&) = delete;
    /// \brief Deleted move assignment to keep stable body ownership semantics.
    SoccerFieldModel& operator=(SoccerFieldModel&&) = delete;

    /// \brief Returns field width in meters.
    float fieldWidthMeters() const;
    /// \brief Returns field height in meters.
    float fieldHeightMeters() const;

    /// \brief Adds a player to the simulation and returns its generated id.
    int addPlayer(const PlayerCreateInfo& player);
    /// \brief Removes a player by id if it exists.
    void removePlayer(int playerId);
    /// \brief Removes all players from the simulation.
    void clearPlayers();
    /// \brief Sets a player's linear velocity.
    void setPlayerVelocity(int playerId, const b2Vec2& velocity);
    /// \brief Sets a player's world position.
    void setPlayerPosition(int playerId, const b2Vec2& position);
    /// \brief Applies a continuous force to a player body.
    void applyPlayerForce(int playerId, const b2Vec2& force);
    /// \brief Applies an instantaneous impulse to a player body.
    void applyPlayerImpulse(int playerId, const b2Vec2& impulse);

    /// \brief Sets the ball world position.
    void setBallPosition(const b2Vec2& position);
    /// \brief Sets the ball linear velocity.
    void setBallVelocity(const b2Vec2& velocity);
    /// \brief Accepts ball physics input (currently model-owned static physics).
    void setBallPhysics(const BodyPhysics& physics);
    /// \brief Applies a continuous force to the ball.
    void applyBallForce(const b2Vec2& force);
    /// \brief Applies an instantaneous impulse to the ball.
    void applyBallImpulse(const b2Vec2& impulse);

    /// \brief Loads a full simulation scene from a JSON file.
    bool loadSceneFromJsonFile(const QString& filePath, QString* errorMessage = nullptr);
    /// \brief Loads a full simulation scene from raw JSON bytes.
    bool loadSceneFromJson(const QByteArray& jsonBytes, QString* errorMessage = nullptr);

    /// \brief Sets the active field boundary mode.
    void setBoundaryMode(BoundaryMode mode);
    /// \brief Returns the active field boundary mode.
    BoundaryMode boundaryMode() const;

    /// \brief Returns true when a point lies outside the field rectangle.
    bool isPointOutOfBounds(const b2Vec2& point) const;
    /// \brief Returns true when the full ball has crossed out of bounds.
    bool isBallOutOfBounds() const;
    /// \brief Returns whether the ball has touched any player since reset.
    bool didBallTouchPlayer() const;
    /// \brief Clears the ball-player contact flag.
    void resetBallTouchPlayerFlag();

    /// \brief Returns sorted snapshots for all players.
    std::vector<PlayerSnapshot> players() const;
    /// \brief Returns the current ball snapshot.
    BallSnapshot ball() const;

    /// \brief Advances the simulation by one step.
    void step(float deltaTimeSeconds, int velocityIterations = 8, int positionIterations = 3);
    /// \brief Runs fixed-step simulation for the requested duration.
    void runSimulation(float durationSeconds, float fixedStepSeconds = 1.0f / 60.0f,
                       int velocityIterations = 8, int positionIterations = 3);

    /// \brief Provides mutable access to the underlying Box2D world.
    b2World& world();
    /// \brief Provides read-only access to the underlying Box2D world.
    const b2World& world() const;

private:
    /// \brief Internal player body record keyed by id.
    struct PlayerBody
    {
        /// \brief Team assignment for rendering and grouping.
        TeamId team;
        /// \brief Cached fixture radius in meters.
        float radius;
        /// \brief Owned Box2D body pointer.
        b2Body* body;
    };

    /// \brief Creates a dynamic circular Box2D body with fixture settings.
    b2Body* createDynamicCircle(const b2Vec2& position, const b2Vec2& velocity, const BodyPhysics& physics);
    /// \brief Creates the static perimeter chain for the field boundary.
    void createFieldBoundary();
    /// \brief Sets contact flag if the ball is touching any player.
    void updateBallTouchPlayerFlag();
    /// \brief Returns true if the body belongs to a registered player.
    bool isPlayerBody(const b2Body* body) const;
    /// \brief Returns default physics values for the ball.
    BodyPhysics defaultBallPhysics() const;
    /// \brief Returns default physics values for players.
    BodyPhysics defaultPlayerPhysics() const;
    /// \brief Returns the default ball radius based on field size ratios.
    float defaultBallRadiusMeters() const;
    /// \brief Returns the default player radius based on field size ratios.
    float defaultPlayerRadiusMeters() const;

    /// \brief Box2D world containing all simulation bodies.
    b2World m_world;
    /// \brief Field width in meters.
    float m_fieldWidthMeters;
    /// \brief Field height in meters.
    float m_fieldHeightMeters;

    /// \brief Next id assigned to a newly created player.
    int m_nextPlayerId;
    /// \brief Player storage keyed by player id.
    std::unordered_map<int, PlayerBody> m_players;
    /// \brief Current boundary behavior mode.
    BoundaryMode m_boundaryMode;

    /// \brief Static perimeter body used when boundary mode is contained.
    b2Body* m_boundaryBody;
    /// \brief Dynamic body representing the ball.
    b2Body* m_ballBody;
    /// \brief Cached ball radius used for rendering and bounds checks.
    float m_ballRadius;
    /// \brief Latching flag indicating whether ball-player contact occurred.
    bool m_ballTouchedPlayer;
};

#endif