#include "Flee.h"

sf::Vector2f Flee::calculate(const Agent& agent, const std::vector<Agent*>&, const std::vector<IObstacle*>& obstacles, const sf::FloatRect& bounds)
{
    const sf::Vector2f* target = agent.getFleeTarget();

    if (!target) {
        return { 0.0f, 0.0f };
    }

    float distanceSq = Math::magnitudeSq(*target - agent.getPosition());
    if (distanceSq < (agent.getDetectionRadius() * agent.getDetectionRadius()))
    {
        sf::Vector2f desiredVelocity = agent.getPosition() - *target;

        if (Math::magnitudeSq(desiredVelocity) > 0.0001f)
        {
            desiredVelocity = Math::normalize(desiredVelocity) * agent.getMaxSpeed();
            return desiredVelocity - agent.getVelocity();
        }
    }

    return { 0.0f, 0.0f };

}
