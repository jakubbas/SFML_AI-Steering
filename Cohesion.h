#pragma once
#include "SteeringBehaviour.h"
#include "Agent.h"
#include "Math.h"

class Cohesion : public SteeringBehaviour {
public:
    explicit Cohesion(float perceptionRadius = 150.f);
    sf::Vector2f calculate(const Agent& agent,
        const std::vector<Agent*>& neighbors,
        const std::vector<IObstacle*>& obstacles,
        const sf::FloatRect& bounds) override;     Behaviour getType() const override { return COHESION; }
private:
    float m_perceptionRadius;
};