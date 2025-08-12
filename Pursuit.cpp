#include "Pursuit.h"
#include <iostream>

sf::Vector2f Pursuit::calculate(const Agent& agent, const std::vector<Agent*>&, const std::vector<IObstacle*>& obstacles, const sf::FloatRect& bounds)
{
    Agent* target = agent.getPursuitTarget();
    if (!target) return { 0.f, 0.f };

    sf::Vector2f toTarget = target->getPosition() - agent.getPosition();
    float distance = Math::magnitude(toTarget);

    float relativeSpeed = Math::magnitude(agent.getVelocity() - target->getVelocity());
    float predictionTime = 0.f;

    if (relativeSpeed > 1.f)
    {
        predictionTime = distance / relativeSpeed;
    }

    sf::Vector2f futurePos = target->getPosition() + target->getVelocity() * predictionTime;
    sf::Vector2f desiredVelocity = futurePos - agent.getPosition();

    if (Math::magnitudeSq(desiredVelocity) > 0.0001f)
    {
        desiredVelocity = Math::normalize(desiredVelocity) * agent.getMaxSpeed();
        return desiredVelocity - agent.getVelocity();
    }

    return { 0.f, 0.f };
}