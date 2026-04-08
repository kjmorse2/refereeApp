#ifndef SOCCERFIELD_H
#define SOCCERFIELD_H

#include <vector>
#include <string>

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

        void setPlayers(const std::vector<Player>& players);
        void setBallPosition(float x, float y);

        std::vector<Player> getPlayers() const;
        std::pair<float, float> getBallPosition() const;

    private:
        /// \brief All players on the field
        std::vector<Player> m_players;
        
        /// \brief Normalized 0-1 ball horizontal position
        float m_ballX;

        /// \brief Normalized 0-1 ball vertical position
        float m_ballY;
};

#endif