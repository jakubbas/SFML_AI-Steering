#pragma once
#include "Entity.h"
#include "SFML/Graphics.hpp"
class BoxObstacle : public Entity
{
public:
    explicit BoxObstacle(const sf::Vector2f& position, const sf::Vector2f& size);

    void update(sf::Time dt, World& world) override;
    BoundingCircle getCollisionBounds() const override;
    sf::FloatRect getObstacleBounds() const override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;


private:
    sf::RectangleShape m_shape;
};