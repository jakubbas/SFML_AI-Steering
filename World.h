#pragma once
#include <vector>
#include <memory>
#include <SFML/Graphics.hpp>
#include "Gamemode.h" 

#include "Agent.h"      
#include "BoxObstacle.h" 
#include "AgentArchetypes.h"

class ICollideable;
class IObstacle;

class World
{
public:
    World();
    void PVP_MakeWorld1();
    void PVP_MakeWorld2();
    void PVP_MakeWorld3();
    void PVP_MakeWorld4();
    void SCULPT_MakeWorld1();

    static bool isLineOfSightClear(sf::Vector2f start, sf::Vector2f end, const std::vector<IObstacle*>& obstacles);
    void STAR_MakeWorld1();
    void update(sf::Time dt, const sf::Vector2f& mouseTarget, const sf::FloatRect& cameraBounds, bool enforceBounds);
    void draw(sf::RenderTarget& target, bool drawDebug) const;

    const std::vector<std::unique_ptr<Agent>>& getAgents() const; 
    Agent* createAgent(const sf::Vector2f& position);
    void createObstacle(const sf::Vector2f& position, const sf::Vector2f& size);
    //void configureObstacle(BoxObstacle& obstacle, const sf::Vector2f& position, const sf::Vector2f& size);
    GameMode getCurrentGameMode() const { return m_currentGameMode; }
    const std::vector<IObstacle*>& getObstaclePointers() const { return m_obstaclePointers; }
    const std::vector<Agent*>& getAgentPointers() const { return m_agentPointers; }
    const sf::FloatRect& getCameraBounds() const { return m_cameraBounds; }
    const bool trailEnabled() const { return m_trailEnabled; }
    sf::Vector2f& getMouseTarget() { return m_mouseTarget; }
    Agent* createPredator(const sf::Vector2f& position, AgentClass archetype);
    void createPrey(const sf::Vector2f& position, AgentClass archetype);



    //River
    float getRiverTopY() const { return m_riverTopY; }
    float getRiverHeight() const { return m_riverHeight; }
    void createPlanetAgent(const sf::Vector2f& position);
    void createStarAgent(const sf::Vector2f& position);


private:
    void checkCollisions();
    void enforceBounds(const sf::FloatRect& bounds);

    void createRiverAgent(const sf::Vector2f& position, sf::Vector2f* seekTarget);
    sf::Vector2f m_sculptorSeekTarget;

    //void configurePredator(Agent* predator, AgentClass archetype);
    //void configurePrey(Agent* prey, AgentClass archetype);
    GameMode m_currentGameMode;
    sf::Vector2f m_mouseTarget;
    #include "Agent.h"
    #include "BoxObstacle.h"

    std::vector<std::unique_ptr<Agent>> m_agents;
	std::vector<Agent*> m_agentPointers;

    std::vector<BoxObstacle> m_obstacles;

    std::vector<ICollideable*> m_collidables;
    std::vector<IObstacle*> m_obstaclePointers;
    
    sf::FloatRect m_cameraBounds;

    bool m_trailEnabled;

    //River
    float m_riverTopY;
    float m_riverHeight;
};

