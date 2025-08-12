#pragma once

#include <SFML/System.hpp>

namespace Math
{
	inline float magnitude(const sf::Vector2f& vector)
	{
		return std::sqrt(vector.x * vector.x + vector.y * vector.y);
	}

	inline float magnitudeSq(const sf::Vector2f& vector)
	{
		return (vector.x * vector.x) + (vector.y * vector.y);
	}

	inline sf::Vector2f normalize(const sf::Vector2f& vector)
	{
		float length = magnitude(vector);
		if (length == 0.0f)
			return { 0.0f, 0.0f }; 
		return { vector.x / length, vector.y / length };
	}

	inline float DotProduct(const sf::Vector2f& lhs, const sf::Vector2f& rhs)
	{
		return (lhs.x * rhs.x) + (lhs.y * rhs.y);
	}

	//returns radians
	inline float angle(const sf::Vector2f& lhs, const sf::Vector2f& rhs)
	{
		sf::Vector2f normalizedLhs = normalize(lhs);
		sf::Vector2f normalizedRhs = normalize(rhs);

		float dot = std::clamp(DotProduct(normalizedLhs, normalizedRhs), -1.0f, 1.0f);

		float angle = std::acos(dot);

		return angle;
	}

	//needs input degrees
	inline sf::Vector2f rotateVector(const sf::Vector2f& vector, const float angle)
		{
		float radians = angle * (3.14159265358979323846f / 180.0f);

		float newX = vector.x * std::cos(radians) - vector.y * std::sin(radians);
		float newY = vector.x * std::sin(radians) + vector.y * std::cos(radians);

		sf::Vector2f rotatedVector(newX, newY);
		return rotatedVector;
	}

	inline sf::Vector2f rotateVectorAroundPoint(const sf::Vector2f& originVector, const sf::Vector2f& pointVector, const float angle)
	{
		sf::Vector2f localOffset = originVector - pointVector;
		sf::Vector2f rotatedOffset = rotateVector(localOffset, angle);
		sf::Vector2f newVector = pointVector + rotatedOffset;
		return newVector;
	}

}