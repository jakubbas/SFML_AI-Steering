#pragma once
#include <SFML/System/Vector2.hpp>
#include <map>
#include "Gamemode.h"
#include <SFML/Graphics/Color.hpp>

struct AgentArchetype {
    //physics
    float maxSpeed;
    float maxForce;
    float detectionRadius;

    //visuals
    float scale = 1.0f;
    float outlineThickness = 0.f;
    sf::Color outlineColour = sf::Color::Transparent;
    sf::Color colourModifier = sf::Color::White;
    float trailThickness = 1.0f;
    float dragCoefficient = 0.0f;
    //behaviours and weights
    std::map<Behaviour, float> behaviourWeights;
};

enum class AgentClass {
    DEFAULT,
    PREDATOR_TANK,
    PREDATOR_AGILE,
    PREDATOR_APEX,
    PREDATOR_FRIENDLY,
    PREDATOR_SCOUT,
    PREY_SKITTISH,
    PREY_FOLLOWER,
    PREY_BULKY,
    AGENT_RIVER,
    AGENT_PLANET,
    AGENT_STAR

};

class ArchetypeDB {
public:
    static std::map<AgentClass, AgentArchetype> archetypes;
};