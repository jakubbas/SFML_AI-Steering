#pragma once
#include "SteeringBehaviour.h"
#include "Math.h"
#include "Agent.h"

class AvoidScreenBounds : public SteeringBehaviour {
public:
    Behaviour getType() const override { return AVOID_SCREEN_BOUNDS; }

    sf::Vector2f calculate(const Agent& agent,
        const std::vector<Agent*>& neighbors,
        const std::vector<IObstacle*>& obstacles,
        const sf::FloatRect& bounds) override;
};