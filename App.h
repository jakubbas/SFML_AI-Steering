#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <optional>
#include "World.h"
#include "Camera.h"
#include "Toolbox.h"
#include "AgentArchetypes.h"
class App
{
public:
    App();
    ~App();
    void run();

    void handleToolboxAction(ToolboxAction action);

private:
    void processEvents();
    void update(sf::Time dt);
    void render();
    void setupUi();

    sf::RenderWindow m_window;
    std::unique_ptr<Camera> m_camera;
    std::unique_ptr<Toolbox> m_toolbox;
    World m_world;

    //sf::Font m_font;
    //std::unique_ptr<sf::Text> m_debugButtonText;
    //sf::RectangleShape m_debugButton;
    bool m_isDebugVisible;
    bool m_enforceScreenBounds;

    std::optional<AgentClass> m_placementMode;
    sf::CircleShape m_placementPreviewShape;
    bool m_isPlacingObstacle = false;
    sf::RectangleShape m_obstaclePreviewShape;
};