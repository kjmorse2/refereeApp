#include "soccerfield.h"

SoccerField::SoccerField()
    : m_world(b2Vec2(0.0f, 0.0f))
    , m_ballBody(nullptr)
    , m_fieldWidth(105.0f)
    , m_fieldHeight(68.0f)
{}

void SoccerField::setPlayers(const std::vector<Player>& players)
{
    m_players = players;
    for(const Player& p : m_players)
    {
        float worldX = p.x * m_fieldWidth;
        float worldY = p.y * m_fieldHeight;
        b2BodyDef bodyDef;
        bodyDef.type = b2_dynamicBody;
        bodyDef.position.Set(worldX, worldY);
        b2Body* body = m_world.CreateBody(&bodyDef);
        m_playerBodies.push_back(body);
    }
}
void SoccerField::setBallPosition(float x, float y)
{
    float worldX = x * m_fieldWidth;
    float worldY = y * m_fieldHeight;
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position.Set(worldX, worldY);
    b2Body* body = m_world.CreateBody(&bodyDef);
    m_ballBody = body;
}

std::vector<Player> SoccerField::getPlayers() const
{
    std::vector<Player> players = m_players;
    for (int i = 0; i < (int)m_playerBodies.size(); i++)
    {
        b2Vec2 pos = m_playerBodies[i]->GetPosition();
        players[i].x = pos.x / m_fieldWidth;
        players[i].y = pos.y / m_fieldHeight;
    }
    return players;
}

std::pair<float, float> SoccerField::getBallPosition() const
{
    if (m_ballBody == nullptr)
    {
        return {0.5f, 0.5f};
    }
    b2Vec2 pos = m_ballBody->GetPosition();
    return {pos.x / m_fieldWidth, pos.y / m_fieldHeight};
}