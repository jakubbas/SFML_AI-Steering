#pragma once

enum class GameMode {
    STAR,
    PREDATOR_PREY,
    SCULPTOR
};

enum class AgentRole {
    NEUTRAL,
    PREY,
    PREDATOR,
    STAR
};

enum class AgentVisualState {
    NORMAL,
    PANICKED,
    DYING
};

enum Behaviour {
    SEEK, FLEE, ARRIVE, WANDER,
    COHESION, ALIGNMENT, SEPARATION,
    OBSTACLE_AVOIDANCE, PURSUE, EVADE,
    SEARCH, AVOID_SCREEN_BOUNDS, ATTRACTION
};