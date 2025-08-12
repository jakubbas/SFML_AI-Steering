#include "App.h"
#include <string>
#include <sstream>
#include <cstdlib> 
#include <ctime>
#include <iostream>

App::App()
    : m_window(sf::VideoMode({ 1920, 1080 }), "Steering Sandbox"),
    m_enforceScreenBounds(false),
    m_isDebugVisible(false)
{
    m_window.setFramerateLimit(60);
    m_camera = std::make_unique<Camera>(m_window);
    m_toolbox = std::make_unique<Toolbox>();
    setupUi(); 
}

App::~App() = default;

void App::setupUi()
{
    m_placementPreviewShape.setRadius(16.f);
    m_placementPreviewShape.setOrigin(sf::Vector2f(16.f, 16.f));
    m_placementPreviewShape.setFillColor(sf::Color::Transparent);

    m_obstaclePreviewShape.setSize({50.f, 50.f});
    m_obstaclePreviewShape.setOrigin(sf::Vector2f(25.f, 25.f));
    m_obstaclePreviewShape.setFillColor(sf::Color::Transparent);
}

void App::run()
{
    sf::Clock clock;
    while (m_window.isOpen())
    {
        processEvents();

        if (m_toolbox && m_toolbox->isOpen())
        {
            ToolboxAction action = m_toolbox->handleEvents();
            handleToolboxAction(action);
        }

        update(clock.restart());
        render();

        if (m_toolbox && m_toolbox->isOpen()) {
            m_toolbox->render(m_placementMode, m_isPlacingObstacle);
        }
    }
}

void App::handleToolboxAction(ToolboxAction action)
{
    if (action == ToolboxAction::NONE) {
        return;
    }

    if (action == ToolboxAction::SPAWN_PREDATOR_APEX)
    {
        if (m_placementMode.has_value() && m_placementMode.value() == AgentClass::PREDATOR_APEX) 
        {
            m_placementMode = std::nullopt;
            m_placementPreviewShape.setFillColor(sf::Color::Transparent);
        }
        else {
            m_placementMode = AgentClass::PREDATOR_APEX;
            const auto& archetype = ArchetypeDB::archetypes[AgentClass::PREDATOR_APEX];
            m_placementPreviewShape.setScale(sf::Vector2f(archetype.scale, archetype.scale));
            sf::Color previewColor = archetype.colourModifier;
            //transparetnt alpha
            previewColor.a = 100;
            m_placementPreviewShape.setFillColor(previewColor);
        }
    }

    else if (action == ToolboxAction::SPAWN_PREY_FOLLOWER)
    {
        if (m_placementMode.has_value() && m_placementMode.value() == AgentClass::PREY_FOLLOWER) 
        {
            m_placementMode = std::nullopt;
            m_placementPreviewShape.setFillColor(sf::Color::Transparent);
        }
        else 
        {
            m_placementMode = AgentClass::PREY_FOLLOWER;
            const auto& archetype = ArchetypeDB::archetypes[AgentClass::PREY_FOLLOWER];
            m_placementPreviewShape.setScale(sf::Vector2f(archetype.scale, archetype.scale));
            sf::Color previewColor = archetype.colourModifier;
            previewColor.a = 100;
            m_placementPreviewShape.setFillColor(previewColor);
        }
    }

    else if (action == ToolboxAction::SPAWN_OBSTACLE)
    {
        m_isPlacingObstacle = !m_isPlacingObstacle;

        if (m_isPlacingObstacle) {
            m_placementMode = std::nullopt;
            m_placementPreviewShape.setFillColor(sf::Color::Transparent);
            sf::Color previewColor(128, 128, 128, 100);
            m_obstaclePreviewShape.setFillColor(previewColor);
        }
        else {
            m_obstaclePreviewShape.setFillColor(sf::Color::Transparent);
        }
    }

    else if (action == ToolboxAction::SPAWN_STAR)
    {
        auto togglePlacement = [&](AgentClass mode) {
            if (m_placementMode.has_value() && m_placementMode.value() == mode) {
                m_placementMode = std::nullopt;
                m_placementPreviewShape.setFillColor(sf::Color::Transparent);
            }
            else {
                m_placementMode = mode;
                const auto& archetype = ArchetypeDB::archetypes[mode];
                m_placementPreviewShape.setScale(sf::Vector2f(archetype.scale, archetype.scale));
                sf::Color previewColor = archetype.colourModifier;
                previewColor.a = 100;
                m_placementPreviewShape.setFillColor(previewColor);
            }
            };

        togglePlacement(AgentClass::AGENT_STAR);
    }

    else if (action == ToolboxAction::SPAWN_PLANET)
    {
        auto togglePlacement = [&](AgentClass mode) {
            if (m_placementMode.has_value() && m_placementMode.value() == mode) {
                m_placementMode = std::nullopt;
                m_placementPreviewShape.setFillColor(sf::Color::Transparent);
            }
            else {
                m_placementMode = mode;
                const auto& archetype = ArchetypeDB::archetypes[mode];
                m_placementPreviewShape.setScale(sf::Vector2f(archetype.scale, archetype.scale));
                sf::Color previewColor = archetype.colourModifier;
                previewColor.a = 100;
                m_placementPreviewShape.setFillColor(previewColor);
            }
            };
        togglePlacement(AgentClass::AGENT_PLANET);
    }

    else if (action == ToolboxAction::TOGGLE_DEBUG) {
        m_isDebugVisible = !m_isDebugVisible;
    }

    if (action == ToolboxAction::SPAWN_PREDATOR_APEX || action == ToolboxAction::SPAWN_PREY_FOLLOWER) {
        m_isPlacingObstacle = false;
        m_obstaclePreviewShape.setFillColor(sf::Color::Transparent);
    }
}

