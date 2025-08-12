#pragma once
#include "SteeringBehaviour.h"
#include <vector>

class IObstacle;

class ObstacleAvoidance : public SteeringBehaviour
{
public:
    sf::Vector2f calculate(const Agent& agent,
        const std::vector<Agent*>& neighbors,
        const std::vector<IObstacle*>& obstacles,
        const sf::FloatRect& bounds) override; 
        Behaviour getType() const override { return OBSTACLE_AVOIDANCE; }
};