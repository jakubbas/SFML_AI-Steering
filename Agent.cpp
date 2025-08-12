#include "Agent.h"
#include "World.h" 
#include "Math.h" 
#include <iostream>

#include "Seek.h"
#include "Flee.h"
#include "Arrive.h"
#include "Wander.h"
#include "Cohesion.h"
#include "Alignment.h"
#include "Separation.h"
#include "ObstacleAvoidance.h"
#include "Pursuit.h"
#include "Search.h"
#include "Evade.h"
#include "Attraction.h"
#include "AvoidScreenBounds.h"

Agent::Agent()
	: m_pursuitTarget(nullptr), m_evadeTarget(nullptr), m_seekTarget(nullptr)
{
	m_velocity = { 0.f, 0.f };
	m_role = AgentRole::NEUTRAL;
	m_visualState = AgentVisualState::NORMAL;
	m_maxSpeed = 300.f;
	m_maxForce = 300.f;
	m_shape.setRadius(16.f);
	m_shape.setOrigin(sf::Vector2f(16.f, 16.f));
	m_shape.setFillColor(sf::Color::Green);

	m_targetDetectionRadius = 200.f;
	m_detectionCircle.setRadius(m_targetDetectionRadius);
	m_detectionCircle.setOrigin(sf::Vector2f(m_targetDetectionRadius, m_targetDetectionRadius));
	m_detectionCircle.setFillColor(sf::Color::Transparent);
	m_detectionCircle.setOutlineColor(sf::Color(255, 255, 255, 25));
	m_detectionCircle.setOutlineThickness(1.f);

	m_gravityCircle.setFillColor(sf::Color(255, 255, 255, 5));
	m_gravityCircle.setOutlineColor(sf::Color(255, 255, 255, 5));
	m_gravityCircle.setOutlineThickness(1.f); 
}

Agent::Agent(Agent&& other) noexcept
	: Entity(std::move(other)),
	m_velocity(std::move(other.m_velocity)),
	m_maxSpeed(other.m_maxSpeed),
	m_maxForce(other.m_maxForce),
	m_targetDetectionRadius(other.m_targetDetectionRadius),
	m_role(other.m_role),
	m_visualState(other.m_visualState),
	m_archetype(std::move(other.m_archetype)), 
	m_behaviours(std::move(other.m_behaviours)),
	m_shape(std::move(other.m_shape)),
	m_detectionCircle(std::move(other.m_detectionCircle)),
	m_debugForces(std::move(other.m_debugForces)),
	m_trailVertices(std::move(other.m_trailVertices)),
	m_trailStrip(std::move(other.m_trailStrip)),
	m_deathTimer(std::move(other.m_deathTimer)),
	m_deathAnimationDuration(other.m_deathAnimationDuration),
	m_pursuitTarget(other.m_pursuitTarget),
	m_evadeTarget(other.m_evadeTarget),
	m_seekTarget(other.m_seekTarget),
	m_fleeTarget(other.m_fleeTarget),
	m_arriveTarget(other.m_arriveTarget)
{
	other.m_pursuitTarget = nullptr;
	other.m_evadeTarget = nullptr;
	other.m_seekTarget = nullptr;
	other.m_fleeTarget = nullptr;
	other.m_arriveTarget = nullptr;
}



