#pragma once
#include <SFML/System/Vector2.hpp>
class ITargetable {

public:
	virtual ~ITargetable() = default;

	virtual sf::Vector2f getTargetPosition() const = 0; 

};
