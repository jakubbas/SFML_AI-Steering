#include "World.h"
#include <cstdlib> 
#include <ctime>
#include <iostream>
#include "Math.h"

World::World()
{
    //game mode setup
    srand(static_cast<unsigned int>(time(NULL)));
    m_currentGameMode = GameMode::PREDATOR_PREY;
    if (m_currentGameMode == GameMode::PREDATOR_PREY)
        PVP_MakeWorld4();

    else if (m_currentGameMode == GameMode::SCULPTOR)
    {
        SCULPT_MakeWorld1();
    }

    else if (m_currentGameMode == GameMode::STAR)
    {
        STAR_MakeWorld1();
    }

    m_trailEnabled = true;
    
    m_agentPointers.clear();
    m_obstaclePointers.clear();
    m_collidables.clear();

    m_agentPointers.reserve(m_agents.size());
    m_obstaclePointers.reserve(m_obstacles.size());
    m_collidables.reserve(m_agents.size() + m_obstacles.size());

    for (const auto& agentPtr : m_agents) {
        m_agentPointers.push_back(agentPtr.get());
        m_collidables.push_back(agentPtr.get());
    }
    for (BoxObstacle& obstacle : m_obstacles) {
        m_obstaclePointers.push_back(&obstacle);
        m_collidables.push_back(&obstacle);
    }
}

void World::PVP_MakeWorld1()
{
    createObstacle({ 1000.f, 0.f }, { 80.f, 600.f });
    createObstacle({ 1000.f, 1080.f - 200.f }, { 80.f, 600.f });
    createObstacle({ 1800.f, 400.f }, { 400.f, 80.f });
    createObstacle({ 400.f, 200.f }, { 200.f, 80.f });
    createObstacle({ 400.f, 880.f }, { 200.f, 80.f });

    createPredator({ 850.f, 300.f }, AgentClass::PREDATOR_AGILE);
    createPredator({ 850.f, 780.f }, AgentClass::PREDATOR_AGILE);
    createPredator({ 300.f, 400.f }, AgentClass::PREDATOR_TANK);
    createPredator({ 300.f, 680.f }, AgentClass::PREDATOR_TANK);
    createPredator({ 150.f, 540.f }, AgentClass::PREDATOR_APEX);

    int numPrey = 40;
    for (int i = 0; i < numPrey; ++i) {
        float x = 2400.f + (rand() % 400 - 200); 
        float y = 540.f + (rand() % 500 - 250);

        AgentClass preyType;
        if (i < 25) preyType = AgentClass::PREY_FOLLOWER;
        else if (i < 35) preyType = AgentClass::PREY_BULKY;
        else preyType = AgentClass::PREY_SKITTISH;

        createPrey({ x, y }, preyType);
    }
}

void World::PVP_MakeWorld2()
{
    // --- OBSTACLES: Scattered Rock Formations ---
    // Central rock cluster
    createObstacle({ 1800.f, 900.f }, { 150.f, 400.f });
    createObstacle({ 2050.f, 1000.f }, { 300.f, 150.f });

    // Top-left formations
    createObstacle({ 500.f, 400.f }, { 400.f, 100.f });
    createObstacle({ 600.f, 600.f }, { 100.f, 300.f });

    // Bottom-right formations
    createObstacle({ 3000.f, 1800.f }, { 100.f, 300.f });
    createObstacle({ 3200.f, 1700.f }, { 300.f, 100.f });
    createObstacle({ 3300.f, 1900.f }, { 200.f, 200.f });

    // --- PREY HERDS ---
    // Helper lambda to create a herd around a central point
    auto createHerd = [&](sf::Vector2f center, int numBulky, int numFollowers, int numSkittish, float radius) {
        // Create Bulky leaders first
        for (int i = 0; i < numBulky; ++i) {
            float x = center.x + (rand() % (int)(2 * radius) - radius);
            float y = center.y + (rand() % (int)(2 * radius) - radius);
            createPrey({ x, y }, AgentClass::PREY_BULKY);
        }
        // Create Followers
        for (int i = 0; i < numFollowers; ++i) {
            float x = center.x + (rand() % (int)(2 * radius) - radius);
            float y = center.y + (rand() % (int)(2 * radius) - radius);
            createPrey({ x, y }, AgentClass::PREY_FOLLOWER);
        }
        // Create Skittish
        for (int i = 0; i < numSkittish; ++i) {
            float x = center.x + (rand() % (int)(2 * radius) - radius);
            float y = center.y + (rand() % (int)(2 * radius) - radius);
            createPrey({ x, y }, AgentClass::PREY_SKITTISH);
        }
        };

    // Herd 1: The Western Plains herd
    createHerd({ 800.f, 1200.f }, 2, 10, 5, 300.f);

    // Herd 2: The Northern Ridge herd
    createHerd({ 3000.f, 600.f }, 1, 8, 8, 250.f);

    // Herd 3: The Southern Oasis herd (a larger group)
    createHerd({ 1000.f, 1900.f }, 3, 15, 7, 400.f);

    // --- PREDATORS ---
    // A pair of agile predators hiding near the central rocks
    createPredator({ 1900.f, 1200.f }, AgentClass::PREDATOR_AGILE);
    createPredator({ 2000.f, 850.f }, AgentClass::PREDATOR_AGILE);

    // A lone apex predator surveying the open fields on the right
    createPredator({ 3500.f, 1200.f }, AgentClass::PREDATOR_APEX);

    // Two tank predators patrolling the far left
    createPredator({ 300.f, 800.f }, AgentClass::PREDATOR_TANK);
    createPredator({ 400.f, 1500.f }, AgentClass::PREDATOR_TANK);

    // A scout predator roaming the top edge of the map
    createPredator({ 1500.f, 200.f }, AgentClass::PREDATOR_SCOUT);
}