Agent& Agent::operator=(Agent&& other) noexcept
{
	if (this != &other)
	{
		setPosition(other.getPosition());
		setRotation(other.getRotation());
		setScale(other.getScale());
		setOrigin(other.getOrigin());

		m_velocity = std::move(other.m_velocity);
		m_maxSpeed = other.m_maxSpeed;
		m_maxForce = other.m_maxForce;
		m_targetDetectionRadius = other.m_targetDetectionRadius;
		m_role = other.m_role;
		m_visualState = other.m_visualState;
		m_archetype = other.m_archetype;

		m_shape = std::move(other.m_shape);
		m_detectionCircle = std::move(other.m_detectionCircle);

		m_behaviours = std::move(other.m_behaviours);
		m_pursuitTarget = other.m_pursuitTarget;
		m_evadeTarget = other.m_evadeTarget;
		m_seekTarget = other.m_seekTarget;
		m_fleeTarget = other.m_fleeTarget;
		m_arriveTarget = other.m_arriveTarget;

		m_trailVertices = std::move(other.m_trailVertices);
		m_trailStrip = std::move(other.m_trailStrip);
		m_debugForces = std::move(other.m_debugForces);
		m_deathTimer = std::move(other.m_deathTimer);

		other.m_pursuitTarget = nullptr;
		other.m_evadeTarget = nullptr;
		other.m_seekTarget = nullptr;
		other.m_fleeTarget = nullptr;
		other.m_arriveTarget = nullptr;
	}
	return *this;
}

void Agent::applyArchetype(const AgentArchetype& archetype)
{
	m_archetype = archetype;
	//physics
	m_maxSpeed = archetype.maxSpeed;
	m_maxForce = archetype.maxForce;
	m_targetDetectionRadius = archetype.detectionRadius;

	m_detectionCircle.setRadius(m_targetDetectionRadius);
	m_detectionCircle.setOrigin(sf::Vector2f(m_targetDetectionRadius, m_targetDetectionRadius));

	if (m_role == AgentRole::STAR)
	{
		m_gravityCircle.setRadius(m_targetDetectionRadius);
		m_gravityCircle.setOrigin(sf::Vector2f(m_targetDetectionRadius, m_targetDetectionRadius));
	}

	//apply steering weights
	for (const auto& weightPair : archetype.behaviourWeights)
	{
		//behaviour has to be enabled first.
		setBehaviourWeight(weightPair.first, weightPair.second);
		if (weightPair.second == 999.0f)
		{
			setBehaviourActive(weightPair.first, false);
		}
	}
}

void Agent::setRole(AgentRole role) 
{
	m_role = role;
}

AgentRole Agent::getRole() const { return m_role; }

