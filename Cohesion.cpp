#include "Cohesion.h"
#include "Agent.h"
#include "Math.h"

Cohesion::Cohesion(float perceptionRadius)
    : m_perceptionRadius(perceptionRadius) {
}

sf::Vector2f Cohesion::calculate(const Agent& agent, const std::vector<Agent*>& neighbors, const std::vector<IObstacle*>& obstacles, const sf::FloatRect& bounds)
{
    sf::Vector2f centerOfMass;
    int neighborsCount = 0;

    for (const Agent* other : neighbors)
    {
        if (other == &agent) continue;

        if (other->getRole() != agent.getRole()) continue;

        float distance = Math::magnitude(agent.getPosition() - other->getPosition());
        if (distance > 0 && distance < m_perceptionRadius)
        {
            centerOfMass += other->getPosition();
            neighborsCount++;
        }
    }

    if (neighborsCount > 0)
    {
        centerOfMass /= static_cast<float>(neighborsCount);
        sf::Vector2f desiredVelocity = centerOfMass - agent.getPosition();
        desiredVelocity = Math::normalize(desiredVelocity) * agent.getMaxSpeed();
        return desiredVelocity - agent.getVelocity();
    }

    return {};
}