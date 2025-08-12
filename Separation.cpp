#include "Separation.h"
#include "Agent.h"
#include "Math.h"

Separation::Separation(float separationRadius)
    : m_separationRadius(separationRadius) {
}

sf::Vector2f Separation::calculate(const Agent& agent, const std::vector<Agent*>& neighbors, const std::vector<IObstacle*>& obstacles, const sf::FloatRect& bounds)
{
    sf::Vector2f steeringForce;
    int neighborsCount = 0;

    for (const Agent* other : neighbors)
    {
        if (other == &agent) continue;

        if (other->getRole() != agent.getRole()) continue;

        sf::Vector2f toAgent = agent.getPosition() - other->getPosition();
        float distance = Math::magnitude(toAgent);

        if (distance > 0 && distance < m_separationRadius)
        {
            sf::Vector2f repulsionForce = Math::normalize(toAgent) * (m_separationRadius - distance);
            steeringForce += repulsionForce;
        }
    }

    if (Math::magnitudeSq(steeringForce) > (agent.getMaxSpeed() * agent.getMaxSpeed()))
    {
        steeringForce = Math::normalize(steeringForce) * agent.getMaxSpeed();
    }

    return steeringForce;
}