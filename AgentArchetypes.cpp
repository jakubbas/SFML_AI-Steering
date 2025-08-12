#include "AgentArchetypes.h"

static std::map<AgentClass, AgentArchetype> createArchetypes() {
    std::map<AgentClass, AgentArchetype> archetypes;
    // --- PREDATOR ARCHETYPES ---

    archetypes[AgentClass::PREDATOR_TANK] = {
            .maxSpeed = 280.f,
            .maxForce = 200.f,
            .detectionRadius = 250.f,
            .scale = 1.1f,
            .outlineThickness = 1.f,
            .outlineColour = sf::Color::Black,
            .colourModifier = sf::Color(200, 50, 50),
            .behaviourWeights = {
                { PURSUE, 10.0f },
                { WANDER, 0.2f },
                { SEPARATION, 0.5f },
                { OBSTACLE_AVOIDANCE, 10.0f },
                { AVOID_SCREEN_BOUNDS, 2.5f}
            }
    };

    archetypes[AgentClass::PREDATOR_AGILE] = {
    .maxSpeed = 420.f,
    .maxForce = 480.f, 
    .detectionRadius = 220.f,
    .scale = 0.9f,  
    .outlineThickness = 1.f,
    .outlineColour = sf::Color::Black,
    .colourModifier = sf::Color(255, 60, 60),
    .behaviourWeights = {
        { PURSUE, 1.5f },
        { WANDER, 0.5f },
        { OBSTACLE_AVOIDANCE, 10.0f },
        { AVOID_SCREEN_BOUNDS, 4.5f }
    }
    };

    archetypes[AgentClass::PREDATOR_APEX] = {
    .maxSpeed = 500.f,
    .maxForce = 1000.f,
    .detectionRadius = 350.f,
    .scale = 1.25f,
    .outlineThickness = 2.f,
    .outlineColour = sf::Color::Yellow, 
    .colourModifier = sf::Color(150, 0, 200), 
    .behaviourWeights = {
        { PURSUE, 3.0f },
        { WANDER, 1.f },
        { OBSTACLE_AVOIDANCE, 10.0f },
        { AVOID_SCREEN_BOUNDS, 4.0f }
    }
    };

    archetypes[AgentClass::PREDATOR_SCOUT] = {
    .maxSpeed = 550.f, 
    .maxForce = 300.f, 
    .detectionRadius = 450.f,
    .scale = 0.8f,
    .outlineThickness = 1.f,
    .outlineColour = sf::Color::Black,
    .colourModifier = sf::Color(255, 120, 120), 
    .behaviourWeights = {
        { PURSUE, 1.0f }, 
        { WANDER, 1.5f }, 
        { OBSTACLE_AVOIDANCE, 3.0f },
        { AVOID_SCREEN_BOUNDS, 5.0f }
    }
    };

    archetypes[AgentClass::PREDATOR_FRIENDLY] = {
    .maxSpeed = 300.f,
    .maxForce = 250.f,
    .detectionRadius = 300.f,
    .scale = 1.3f,
    .outlineThickness = 2.f,
    .outlineColour = sf::Color::Cyan,
    .colourModifier = sf::Color(100, 100, 255), 
    .behaviourWeights = {
            { PURSUE, 999.0f},
            { WANDER, 1.0f },
            { SEPARATION, 1.5f },
            { OBSTACLE_AVOIDANCE, 10.0f }, 
            { AVOID_SCREEN_BOUNDS, 5.0f }
        }
    };

    // --- PREY ARCHETYPES ---
    archetypes[AgentClass::PREY_SKITTISH] = {
        .maxSpeed = 400.f,
        .maxForce = 450.f, 
        .detectionRadius = 220.f,
        .scale = 0.4f, 
        .outlineThickness = 2.f,
        .outlineColour = sf::Color(200, 200, 200, 100),
        .colourModifier = sf::Color(150, 255, 150),
        .behaviourWeights = {
            { EVADE, 2.5f },
            { SEPARATION, 1.8f },
            { ALIGNMENT, 0.1f },
            { COHESION, 0.1f },
            { WANDER, 0.65f },
            { OBSTACLE_AVOIDANCE, 10.0f },
            { AVOID_SCREEN_BOUNDS, 5.0f}
        }
    };

    archetypes[AgentClass::PREY_FOLLOWER] = {
        .maxSpeed = 330.f,
        .maxForce = 300.f,
        .detectionRadius = 200.f,
        .scale = 1.0f,
        .outlineThickness = 1.f,
        .outlineColour = sf::Color::Black,
        .colourModifier = sf::Color::White,
        .behaviourWeights = {
            { EVADE, 1.5f },
            { SEPARATION, 1.2f },
            { ALIGNMENT, 1.0f },
            { COHESION, 0.7f },
            { WANDER, 1.0f },
            { OBSTACLE_AVOIDANCE, 10.0f },
            { AVOID_SCREEN_BOUNDS, 5.0f}
        }
    };

    archetypes[AgentClass::PREY_BULKY] = {
    .maxSpeed = 250.f, 
    .maxForce = 150.f,
    .detectionRadius = 200.f,
    .scale = 1.2f,    
    .outlineThickness = 2.f,
    .outlineColour = sf::Color::Black,
    .colourModifier = sf::Color(50, 150, 50),
    .behaviourWeights = {
        { EVADE, 1.0f },
        { SEPARATION, 3.0f },
        { ALIGNMENT, 1.5f },
        { COHESION, 0.5f }, 
        { WANDER, 0.8f },
        { OBSTACLE_AVOIDANCE, 10.0f },
        { AVOID_SCREEN_BOUNDS, 5.0f }
    }
    };

    // --- OTHER ARCHETYPES ---

    archetypes[AgentClass::AGENT_RIVER] = {
    .maxSpeed = 1000.0f,
    .maxForce = 15000.f,
    .detectionRadius = 300.0f,
    .scale = 2.0f,
    .outlineThickness = 1.f,
    .outlineColour = sf::Color(150, 200, 255),
    .colourModifier = sf::Color(150, 200, 255),
    .trailThickness = 1.0f,
    .behaviourWeights = {
        { SEEK, 3.0f },               
        { ALIGNMENT, 1.0f },       
        { SEPARATION, 1.5f },        
        { COHESION, 0.3f },          
        { FLEE, 5.0f },
        { OBSTACLE_AVOIDANCE, 10.0f }
    }
    };

    archetypes[AgentClass::AGENT_PLANET] = {
    .maxSpeed = 450.f,              
    .maxForce = 900.f,               
    .detectionRadius = 10000.f,   
    .scale = 0.7f,
    .outlineThickness = 0.f,
    .colourModifier = sf::Color(200, 220, 255),
    .trailThickness = 1.2f,
    .dragCoefficient = 0.2f,
    .behaviourWeights = {
        { ATTRACTION, 1000.0f }
    }
    };

    archetypes[AgentClass::AGENT_STAR] = {
    .maxSpeed = 20.f,   
    .maxForce = 10.f,
    .detectionRadius = 500.f,
    .scale = 1.5f,
    .outlineThickness = 3.f,
    .outlineColour = sf::Color(255, 255, 150, 100),
    .colourModifier = sf::Color::White,
        .trailThickness = 0.f,
    .behaviourWeights = {}
    };

    return archetypes;
};

std::map<AgentClass, AgentArchetype> ArchetypeDB::archetypes = createArchetypes();