void Agent::update(sf::Time deltaTime, World& world)
{

	const auto& allAgents = world.getAgentPointers();
	const auto& allObstacles = world.getObstaclePointers();
	GameMode currentMode = world.getCurrentGameMode();

	if (m_visualState == AgentVisualState::DYING)
	{
		updateDeathAnimation(deltaTime);
		return;
	}

	if (currentMode == GameMode::PREDATOR_PREY)
	{

		if (m_role == AgentRole::PREY)
		{
			Agent* closestPredator = findClosestAgentWithRole(AgentRole::PREDATOR, allAgents, allObstacles);

			if (closestPredator && isWithinDistance(closestPredator->getPosition(), m_targetDetectionRadius))
			{
				setEvadeTarget(closestPredator);
				setBehaviourActive(EVADE, true);
				setBehaviourActive(COHESION, false);
				setBehaviourActive(ALIGNMENT, false);
				m_visualState = AgentVisualState::PANICKED;
			}

			else
			{
				setEvadeTarget(nullptr);
				setBehaviourActive(EVADE, false);
				setBehaviourActive(COHESION, true);
				setBehaviourActive(ALIGNMENT, true);
				m_visualState = AgentVisualState::NORMAL;
			}
		}

		if (m_role == AgentRole::PREDATOR) {
			Agent* closestPrey = findClosestAgentWithRole(AgentRole::PREY, allAgents, allObstacles);

			if (closestPrey && isWithinDistance(closestPrey->getPosition(), m_targetDetectionRadius))
			{
				setPursuitTarget(closestPrey);
				setBehaviourActive(PURSUE, true);
				setBehaviourActive(WANDER, false);
				setBehaviourActive(SEPARATION, true); 
			}
			else
			{
				setPursuitTarget(nullptr);
				setBehaviourActive(PURSUE, false);
				setBehaviourActive(WANDER, true);
				setBehaviourActive(SEPARATION, false); 
			}
		}

	}

	else if (currentMode == GameMode::SCULPTOR)
	{
		setBehaviourActive(OBSTACLE_AVOIDANCE, true);
		const sf::FloatRect& worldBounds = world.getCameraBounds();
		if (getPosition().x > worldBounds.position.x + worldBounds.size.x + getRadius())
		{
			float riverTopY = world.getRiverTopY();
			float riverHeight = world.getRiverHeight();

			float newY = riverTopY + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / riverHeight));

			setPosition(sf::Vector2f(worldBounds.position.x - getRadius(), newY));

			m_trailVertices.clear();
		}
		setFleeTarget(&world.getMouseTarget());
		const sf::Vector2f* fleeTarget = getFleeTarget();
		if (fleeTarget && isWithinDistance(*fleeTarget, getDetectionRadius()))
		{
			setBehaviourActive(FLEE, true);
			setBehaviourActive(COHESION, false);
			setBehaviourActive(ALIGNMENT, false);
			setBehaviourActive(SEEK, false);

		}
		else
		{
			setBehaviourActive(FLEE, false);
			setBehaviourActive(COHESION, true);
			setBehaviourActive(ALIGNMENT, true);
			setBehaviourActive(SEEK, true);
		}

	}

	else if (currentMode == GameMode::STAR)
	{
		if (getRole() == AgentRole::NEUTRAL)
		{
			Agent* targetStar = findClosestStar(allAgents);
			if (targetStar)
			{
				m_dynamicSeekTarget = targetStar->getPosition();
				setSeekTarget(&m_dynamicSeekTarget);
				setBehaviourActive(ATTRACTION, true); 
			}
			else
			{
				setBehaviourActive(ATTRACTION, false); 
				setSeekTarget(nullptr);
			}
		}
	}

	if (world.trailEnabled())
	{
		sf::Vertex newVertex(getPosition(), m_shape.getFillColor());
		m_trailVertices.push_front(newVertex);

		if (m_trailVertices.size() > m_maxTrailLength)
		{
			m_trailVertices.pop_back();
		}
	}


	m_debugForces.clear();
	sf::Vector2f totalSteeringForce;
	float maxForce = m_maxForce;
	float remainingForce = maxForce;
	updateVisualsFromState();
	for (const auto& behaviour : m_behaviours)
	{
		if (!behaviour->m_isActive || remainingForce <= 0)
		{
			continue; 
		}
		const sf::FloatRect& cameraBounds = world.getCameraBounds();
		sf::Vector2f steeringVector = behaviour->calculate(*this, allAgents, allObstacles, cameraBounds);
		m_debugForces.push_back({ behaviour->getType(), steeringVector * behaviour->m_weight }); 

		if (Math::magnitudeSq(steeringVector) > 0.001f)
		{
			steeringVector *= behaviour->m_weight;

			if (Math::magnitude(steeringVector) > remainingForce)
			{
				steeringVector = Math::normalize(steeringVector) * remainingForce;
			}

			remainingForce -= Math::magnitude(steeringVector);

			totalSteeringForce += steeringVector;
		}

	}


	if (currentMode != GameMode::STAR)
	{
		float dampingFactor = 0.5f;
		m_velocity -= m_velocity * dampingFactor * deltaTime.asSeconds();
	}

	sf::Vector2f acceleration = totalSteeringForce / getMass();
    m_velocity += acceleration * deltaTime.asSeconds();

	if (Math::magnitudeSq(m_velocity) > (m_maxSpeed * m_maxSpeed))
	{
		m_velocity = Math::normalize(m_velocity) * m_maxSpeed;
	}


	move(m_velocity * deltaTime.asSeconds());

	if (getRole() == AgentRole::STAR)
	{
		m_velocity = sf::Vector2f(0.f, 0.f);
		m_gravityCircle.setPosition(getPosition());
	}
}

void Agent::beginDying()
{
	if (m_visualState == AgentVisualState::DYING) return;

	m_visualState = AgentVisualState::DYING;
	m_deathTimer.restart();

	for (const auto& behaviour : m_behaviours)
	{
		behaviour->m_isActive = false;
	}

	m_trailVertices.clear();
	m_detectionCircle.setRadius(0.f);

}