void World::PVP_MakeWorld3()
{
    createPredator({ 800.f, 800.f }, AgentClass::PREDATOR_FRIENDLY);
    createPredator({ 3000.f, 1600.f }, AgentClass::PREDATOR_FRIENDLY);


    int numPrey = 800;
    float worldWidth = 1920.f * 2.5f;
    float worldHeight = 1080.f * 2.5f;

    for (int i = 0; i < numPrey; ++i) {
        float x = static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / worldWidth));
        float y = static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / worldHeight));

        AgentClass preyType;
        int typeRoll = rand() % 100;
        if (typeRoll < 50) { 
            preyType = AgentClass::PREY_FOLLOWER;
        }
        else if (typeRoll < 85) { 
            preyType = AgentClass::PREY_SKITTISH;
        }
        else { 
            preyType = AgentClass::PREY_BULKY;
        }

        createPrey({ x, y }, preyType);
    }
}

void World::PVP_MakeWorld4()
{
    float viewCenterX = 1920.f / 2.f;
    float viewCenterY = 1080.f / 2.f;

    createPredator({ viewCenterX, viewCenterY }, AgentClass::PREDATOR_TANK);


    int numPrey = 600;
    float worldWidth = 1920.f * 2.0f;
    float worldHeight = 1080.f * 2.0f;
    float minX = viewCenterX - (worldWidth / 2.f);
    float minY = viewCenterY - (worldHeight / 2.f);

    for (int i = 0; i < numPrey; ++i)
    {
        float x = minX + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / worldWidth));
        float y = minY + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / worldHeight));

        AgentClass preyType;
        if (rand() % 100 < 80)
        {
            preyType = AgentClass::PREY_FOLLOWER;
        }
        else 
        {
            preyType = AgentClass::PREY_BULKY;
        }
        createPrey({ x, y }, preyType);
    }
}

void World::SCULPT_MakeWorld1()
{
    m_sculptorSeekTarget = { 20000.f, 540.f };

    int numAgents = 1200; 

    float worldWidth = 3840.f;
    float riverHeight = 300.f;

    float startX = 960.f - (worldWidth / 2.f) - 400.f;
    float startY = 540.f - (riverHeight / 2.f);
    m_riverTopY = startY;
    m_riverHeight = riverHeight;

    for (int i = 0; i < numAgents; ++i) {
        float x = startX + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / worldWidth));
        float y = startY + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / riverHeight));
        createRiverAgent({ x, y }, &m_sculptorSeekTarget);
    }
}

