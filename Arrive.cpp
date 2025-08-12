#include "Arrive.h"

sf::Vector2f Arrive::calculate(const Agent& agent, const std::vector<Agent*>&, const std::vector<IObstacle*>& obstacles, const sf::FloatRect& bounds)
{
    sf::Vector2f* target = agent.getArriveTarget();

    if (!target)
        return { 0.0f, 0.0f };

    sf::Vector2f toTarget = *target - agent.getPosition();
    float distance = Math::magnitude(toTarget);


    //For testing, probably  will get  rid of this later as Arrive doesn't need a radius check.
    if (distance > agent.getDetectionRadius())
        return { 0.f, 0.f };


	float targetSpeed = distance < m_slowingRadius ? agent.getMaxSpeed() * (distance / m_slowingRadius) : agent.getMaxSpeed();
    sf::Vector2f desiredVelocity = *target - agent.getPosition();
    if (Math::magnitudeSq(desiredVelocity) > 0.0001f)
    {
        desiredVelocity = Math::normalize(desiredVelocity) * targetSpeed;
        sf::Vector2f steeringForce = desiredVelocity - agent.getVelocity();
        return steeringForce;
    }
    return { 0.f, 0.f };

}