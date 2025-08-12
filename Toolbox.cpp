#include "Toolbox.h"
#include <iostream>

Toolbox::Toolbox()
    : m_window(sf::VideoMode({ 300, 600 }), "Toolbox")
{
    m_window.setFramerateLimit(60);
    if (!m_font.openFromFile("arial.ttf")) {
        std::cerr << "Toolbox Error: Failed to load font 'arial.ttf'!" << std::endl;
    }
    setupUI();

}

void Toolbox::setupUI()
{
    m_spawnApexButton.setSize({ 280.f, 40.f });
    m_spawnApexButton.setPosition({ 10.f, 10.f });
    m_spawnApexButton.setFillColor(sf::Color(80, 20, 20));

    m_spawnApexText = std::make_unique<sf::Text>(m_font,"Spawn Predator",16u);
    m_spawnApexText->setPosition({ 20.f, 20.f });
    m_spawnApexText->setFillColor(sf::Color::White);

    //

    m_debugButton.setSize({ 280.f, 40.f });
    m_debugButton.setPosition({ 10.f, 60.f });
    m_debugButton.setFillColor(sf::Color(20, 80, 20));

    m_debugButtonText = std::make_unique<sf::Text>(m_font, "Toggle Debug View", 16u);
    m_debugButtonText->setPosition({ 20.f, 70.f });
    m_debugButtonText->setFillColor(sf::Color::White);

    //

    m_spawnPreyButton.setSize({ 280.f, 40.f });
    m_spawnPreyButton.setPosition({ 10.f, 110.f }); 
    m_spawnPreyButton.setFillColor(sf::Color(20, 20, 80));

    m_spawnPreyText = std::make_unique<sf::Text>(m_font, "Spawn Prey", 16u);
    m_spawnPreyText->setPosition({ 20.f, 120.f });
    m_spawnPreyText->setFillColor(sf::Color::White);

    //

    m_spawnObstacleButton.setSize({ 280.f, 40.f });
    m_spawnObstacleButton.setPosition({ 10.f, 160.f });
    m_spawnObstacleButton.setFillColor(sf::Color(80, 80, 80));

    m_spawnObstacleText = std::make_unique<sf::Text>(m_font, "Spawn Obstacle", 16u);
    m_spawnObstacleText->setPosition({ 20.f, 170.f });
    m_spawnObstacleText->setFillColor(sf::Color::White);

    //

    m_spawnStarButton.setSize({ 280.f, 40.f });
    m_spawnStarButton.setPosition({ 10.f, 210.f }); 
    m_spawnStarButton.setFillColor(sf::Color(100, 100, 20));

    m_spawnStarText = std::make_unique<sf::Text>(m_font, "Spawn Star", 16u);
    m_spawnStarText->setPosition({ 20.f, 220.f });
    m_spawnStarText->setFillColor(sf::Color::White);

    //
    m_spawnPlanetButton.setSize({ 280.f, 40.f });
    m_spawnPlanetButton.setPosition({ 10.f, 260.f }); 
    m_spawnPlanetButton.setFillColor(sf::Color(50, 70, 90));

    m_spawnPlanetText = std::make_unique<sf::Text>(m_font, "Spawn Planet", 16u);
    m_spawnPlanetText->setPosition({ 20.f, 270.f });
    m_spawnPlanetText->setFillColor(sf::Color::White);
}

bool Toolbox::isOpen() const
{
    return m_window.isOpen();
}

ToolboxAction Toolbox::handleEvents()
{
    while (const auto& event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }

        //Ccheck for button clicks
        if (event->is<sf::Event::MouseButtonPressed>())
        {
            const auto* mouseEvent = event->getIf<sf::Event::MouseButtonPressed>();
            sf::Vector2f mousePos = m_window.mapPixelToCoords(mouseEvent->position);

            if (m_spawnApexButton.getGlobalBounds().contains(mousePos))
            {
                return ToolboxAction::SPAWN_PREDATOR_APEX;
            }

            if (m_debugButton.getGlobalBounds().contains(mousePos))
            {
                return ToolboxAction::TOGGLE_DEBUG;
            }

            if (m_spawnPreyButton.getGlobalBounds().contains(mousePos))
            {
                return ToolboxAction::SPAWN_PREY_FOLLOWER;
            }

            if (m_spawnObstacleButton.getGlobalBounds().contains(mousePos))
            {
                return ToolboxAction::SPAWN_OBSTACLE;
            }

            if (m_spawnStarButton.getGlobalBounds().contains(mousePos))
            {
                return ToolboxAction::SPAWN_STAR;
            }

            if (m_spawnPlanetButton.getGlobalBounds().contains(mousePos))
            {
                return ToolboxAction::SPAWN_PLANET;
            }

        }
    }
    return ToolboxAction::NONE;
}

void Toolbox::render(std::optional<AgentClass> activeMode, bool isPlacingObstacle)
{
    m_window.clear(sf::Color(30, 30, 30));

    if (activeMode.has_value() && activeMode.value() == AgentClass::PREDATOR_APEX) 
    {
        m_spawnApexButton.setFillColor(sf::Color(130, 40, 40));
    }
    else 
    {
        m_spawnApexButton.setFillColor(sf::Color(80, 20, 20));
    }

    //

    if (activeMode.has_value() && activeMode.value() == AgentClass::PREY_FOLLOWER) {
        m_spawnPreyButton.setFillColor(sf::Color(40, 40, 130)); 
    }
    else 
    {
        m_spawnPreyButton.setFillColor(sf::Color(20, 20, 80));
    }

    //

    if (isPlacingObstacle) 
    {
        m_spawnObstacleButton.setFillColor(sf::Color(130, 130, 130));
    }
    else 
    {
        m_spawnObstacleButton.setFillColor(sf::Color(80, 80, 80));
    }

    //

    if (activeMode.has_value() && activeMode.value() == AgentClass::AGENT_STAR) {
        m_spawnStarButton.setFillColor(sf::Color(150, 150, 40));
    }

    else 
    {
        m_spawnStarButton.setFillColor(sf::Color(100, 100, 20));
    }

    //

    if (activeMode.has_value() && activeMode.value() == AgentClass::AGENT_PLANET) {
        m_spawnPlanetButton.setFillColor(sf::Color(70, 90, 140)); 
    }

    else 
    {
        m_spawnPlanetButton.setFillColor(sf::Color(50, 70, 90));
    }

    //

    m_window.draw(m_spawnStarButton);
    if (m_spawnStarText) 
    { 
        m_window.draw(*m_spawnStarText);
    }

    m_window.draw(m_spawnPlanetButton);
    if (m_spawnPlanetText) 
    {
        m_window.draw(*m_spawnPlanetText); 
    }

    m_window.draw(m_spawnPreyButton);
    if (m_spawnPreyText) {
        m_window.draw(*m_spawnPreyText);
    }
    m_window.draw(m_spawnApexButton);
    if (m_spawnApexText) { 
        m_window.draw(*m_spawnApexText);
    }

    m_window.draw(m_debugButton);
    if (m_debugButtonText) {
        m_window.draw(*m_debugButtonText);
    }

    m_window.draw(m_spawnObstacleButton);
    if (m_spawnObstacleText) {
        m_window.draw(*m_spawnObstacleText);
    }

    m_window.display();
}