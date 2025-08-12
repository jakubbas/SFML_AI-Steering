#pragma once
#include "SteeringBehaviour.h"
#include "Agent.h"
#include "Math.h"

class Alignment : public SteeringBehaviour {
public:
    explicit Alignment(float perceptionRadius = 100.f);
    sf::Vector2f calculate(const Agent& agent,
        const std::vector<Agent*>& neighbors,
        const std::vector<IObstacle*>& obstacles,
        const sf::FloatRect& bounds) override;     Behaviour getType() const override { return ALIGNMENT; }
private:
    float m_perceptionRadius;
};