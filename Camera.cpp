#include "Camera.h"
#include "Agent.h"

Camera::Camera(sf::RenderWindow& window)
    : m_window(window), m_target(nullptr), m_followSpeed(2.0f)
{
    m_view = m_window.getDefaultView();
    m_view.zoom(2.0f);
}


//camera center following target
void Camera::update(sf::Time dt)
{
    if (m_target)
    {
        sf::Vector2f currentCenter = m_view.getCenter();
        sf::Vector2f targetPos = m_target->getPosition();

        sf::Vector2f newCenter = currentCenter + (targetPos - currentCenter) * m_followSpeed * dt.asSeconds();
        m_view.setCenter(newCenter);
        
    }
}

void Camera::handleEvent(const sf::Event& event)
{
    if (const auto* mouseWheel = event.getIf<sf::Event::MouseWheelScrolled>())
    {
        sf::Vector2f worldPosBeforeZoom = m_window.mapPixelToCoords(mouseWheel->position, m_view);

        float zoomFactor = (mouseWheel->delta > 0) ? 0.9f : 1.1f;
        m_view.zoom(zoomFactor);

        sf::Vector2f worldPosAfterZoom = m_window.mapPixelToCoords(mouseWheel->position, m_view);

        m_view.setCenter(m_view.getCenter() + (worldPosBeforeZoom - worldPosAfterZoom));
    }
}

void Camera::applyView()
{
    m_window.setView(m_view);
}

void Camera::applyDefaultView()
{
    m_window.setView(m_window.getDefaultView());
}

void Camera::setTarget(Agent* target)
{
    m_target = target;
}


//returns the bounds of the camera view in world coordinates
sf::FloatRect Camera::getBounds() const
{
    sf::Vector2f center = m_view.getCenter();
    sf::Vector2f size = m_view.getSize();

    sf::Vector2f topLeft = center - (size / 2.f);

    return sf::FloatRect(topLeft, size);
}