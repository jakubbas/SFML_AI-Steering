#pragma once
#include <SFML/Graphics.hpp>
#include "ICollideable.h"
#include "IObstacle.h"

class World;


class Entity : public sf::Drawable, public sf::Transformable, public ICollideable, public IObstacle
{
public:
    virtual ~Entity() = default;

    virtual void update(sf::Time dt, World& world) = 0;
};