bool Agent::isReadyForRemoval() const
{
	return (m_visualState == AgentVisualState::DYING && m_deathTimer.getElapsedTime() >= m_deathAnimationDuration);
}

void Agent::updateDeathAnimation(sf::Time dt)
{
	float progress = m_deathTimer.getElapsedTime().asSeconds() / m_deathAnimationDuration.asSeconds();
	if (progress > 1.0f)
	{
		progress = 1.0f;
	}

	//shrink and fade out
	float scale = 1.0f - progress;
	getShape().setScale(sf::Vector2f(scale, scale));

	sf::Color color = getShape().getFillColor();
	color.a = static_cast<int8_t>(255 * (1.0f - progress));
	getShape().setFillColor(color);
}

void Agent::drawBody(sf::RenderTarget& target, sf::RenderStates states) const
{
	states.transform *= getTransform();
	target.draw(m_shape, states);
}

void Agent::drawTrail(sf::RenderTarget& target, sf::RenderStates states) const
{
	if (m_trailVertices.size() > 1)
	{
		m_trailStrip.clear();
		m_trailStrip.setPrimitiveType(sf::PrimitiveType::TriangleStrip);
		float maxThickness = m_archetype.trailThickness * m_shape.getRadius() * m_shape.getScale().x;

		for (size_t i = 0; i < m_trailVertices.size() - 1; ++i)
		{
			sf::Vector2f currentPoint = m_trailVertices[i].position;
			sf::Vector2f nextPoint = m_trailVertices[i + 1].position;

			sf::Vector2f direction = Math::normalize(nextPoint - currentPoint);
			sf::Vector2f perpendicular = { -direction.y, direction.x };

			float ratio = static_cast<float>(i) / m_trailVertices.size();
			float thickness = maxThickness * (1.0f - ratio);

			sf::Color color = m_trailVertices[i].color;
			m_trailStrip.append(sf::Vertex(currentPoint + perpendicular * thickness, color));
			m_trailStrip.append(sf::Vertex(currentPoint - perpendicular * thickness, color));
		}
		target.draw(m_trailStrip, states);
	}
}

void Agent::drawDebug(sf::RenderTarget& target) const
{
	if (m_visualState == AgentVisualState::DYING)
	{
		return;
	}

	//debug detection circle.
	sf::CircleShape debugCircle = m_detectionCircle;
	debugCircle.setPosition(getPosition());
	target.draw(debugCircle);

	sf::Vertex velocityLine[] = {
		sf::Vertex(getPosition(), sf::Color::Blue),
		sf::Vertex(getPosition() + m_velocity, sf::Color::Blue)
	};
	target.draw(velocityLine, 2, sf::PrimitiveType::Lines);

	//drawing of individual steering forces
	for (const auto& forcePair : m_debugForces)
	{

		sf::Color color = sf::Color::White;
		switch (forcePair.first)
		{
		case SEEK:       color = sf::Color::Green; break;
		case SEPARATION: color = sf::Color::Cyan; break;
		case COHESION:   color = sf::Color::Yellow; break;
		case ALIGNMENT:  color = sf::Color::Magenta; break;
		case PURSUE: color = sf::Color::Red; break;
		case EVADE: color = sf::Color::Green; break;
		case OBSTACLE_AVOIDANCE: color = sf::Color(255, 165, 0); break;
		}

		sf::Vertex forceLine[] = {
			sf::Vertex(getPosition(), color),
			sf::Vertex(getPosition() + forcePair.second, color)
		};
		target.draw(forceLine, 2, sf::PrimitiveType::Lines);
	}
}

