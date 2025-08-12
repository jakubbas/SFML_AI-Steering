#include "Attraction.h"

sf::Vector2f Attraction::calculate(const Agent& agent, const std::vector<Agent*>&, const std::vector<IObstacle*>&, const sf::FloatRect&)
{
    sf::Vector2f* targetPos = agent.getSeekTarget();
    if (!targetPos) {
        return { 0.f, 0.f };
    }

    sf::Vector2f direction = *targetPos - agent.getPosition();
    float distanceSq = Math::magnitudeSq(direction);

    float deadZoneRadius = 16.f * 1.5f; 
    if (distanceSq < (deadZoneRadius * deadZoneRadius)) {
        return { 0.f, 0.f };
    }


    //grav pull constant
    float forceMagnitude = 90000.f / distanceSq;

    float maxPull = 300.f;
    if (forceMagnitude > maxPull) {
        forceMagnitude = maxPull;
    }

    sf::Vector2f force = Math::normalize(direction) * forceMagnitude;

    return force;
}