#pragma once

#include "Entity.h"
#include "Gamemode.h"
#include <vector>
#include <deque>
#include <memory>
#include "SteeringBehaviour.h"
#include "AgentArchetypes.h"

class SteeringBehaviour;


class Agent : public Entity {
public:
	Agent();
	~Agent() = default;

	void beginDying();
	bool isReadyForRemoval() const;

	AgentVisualState getVisualState() const {
		return m_visualState;}

	void setRole(AgentRole role);
	AgentRole getRole() const;
	sf::CircleShape& getShape() { return m_shape; }

	//forbid copying
	Agent(const Agent&) = delete;
	Agent& operator=(const Agent&) = delete;

	//allow moving
	Agent(Agent&& other) noexcept;
	Agent& operator=(Agent&& other) noexcept;

	void update(sf::Time dt, World& world) override;
	BoundingCircle getCollisionBounds() const override;
	sf::FloatRect getObstacleBounds() const override;


	void setPursuitTarget(Agent* target) { m_pursuitTarget = target; }
	void setEvadeTarget(Agent* target) { m_evadeTarget = target; }
	void setSeekTarget(sf::Vector2f* target) { m_seekTarget = target; }
	void setFleeTarget(sf::Vector2f* target) { m_fleeTarget = target; }
	void setArriveTarget(sf::Vector2f* target) { m_arriveTarget = target; }




	sf::Vector2f* getSeekTarget() const { return m_seekTarget; }
	sf::Vector2f* getFleeTarget() const { return m_fleeTarget; }
	sf::Vector2f* getArriveTarget() const { return m_arriveTarget; }
	Agent* getPursuitTarget() const { return m_pursuitTarget; }
	Agent* getEvadeTarget() const { return m_evadeTarget; }



	void updateVisualsFromState();





	void setBehaviourActive(Behaviour type, bool isActive);
	void setBehaviourWeight(Behaviour type, float weight);

	bool isWithinDistance(const sf::Vector2f& targetPos, float radius) const;
	Agent* findClosestAgentWithRole(AgentRole role, const std::vector<Agent*>& allAgents, const std::vector<IObstacle*>& obstacles);
	void enableBehaviour(Behaviour steerType, float m_weight); //Might need overload this to allow for behaviours without targets
	void enableBehaviour(Behaviour steerType);
	void drawDebug(sf::RenderTarget& target) const;
	sf::Vector2f getVelocity() const;
	float getMaxSpeed() const { return m_maxSpeed; }
	float getDetectionRadius() const { return m_targetDetectionRadius; }
	float getMass() const { return 1.f; }
	float getRadius() const { return m_shape.getRadius(); }
	void setVelocity(const sf::Vector2f& velocity);

	void decelerate(float decelerationFactor);
	void setMaxSpeed(float speed) { m_maxSpeed = speed; }
	void setMaxForce(float force) { m_maxForce = force; }

	void drawTrail(sf::RenderTarget& target, sf::RenderStates states) const;
	void drawBody(sf::RenderTarget& target, sf::RenderStates states) const;
	void drawGravityCircle(sf::RenderTarget& target) const;

	void applyArchetype(const AgentArchetype& archetype);
	AgentArchetype getArchetype() const
	{
		return m_archetype;
	}
private:
	sf::Vector2f m_velocity;
	float m_maxSpeed;
	float m_maxForce;
	float m_targetDetectionRadius;
	AgentRole m_role;
	std::vector<std::unique_ptr<SteeringBehaviour>> m_behaviours;

	mutable sf::CircleShape m_shape; 
	mutable sf::CircleShape m_detectionCircle;

	//Method required by sf::drawable.
	void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	std::vector<std::pair<Behaviour, sf::Vector2f>> m_debugForces;
	std::deque<sf::Vertex> m_trailVertices;
	mutable sf::VertexArray m_trailStrip;
	const size_t m_maxTrailLength = 55;

	AgentVisualState m_visualState = AgentVisualState::NORMAL;

	sf::Vector2f* m_seekTarget = nullptr;
	sf::Vector2f* m_fleeTarget = nullptr;
	sf::Vector2f* m_arriveTarget = nullptr;
	Agent* m_pursuitTarget = nullptr;
	Agent* m_evadeTarget = nullptr;

	void updateDeathAnimation(sf::Time dt);
	sf::Clock m_deathTimer;
	sf::Time m_deathAnimationDuration = sf::seconds(1.5f);

	AgentArchetype m_archetype;
	Agent* findClosestStar(const std::vector<Agent*>& allAgents);
	sf::Vector2f m_dynamicSeekTarget;

	sf::CircleShape m_gravityCircle;
};

