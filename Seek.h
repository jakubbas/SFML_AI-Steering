#pragma once
#include "SteeringBehaviour.h"
#include "Agent.h"
#include "Math.h"

class Seek : public  SteeringBehaviour {

public:
	Behaviour getType() const override { return SEEK; }
	sf::Vector2f calculate(const Agent& agent,
		const std::vector<Agent*>& neighbors,
		const std::vector<IObstacle*>& obstacles,
		const sf::FloatRect& bounds) override;
};