void World::STAR_MakeWorld1()
{
    /*int numPlanets = 150;
    float spawnRadius = 1200.f; 

    for (int i = 0; i < numPlanets; ++i)
    {
        float angle = static_cast<float>(rand()) / static_cast<float>(RAND_MAX) * 2.f * 3.14159f;
        float radius = static_cast<float>(rand()) / static_cast<float>(RAND_MAX) * spawnRadius;
        float x = 960.f + cos(angle) * radius;
        float y = 540.f + sin(angle) * radius;
        createPlanetAgent({ x, y });
    }*/
}
void World::update(sf::Time dt, const sf::Vector2f& mouseTarget, const sf::FloatRect& cameraBounds, bool enforceBounds)
{
    m_cameraBounds = cameraBounds;
    m_mouseTarget = mouseTarget;

    for (const auto& agentPtr : m_agents) {
        agentPtr->update(dt, *this);
    }


    //rebuild the pointer list only if it has been  changed.
    auto numRemoved = std::erase_if(m_agents, [](const std::unique_ptr<Agent>& agentPtr) {
        return agentPtr->isReadyForRemoval();
        });
    //only ran if something removed.
    if (numRemoved > 0)
    {
        m_agentPointers.clear();
        m_obstaclePointers.clear();
        m_collidables.clear();

        for (const auto& agentPtr : m_agents) {
            m_agentPointers.push_back(agentPtr.get());
            m_collidables.push_back(agentPtr.get());
        }
        for (BoxObstacle& obstacle : m_obstacles) {
            m_obstaclePointers.push_back(&obstacle);
            m_collidables.push_back(&obstacle);
        }
    }


    checkCollisions();

    if (enforceBounds) {
        this->enforceBounds(cameraBounds);
    }
}

void World::draw(sf::RenderTarget& target, bool drawDebug) const
{
    for (const auto& obstacle : m_obstacles) {
        target.draw(obstacle);
    }

    for (const auto& agentPtr : m_agents) {
        agentPtr->drawGravityCircle(target);
    }
    for (const auto& agentPtr : m_agents) {
        agentPtr->drawTrail(target, {});
    }
    for (const auto& agentPtr : m_agents) {
        agentPtr->drawBody(target, {});
        if (drawDebug)
        {
            agentPtr->drawDebug(target);
        }
    }
}

const std::vector<std::unique_ptr<Agent>>& World::getAgents() const
{
    return m_agents;
}

bool World::isLineOfSightClear(sf::Vector2f start, sf::Vector2f end, const std::vector<IObstacle*>& obstacles)
{
    sf::Vector2f direction = end - start;
    sf::FloatRect lineBounds(start, direction);

    for (const IObstacle* obstacle : obstacles)
    {
        if (obstacle->getObstacleBounds().findIntersection(lineBounds))
        {
            return false;
        }
    }
    return true;
}

void World::checkCollisions()
{
    for (size_t i = 0; i < m_collidables.size(); ++i) {
        for (size_t j = i + 1; j < m_collidables.size(); ++j) {
            ICollideable* objA = m_collidables[i];
            ICollideable* objB = m_collidables[j];

            BoundingCircle boundsA = objA->getCollisionBounds();
            BoundingCircle boundsB = objB->getCollisionBounds();

            sf::Vector2f vecBetween = boundsB.position - boundsA.position;
            float distSq = Math::magnitudeSq(vecBetween);
            float sumRadii = boundsA.radius + boundsB.radius;

            if (distSq < (sumRadii * sumRadii))
            {
                float distance = sqrt(distSq);

                if (distance < 0.0001f) {
                    continue;
                }

                sf::Vector2f normal = vecBetween / distance; //col direction
                float overlap = sumRadii - distance;


                Agent* agentA = dynamic_cast<Agent*>(objA);
                Agent* agentB = dynamic_cast<Agent*>(objB);

                if (agentA && agentB) {

                    if (agentA->getRole() == AgentRole::PREDATOR && agentB->getRole() == AgentRole::PREY)
                    {
                        agentB->beginDying();
                    }

                    else if (agentB->getRole() == AgentRole::PREDATOR && agentA->getRole() == AgentRole::PREY)
                    {
                        agentA->beginDying();
                    }

                    else if (agentA->getRole() == AgentRole::STAR && agentB->getRole() == AgentRole::NEUTRAL) {
                        agentB->beginDying();
                    }

                    else if (agentB->getRole() == AgentRole::STAR && agentA->getRole() == AgentRole::NEUTRAL) {
                        agentA->beginDying();
                    }

                    agentA->move(-normal * (overlap / 2.0f));
                    agentB->move(normal * (overlap / 2.0f));

                    sf::Vector2f rv = agentB->getVelocity() - agentA->getVelocity();


                    float velAlongNormal = (rv.x * normal.x) + (rv.y * normal.y);

                    if (velAlongNormal > 0) {
                        continue;
                    }

                    float bounce = 0.8f;

                    //Calculate impulse
                    float j = -(1 + bounce) * velAlongNormal;
                    j /= (1 / agentA->getMass()) + (1 / agentB->getMass());

                    //Impulse
                    sf::Vector2f impulse = j * normal;
                    agentA->setVelocity(agentA->getVelocity() - (1 / agentA->getMass()) * impulse);
                    agentB->setVelocity(agentB->getVelocity() + (1 / agentB->getMass()) * impulse);

                }

                else
                {
                    Agent* agent = agentA ? agentA : agentB;

                    if (agentA) {
                        normal = -normal;
                    }

                    if (agent)
                    {
                        agent->move(normal * overlap);

                        sf::Vector2f vel = agent->getVelocity();
                        float dot = Math::DotProduct(vel, normal);
                        if (dot > 0) 
                        { 
                            agent->setVelocity(vel - normal * dot);
                        }
                    }
                }

               

            }
        }
    }
}

