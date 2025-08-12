#include "BoxObstacle.h"
#include "Math.h"
#include "World.h"

BoxObstacle::BoxObstacle(const sf::Vector2f& position, const sf::Vector2f& size)
{
    m_shape.setPosition(position);
    m_shape.setSize(size);
    m_shape.setFillColor(sf::Color(100, 100, 100));
}


void BoxObstacle::update(sf::Time dt, World& world)
{

}

//for now  its actually a circle for simplicity
BoundingCircle BoxObstacle::getCollisionBounds() const
{
    sf::FloatRect rect = m_shape.getGlobalBounds();

    sf::Vector2f size = rect.size;
    sf::Vector2f position = rect.position;

    sf::Vector2f center = { position.x + size.x / 2.0f, position.y + size.y / 2.0f };

    float radius = Math::magnitude(size / 2.0f);

    return { center, radius };
}

sf::FloatRect BoxObstacle::getObstacleBounds() const
{
    return m_shape.getGlobalBounds();
}

void BoxObstacle::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    states.transform *= getTransform();
    target.draw(m_shape, states);
}