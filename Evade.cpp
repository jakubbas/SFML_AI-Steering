#include "Evade.h"

sf::Vector2f Evade::calculate(const Agent& agent, const std::vector<Agent*>&, const std::vector<IObstacle*>& obstacles, const sf::FloatRect& bounds)
{
    Agent* target = agent.getEvadeTarget();

    if (!target)
        return { 0.f, 0.f };

    sf::Vector2f toTarget = target->getPosition() - agent.getPosition();
    float distance = Math::magnitude(toTarget);

    //if (distance > agent.getDetectionRadius())
    //    return { 0.f, 0.f };

    if (Math::magnitude(target->getVelocity()) != 0 && Math::magnitude(agent.getVelocity()) != 0) {

        float predictionTime = distance / agent.getMaxSpeed();
        sf::Vector2f futurePos = target->getPosition() + target->getVelocity() * predictionTime;

        sf::Vector2f desiredVelocity = agent.getPosition() - futurePos;
        desiredVelocity = Math::normalize(desiredVelocity) * agent.getMaxSpeed();

        return desiredVelocity - agent.getVelocity();
    }

    sf::Vector2f desiredVelocity = agent.getPosition() - target->getPosition();

    if (Math::magnitudeSq(desiredVelocity) > 0.0001f)
    {
        desiredVelocity = Math::normalize(desiredVelocity) * agent.getMaxSpeed();
        return desiredVelocity - agent.getVelocity();
    }

    return { 0.f, 0.f };

}