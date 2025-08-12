#include "Alignment.h"

#include "Agent.h"
#include "Math.h"

Alignment::Alignment(float perceptionRadius)
    : m_perceptionRadius(perceptionRadius) {
}

sf::Vector2f Alignment::calculate(const Agent& agent, const std::vector<Agent*>& neighbors, const std::vector<IObstacle*>& obstacles, const sf::FloatRect& bounds)
{
    sf::Vector2f averageVelocity;
    int neighborsCount = 0;

    for (const Agent* other : neighbors)
    {
        if (other == &agent) continue;

        //Only same agents. Might change this to check if they also have the same behaviour.
        if (other->getRole() != agent.getRole()) continue;

        float distance = Math::magnitude(agent.getPosition() - other->getPosition());
        if (distance > 0 && distance < m_perceptionRadius)
        {
            averageVelocity += other->getVelocity();
            neighborsCount++;
        }
    }

    if (neighborsCount > 0)
    {
        averageVelocity /= static_cast<float>(neighborsCount);
        return averageVelocity - agent.getVelocity();
    }

    return {};
}