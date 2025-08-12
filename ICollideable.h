#pragma once
#include <SFML/System/Vector2.hpp>

struct BoundingCircle
{
    sf::Vector2f position;
    float radius;
};

class ICollideable
{
public:
    virtual ~ICollideable() = default;
    virtual BoundingCircle getCollisionBounds() const = 0;
};