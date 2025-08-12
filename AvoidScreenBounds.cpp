#include "AvoidScreenBounds.h"

sf::Vector2f AvoidScreenBounds::calculate(const Agent& agent,
    const std::vector<Agent*>&,
    const std::vector<IObstacle*>&,
    const sf::FloatRect& bounds)
{
    sf::Vector2f steeringForce;
    sf::Vector2f pos = agent.getPosition();
    float radius = agent.getRadius();
    float margin = 50.f;
    //left
    if (pos.x < bounds.position.x + margin) {
        steeringForce.x = agent.getMaxSpeed();
    }
    //Right
    else if (pos.x > bounds.position.x + bounds.size.x - margin) {
        steeringForce.x = -agent.getMaxSpeed();
    }

    //Top
    if (pos.y < bounds.position.y + margin) {
        steeringForce.y = agent.getMaxSpeed();
    }
    //Bottom
    else if (pos.y > bounds.position.y + bounds.size.y - margin) {
        steeringForce.y = -agent.getMaxSpeed();
    }
    return steeringForce;

}