#include "Seek.h"

sf::Vector2f Seek::calculate(const Agent& agent, const std::vector<Agent*>&, const std::vector<IObstacle*>& obstacles, const sf::FloatRect& bounds)
{

	sf::Vector2f* target = agent.getSeekTarget();

	if (!target)
		return { 0.0f, 0.0f };

	float distance = Math::magnitude(*target - agent.getPosition());
	//May remove
	/*if (distance > agent.getDetectionRadius())
		return { 0.0f, 0.0f }*/; 


	sf::Vector2f desiredVelocity = *target - agent.getPosition();

	if (Math::magnitudeSq(desiredVelocity) > 0.0001f) {
		desiredVelocity = Math::normalize(desiredVelocity) * agent.getMaxSpeed();

		sf::Vector2f steeringForce = desiredVelocity - agent.getVelocity();

		return steeringForce;

	}


	return { 0.0f, 0.0f };
}
