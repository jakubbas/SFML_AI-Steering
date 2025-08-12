#pragma once
#include "SteeringBehaviour.h"

class Search : public SteeringBehaviour {
public:
    Search();
    void beginSearch(const sf::Vector2f& lastKnownPosition);
    sf::Vector2f calculate(const Agent& agent,
        const std::vector<Agent*>& neighbors,
        const std::vector<IObstacle*>& obstacles,
        const sf::FloatRect& bounds) override; 
        Behaviour getType() const override { return SEARCH; }

private:
    float m_jitter;
    sf::Vector2f m_targetPosition; 
    sf::Vector2f m_phantomTarget;
};