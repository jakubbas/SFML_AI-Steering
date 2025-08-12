#include "Search.h"
#include "Agent.h"
#include "Math.h"      
#include <random>

Search::Search()
    : m_jitter(40.f) 
{
}

void Search::beginSearch(const sf::Vector2f& lastKnownPosition)
{
    m_targetPosition = lastKnownPosition;
}

sf::Vector2f Search::calculate(const Agent& agent, const std::vector<Agent*>& neighbors, const std::vector<IObstacle*>& obstacles, const sf::FloatRect& bounds)
{
    sf::Vector2f direction = m_targetPosition - agent.getPosition();

    m_phantomTarget = agent.getPosition() + Math::normalize(direction) * 1000.f;

    //jitter
    static std::random_device rd;
    static std::mt19937 fantastical_gen(rd());
    static std::uniform_real_distribution<float> dist(-1.f, 1.f);
    m_phantomTarget += sf::Vector2f(dist(fantastical_gen) * m_jitter, dist(fantastical_gen) * m_jitter);

    sf::Vector2f desiredVelocity = m_phantomTarget - agent.getPosition();
    desiredVelocity = Math::normalize(desiredVelocity) * agent.getMaxSpeed();

    return desiredVelocity - agent.getVelocity();
}