#pragma once
#include "Math.h"

#include "Agent.h"
#include "SteeringBehaviour.h"
class Arrive : public SteeringBehaviour {

public:
    sf::Vector2f calculate(const Agent& agent,
        const std::vector<Agent*>& neighbors,
        const std::vector<IObstacle*>& obstacles,
        const sf::FloatRect& bounds) override;     Behaviour getType() const override { return ARRIVE; }
private:
    sf::Vector2f* m_target;
    float m_slowingRadius;
};