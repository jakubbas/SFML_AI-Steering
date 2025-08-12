#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "AgentArchetypes.h"
enum class ToolboxAction {
    NONE,
    SPAWN_OBSTACLE,
    SPAWN_PREDATOR_APEX,
    SPAWN_PREY_FOLLOWER,
    TOGGLE_TRAILS,
    TOGGLE_DEBUG,
    SPAWN_STAR,  
    SPAWN_PLANET  
};

class Toolbox
{
public:
    Toolbox();

    ToolboxAction handleEvents();
    void render(std::optional<AgentClass> activeMode, bool isPlacingObstacle);
    bool isOpen() const;

private:
    void setupUI();

    sf::RenderWindow m_window;
    sf::Font m_font;

    sf::RectangleShape m_spawnApexButton;
    std::unique_ptr<sf::Text> m_spawnApexText;

    sf::RectangleShape m_debugButton;
    std::unique_ptr<sf::Text> m_debugButtonText;

    sf::RectangleShape m_spawnPreyButton;
    std::unique_ptr<sf::Text> m_spawnPreyText;

    sf::RectangleShape m_spawnObstacleButton;
    std::unique_ptr<sf::Text> m_spawnObstacleText;

    sf::RectangleShape m_spawnStarButton;
    std::unique_ptr<sf::Text> m_spawnStarText;
    sf::RectangleShape m_spawnPlanetButton;
    std::unique_ptr<sf::Text> m_spawnPlanetText;
};