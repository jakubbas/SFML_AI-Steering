#pragma once
#include "SteeringBehaviour.h"
#include "Agent.h"
#include "Math.h"

class Separation : public SteeringBehaviour {
public:
    Behaviour getType() const override { return SEPARATION; }
    explicit Separation(float separationRadius = 50.f);
    sf::Vector2f calculate(const Agent& agent,
        const std::vector<Agent*>& neighbors,
        const std::vector<IObstacle*>& obstacles,
        const sf::FloatRect& bounds) override;
private:
    float m_separationRadius;
};