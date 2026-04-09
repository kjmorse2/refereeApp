#ifndef SOCCERFIELD_H
#define SOCCERFIELD_H

#include <vector>
#include <string>
#include <Box2D/Box2D.h>

/// \brief Represents a single player on the field
struct Player
{
    /// \brief Normalized 0-1 horizontal position
    float x;

    /// \brief Normalized 0-1 vertical position
    float y; 

    /// \brief 0 = home, 1 = away
    int team;

    /// \brief e.g. "goalkeeper", "forward"
    std::string role;
};

/// \brief Holds the current state of the soccer field
class SoccerField 
{
    public:
        SoccerField();

        /// \brief Advance the Box2D simulation by one step
        void step(float deltaTime);

        /// \brief Initialize players in the Box2D world
        void setPlayers(const std::vector<Player>& players);

        /// \brief Initialize ball position in the Box2D world
        void setBallPosition(float x, float y);

        /// \brief Returns current player positions pulled from Box2D bodies
        std::vector<Player> getPlayers() const;

        /// \brief Returns current ball position pulled from Box2D body
        std::pair<float, float> getBallPosition() const;

    private:
        /// \brief Box2D physics world
        b2World m_world;

        ///\brief Box2D body for the ball 
        b2Body* m_ballBody;
        
        /// \brief Box2D bodies for each player
        std::vector<b2Body*> m_playerBodies;

        /// \brief All players on the field
        std::vector<Player> m_players;
        
        /// \brief Field width in Box2D meters
        float m_fieldWidth;

        /// \brief Field hieght in Box2D meters
        float m_fieldHeight;
};

#endif