void Agent::updateVisualsFromState()
{
	const auto& archetype = getArchetype();
	getShape().setScale(sf::Vector2f(archetype.scale, archetype.scale));
	getShape().setOutlineThickness(archetype.outlineThickness);
	getShape().setOutlineColor(archetype.outlineColour);

	bool applyRoleColor = false;
	sf::Color baseColor;
	switch (m_role)
	{
	case AgentRole::PREY:
		baseColor = sf::Color::Green;
		applyRoleColor = true;
		break;
	case AgentRole::PREDATOR:
		baseColor = sf::Color::Red;
		applyRoleColor = true;
		break;
	case AgentRole::NEUTRAL:
	case AgentRole::STAR:
	default:
		applyRoleColor = false;
		break;
	}

	if (applyRoleColor)
	{
		getShape().setFillColor(baseColor * archetype.colourModifier);
	}



	switch (m_visualState)
	{
	case AgentVisualState::PANICKED:
	{
		getShape().setOutlineColor(sf::Color::Yellow);
		getShape().setOutlineThickness(3.0f);
		getShape().setScale(sf::Vector2f(0.8f, 0.8f));
		break;
	}
	default:
		break;
	}
}

void Agent::enableBehaviour(Behaviour steerType, float weight)
{
	std::unique_ptr<SteeringBehaviour> newBehaviour = nullptr;
	
	switch (steerType)
	{
	case SEEK:
		newBehaviour = std::make_unique<Seek>();
		//std::cout << "Seek" << std::endl;
		break;
	case FLEE:
		newBehaviour = std::make_unique<Flee>();
		//std::cout << "Flee" << std::endl;
		break;
	case ARRIVE:
		newBehaviour = std::make_unique<Arrive>();
		//std::cout << "Arrive" << std::endl;
		break;
	case WANDER:
		newBehaviour = std::make_unique<Wander>();
		//std::cout << "Wander" << std::endl;
		break;
	case COHESION:
		newBehaviour = std::make_unique<Cohesion>();
		//std::cout << "Cohesion" << std::endl;
		break;
	case ALIGNMENT:
		newBehaviour = std::make_unique<Alignment>();
		//std::cout << "Alignment" << std::endl;
		break;
	case SEPARATION:
		newBehaviour = std::make_unique<Separation>();
		break;
		//std::cout << "Seperation" << std::endl;
	case SEARCH:
		//newBehaviour = std::make_unique<Search>();
		break;
	case OBSTACLE_AVOIDANCE:
		newBehaviour = std::make_unique<ObstacleAvoidance>();
		//std::cout << "OBSt" << std::endl;
		break;
	case EVADE:
		newBehaviour = std::make_unique<Evade>();
		//std::cout << "Evade" << std::endl;
		break;
	case PURSUE:
		newBehaviour = std::make_unique<Pursuit>();
		//std::cout << "PURsue" << std::endl;
		break;
	default:
		std::cerr << "Unknown steering behaviour type for no target!" << std::endl;
		return;
	}

	if (newBehaviour)
	{
		newBehaviour->m_weight = weight;
		newBehaviour->m_isActive = true;
		m_behaviours.push_back(std::move(newBehaviour));
	}

	else
	{
		std::cerr << "Unknown steering behaviour type for no target!" << std::endl;
	}
}

