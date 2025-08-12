#pragma once
#include "Agent.h"
#include "Math.h"
#include "SteeringBehaviour.h"
class Evade : public SteeringBehaviour {

public:
    sf::Vector2f calculate(const Agent& agent,
        const std::vector<Agent*>& neighbors,
        const std::vector<IObstacle*>& obstacles,
        const sf::FloatRect& bounds) override;     Behaviour getType() const override { return EVADE; }
private:
};