void App::processEvents()
{
    while (const auto& event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            m_window.close();

        m_camera->handleEvent(*event);

        if (event->is<sf::Event::MouseButtonPressed>())
        {
            const auto* mouseEvent = event->getIf<sf::Event::MouseButtonPressed>();
            if (mouseEvent && mouseEvent->button == sf::Mouse::Button::Right)
            {
                sf::Vector2f worldPos = m_window.mapPixelToCoords(mouseEvent->position, m_camera->getView());

                if (m_placementMode.has_value())
                {
                    if (m_placementMode.value() == AgentClass::PREDATOR_APEX) {
                        m_world.createPredator(worldPos, m_placementMode.value());
                    }
                    else if (m_placementMode.value() == AgentClass::PREY_FOLLOWER) {
                        m_world.createPrey(worldPos, m_placementMode.value());
                    }

                    else if (m_placementMode.value() == AgentClass::AGENT_STAR) {
                        m_world.createStarAgent(worldPos);
                    }
                    else if (m_placementMode.value() == AgentClass::AGENT_PLANET) {
                        m_world.createPlanetAgent(worldPos);
                    }
                }
                else if (m_isPlacingObstacle)
                {
                    m_world.createObstacle(worldPos, { 50.f, 50.f });
                }
            }
        }
    }
}

void App::update(sf::Time dt)
{
    sf::Vector2f mouseTarget = m_window.mapPixelToCoords(sf::Mouse::getPosition(m_window), m_camera->getView());
    sf::FloatRect cameraBounds = m_camera->getBounds();

    if (m_placementMode.has_value()) 
    {
        m_placementPreviewShape.setPosition(mouseTarget);
    }

    else if (m_isPlacingObstacle) 
    {
        m_obstaclePreviewShape.setPosition(mouseTarget);
    }


    m_world.update(dt, mouseTarget, cameraBounds, m_enforceScreenBounds);

    m_camera->update(dt);
}

void App::render()
{
    if (m_world.getCurrentGameMode() == GameMode::STAR)
        m_window.clear(sf::Color::Black);
    else
        m_window.clear(sf::Color(50, 50, 80));

    m_camera->applyView();
    m_world.draw(m_window, m_isDebugVisible);



    if (m_placementMode.has_value()) {
        m_window.draw(m_placementPreviewShape);
    }

    else if (m_isPlacingObstacle) 
    {
        m_window.draw(m_obstaclePreviewShape);
    }

    m_window.setView(m_window.getDefaultView());

    m_window.display();
}





