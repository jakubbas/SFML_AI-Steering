#pragma once
#include <SFML/Graphics/Rect.hpp>

class IObstacle
{
public:
    virtual ~IObstacle() = default;
    virtual sf::FloatRect getObstacleBounds() const = 0;
};