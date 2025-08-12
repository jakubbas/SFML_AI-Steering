#pragma once

#include <SFML/System/Vector2.hpp>
#include <vector>
#include "Gamemode.h"
class Agent;
class IObstacle;
#include "Agent.h"
//Abstract base class for steering behaviours, which they will all require.
class SteeringBehaviour {

public:
	SteeringBehaviour() : m_weight(1.0f), m_isActive(true) {}

	virtual Behaviour getType() const = 0;

	//Virtual destructor to ensure proper cleanup in derived classes
	virtual ~SteeringBehaviour() = default;
	float m_weight;
	bool m_isActive;

	//Virtual function to calculate the steering force for the agent
	virtual sf::Vector2f calculate(const Agent& agent,
		const std::vector<Agent*>& neighbors = {},
		const std::vector<IObstacle*>& obstacles = {},
		const sf::FloatRect& bounds = {}) = 0;

};