void World::enforceBounds(const sf::FloatRect & bounds)
{
    for (const auto& agentPtr : m_agents)
    {
        sf::Vector2f pos = agentPtr->getPosition();
        sf::Vector2f vel = agentPtr->getVelocity();
        float radius = agentPtr->getRadius();

        sf::Vector2f boundsPos = bounds.position;
        sf::Vector2f boundsSize = bounds.size;

        //Check horizontal bounds
        if (pos.x - radius < boundsPos.x)
        {
            //Clamp position and dampen velocity into the wall
            pos.x = boundsPos.x + radius;
            vel.x = 0;
        }
        else if (pos.x + radius > boundsPos.x + boundsSize.x)
        {
            pos.x = boundsPos.x + boundsSize.x - radius;
            vel.x = 0;
        }

        //Check vertical bounds
        if (pos.y - radius < boundsPos.y)
        {
            pos.y = boundsPos.y + radius;
            vel.y = 0;
        }
        else if (pos.y + radius > boundsPos.y + boundsSize.y)
        {
            pos.y = boundsPos.y + boundsSize.y - radius;
            vel.y = 0;
        }

        agentPtr->setPosition(pos);
        agentPtr->setVelocity(vel);
    }
}

Agent* World::createAgent(const sf::Vector2f& position)
{
    auto newAgent = std::make_unique<Agent>();
    newAgent->setPosition(position);

    Agent* agentPtr = newAgent.get();

    m_agents.push_back(std::move(newAgent));

    m_collidables.push_back(agentPtr);
    m_agentPointers.push_back(agentPtr);

    return agentPtr;
}

void World::createObstacle(const sf::Vector2f& position, const sf::Vector2f& size)
{
    m_obstacles.emplace_back(position, size);
    BoxObstacle& newObstacle = m_obstacles.back();

    m_obstaclePointers.push_back(&newObstacle);
    m_collidables.push_back(&newObstacle);
}

Agent* World::createPredator(const sf::Vector2f& position, AgentClass archetype) 
{
    Agent* predator = createAgent(position);
    if (!predator)
    {
        return predator;
        std::cerr << "CANNOT RETURN VALID PREDATOR";
    }

    predator->setRole(AgentRole::PREDATOR);
    predator->getShape().setFillColor(sf::Color::Red);

    //everything a predator might have
    predator->enableBehaviour(PURSUE);
    predator->enableBehaviour(WANDER);
    predator->enableBehaviour(SEPARATION);
    predator->enableBehaviour(OBSTACLE_AVOIDANCE);
    predator->enableBehaviour(AVOID_SCREEN_BOUNDS);


    predator->applyArchetype(ArchetypeDB::archetypes[archetype]);

    return predator;
}

void World::createPrey(const sf::Vector2f& position, AgentClass archetype)
{
    Agent* prey = createAgent(position);
    if (!prey) return;

    prey->setRole(AgentRole::PREY);
    prey->getShape().setFillColor(sf::Color::Green);

    //everything a prey might have
    prey->enableBehaviour(EVADE);
    prey->enableBehaviour(SEPARATION);
    prey->enableBehaviour(ALIGNMENT);
    prey->enableBehaviour(COHESION);
    prey->enableBehaviour(WANDER);
    prey->enableBehaviour(OBSTACLE_AVOIDANCE);
    prey->enableBehaviour(AVOID_SCREEN_BOUNDS);

    prey->applyArchetype(ArchetypeDB::archetypes[archetype]);
}