void Agent::enableBehaviour(Behaviour steerType)
{
	std::unique_ptr<SteeringBehaviour> newBehaviour = nullptr;

	switch (steerType)
	{
	case SEEK:
		newBehaviour = std::make_unique<Seek>();
		//std::cout << "Seek" << std::endl;
		break;
	case FLEE:
		newBehaviour = std::make_unique<Flee>();
		//std::cout << "Flee" << std::endl;
		break;
	case ARRIVE:
		newBehaviour = std::make_unique<Arrive>();
		//std::cout << "Arrive" << std::endl;
		break;
	case WANDER:
		newBehaviour = std::make_unique<Wander>();
		//std::cout << "Wander" << std::endl;
		break;
	case COHESION:
		newBehaviour = std::make_unique<Cohesion>();
		//std::cout << "Cohesion" << std::endl;
		break;
	case ALIGNMENT:
		newBehaviour = std::make_unique<Alignment>();
		//std::cout << "Alignment" << std::endl;
		break;
	case SEPARATION:
		newBehaviour = std::make_unique<Separation>();
		break;
		//std::cout << "Seperation" << std::endl;
	case SEARCH:
		//newBehaviour = std::make_unique<Search>();
		break;
	case OBSTACLE_AVOIDANCE:
		newBehaviour = std::make_unique<ObstacleAvoidance>();
		//std::cout << "OBSt" << std::endl;
		break;
	case EVADE:
		newBehaviour = std::make_unique<Evade>();
		//std::cout << "Evade" << std::endl;
		break;
	case PURSUE:
		newBehaviour = std::make_unique<Pursuit>();
		//std::cout << "PURsue" << std::endl;
		break;
	case AVOID_SCREEN_BOUNDS:
		newBehaviour = std::make_unique<AvoidScreenBounds>();
		break;
	case ATTRACTION:
		newBehaviour = std::make_unique<Attraction>();
		break;
	default:
		std::cerr << "Unknown steering behaviour type for no target!" << std::endl;
		return;
	}

	if (newBehaviour)
	{
		newBehaviour->m_isActive = true;
		m_behaviours.push_back(std::move(newBehaviour));
	}

	else
	{
		std::cerr << "Unknown steering behaviour type for no target!" << std::endl;
	}
}

void Agent::setBehaviourActive(Behaviour type, bool isActive)
{
	for (const auto& behaviour : m_behaviours)
	{
		if (behaviour->getType() == type)
		{
			behaviour->m_isActive = isActive;
			return;
		}
	}
}

void Agent::setBehaviourWeight(Behaviour type, float weight)
{
	for (const auto& behaviour : m_behaviours)
	{
		if (behaviour->getType() == type)
		{
			behaviour->m_weight = weight;
			return;
		}
	}
	std::cerr << "Unknown steering behaviour type for setting weight!" << std::endl;
}

bool Agent::isWithinDistance(const sf::Vector2f& targetPos, float radius) const
{
	return Math::magnitudeSq(getPosition() - targetPos) < (radius * radius);
}

Agent* Agent::findClosestAgentWithRole(AgentRole role, const std::vector<Agent*>& allAgents, const std::vector<IObstacle*>& obstacles)
{
	Agent* closest = nullptr;
	float closestDistSq = m_targetDetectionRadius * m_targetDetectionRadius;

	//if (role == AgentRole::PREY)
	//	std::cout << "closestDist = " << closestDistSq << std::endl;

	for (Agent* other : allAgents)
	{

		if (other == this || other->getRole() != role || other->getVisualState() == AgentVisualState::DYING)
		{
			continue;
		}

		float distSq = Math::magnitudeSq(getPosition() - other->getPosition());


		if (distSq < closestDistSq)
		{
			if (World::isLineOfSightClear(getPosition(), other->getPosition(), obstacles))
			{
				closestDistSq = distSq;
				closest = other;
			}
		}
	}
	return closest;
}

sf::Vector2f Agent::getVelocity() const
{
	return m_velocity;
}

void Agent::setVelocity(const sf::Vector2f& velocity)
{
	m_velocity = velocity;
	if (Math::magnitude(m_velocity) > m_maxSpeed)
	{
		m_velocity = Math::normalize(m_velocity) * m_maxSpeed;
	}
}

void Agent::decelerate(float decelerationFactor)
{
	if (Math::magnitude(m_velocity) <= 0.1f)
	{
		return;
	}

	m_velocity *= decelerationFactor;
}

BoundingCircle Agent::getCollisionBounds() const
{
	float scaledRadius = m_shape.getRadius() * m_shape.getScale().x;
	return { getPosition(), scaledRadius };
}

sf::FloatRect Agent::getObstacleBounds() const
{
	return m_shape.getGlobalBounds();
}

void Agent::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	drawTrail(target, states);

	drawBody(target, states);
}

void Agent::drawGravityCircle(sf::RenderTarget& target) const
{
	if (m_role == AgentRole::STAR)
	{
		target.draw(m_gravityCircle, sf::BlendAdd);
	}
}