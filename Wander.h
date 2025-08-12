#pragma once

#include <random>
#include <SFML/System/Clock.hpp>
#include "Math.h"
#include "SteeringBehaviour.h"
#include "Agent.h"
#include <SFML/System/Clock.hpp>
class Wander : public SteeringBehaviour {

public:
    Wander(); // no parameters
    Behaviour getType() const override { return WANDER; }
    sf::Vector2f calculate(const Agent& agent,
        const std::vector<Agent*>& neighbors,
        const std::vector<IObstacle*>& obstacles,
        const sf::FloatRect& bounds) override;
private:
    enum class WanderState { WANDERING, WAITING };
    WanderState m_currentState;
    sf::Clock m_timer;
    void calculateNewDuration();
    sf::Time m_currentDuration;

    sf::Time m_minWanderDuration;
    sf::Time m_maxWanderDuration;
    sf::Time m_minWaitDuration;
    sf::Time m_maxWaitDuration;

    float m_radius;
    float m_distance;
    float m_jitter;

    sf::Vector2f m_wanderTarget;
};