void World::createRiverAgent(const sf::Vector2f& position, sf::Vector2f* seekTarget)
{
    Agent* agent = createAgent(position);
    if (!agent) return;

    agent->setRole(AgentRole::NEUTRAL);
    agent->getShape().setFillColor(ArchetypeDB::archetypes[AgentClass::AGENT_RIVER].colourModifier);

    agent->enableBehaviour(SEEK);
    agent->enableBehaviour(ALIGNMENT);
    agent->enableBehaviour(SEPARATION);
    agent->enableBehaviour(COHESION);
    agent->enableBehaviour(FLEE); 

    agent->applyArchetype(ArchetypeDB::archetypes[AgentClass::AGENT_RIVER]);
    agent->setSeekTarget(seekTarget);
}

void World::createPlanetAgent(const sf::Vector2f& position)
{
    Agent* agent = createAgent(position);
    if (!agent) return;

    agent->setRole(AgentRole::NEUTRAL);
    agent->enableBehaviour(ATTRACTION);
    agent->applyArchetype(ArchetypeDB::archetypes[AgentClass::AGENT_PLANET]);
    agent->setVelocity({ 450.f, 0.f });
    int8_t r = 60 + rand() % 196; 
    int8_t g = 60 + rand() % 196;
    int8_t b = 60 + rand() % 196;
    agent->getShape().setFillColor(sf::Color(r, g, b));
}

void World::createStarAgent(const sf::Vector2f& position)
{
    Agent* agent = createAgent(position);
    if (!agent) return;
    agent->setRole(AgentRole::STAR);
    agent->applyArchetype(ArchetypeDB::archetypes[AgentClass::AGENT_STAR]);
}

Agent* Agent::findClosestStar(const std::vector<Agent*>& allAgents)
{
    Agent* closestStar = nullptr;
    float closestDistSq = -1.0f; 

    for (Agent* other : allAgents)
    {
        if (other->getRole() != AgentRole::STAR) {
            continue;
        }

        float distSq = Math::magnitudeSq(getPosition() - other->getPosition());
        float gravityRadius = other->getDetectionRadius();

        if (distSq < (gravityRadius * gravityRadius))
        {
            if (closestStar == nullptr || distSq < closestDistSq)
            {
                closestDistSq = distSq;
                closestStar = other;
            }
        }
    }
    return closestStar;
}

//void World::configurePredator(Agent* predator, AgentClass archetype)
//{
//    if (!predator) return;
//
//    predator->setRole(AgentRole::PREDATOR);
//    predator->getShape().setFillColor(sf::Color::Red);
//
//    predator->enableBehaviour(PURSUE);
//    predator->enableBehaviour(WANDER);
//    predator->enableBehaviour(SEPARATION);
//    predator->enableBehaviour(OBSTACLE_AVOIDANCE);
//    predator->enableBehaviour(AVOID_SCREEN_BOUNDS);
//
//    predator->applyArchetype(ArchetypeDB::archetypes[archetype]);
//}
//
//void World::configurePrey(Agent* prey, AgentClass archetype)
//{
//    if (!prey) return;
//
//    prey->setRole(AgentRole::PREY);
//    prey->getShape().setFillColor(sf::Color::Green);
//
//    // Enable all the behaviours a prey *might* have
//    prey->enableBehaviour(EVADE);
//    prey->enableBehaviour(SEPARATION);
//    prey->enableBehaviour(ALIGNMENT);
//    prey->enableBehaviour(COHESION);
//    prey->enableBehaviour(WANDER);
//    prey->enableBehaviour(OBSTACLE_AVOIDANCE);
//    prey->enableBehaviour(AVOID_SCREEN_BOUNDS);
//
//    prey->applyArchetype(ArchetypeDB::archetypes[archetype]);
//}

//void World::configureObstacle(BoxObstacle& obstacle, const sf::Vector2f& position, const sf::Vector2f& size)
//{
//    obstacle.getShape().setPosition(position);
//    obstacle.getShape().setSize(size);
//    obstacle.getShape().setFillColor(sf::Color(100, 100, 100));
//}