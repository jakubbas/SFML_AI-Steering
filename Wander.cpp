#include "Wander.h"

Wander::Wander()
    : m_radius(2.0f),
    m_distance(4.0f),   
    m_jitter(0.4f),   
    m_wanderTarget(m_radius, 0.f),
    m_currentState(WanderState::WANDERING), 
    m_minWanderDuration(sf::seconds(0.5f)),
    m_maxWanderDuration(sf::seconds(3.0f)),
    m_minWaitDuration(sf::seconds(0.8f)),
    m_maxWaitDuration(sf::seconds(3.0f)) 
{
    calculateNewDuration();
}

void Wander::calculateNewDuration()
{
    static std::random_device rd;
    static std::mt19937 gen(rd());

    if (m_currentState == WanderState::WANDERING)
    {
        std::uniform_real_distribution<float> dist(m_minWanderDuration.asSeconds(), m_maxWanderDuration.asSeconds());
        m_currentDuration = sf::seconds(dist(gen));
    }
    else
    {
        std::uniform_real_distribution<float> dist(m_minWaitDuration.asSeconds(), m_maxWaitDuration.asSeconds());
        m_currentDuration = sf::seconds(dist(gen));
    }
}


sf::Vector2f Wander::calculate(const Agent& agent, const std::vector<Agent*>&, const std::vector<IObstacle*>& obstacles, const sf::FloatRect& bounds)
{
    switch(m_currentState) {
        case WanderState::WANDERING:
        {
            if (m_timer.getElapsedTime() > m_currentDuration)
            {
                m_currentState = WanderState::WAITING;
                m_timer.restart();
                calculateNewDuration();
                return {};
            }

            static std::random_device rd;
            static std::mt19937 gen(rd());
            static std::uniform_real_distribution<float> dist(-1.f, 1.f);

            m_wanderTarget += sf::Vector2f(dist(gen) * m_jitter, dist(gen) * m_jitter);
            m_wanderTarget = Math::normalize(m_wanderTarget) * m_radius;

            //center of circle in front of agent
            sf::Vector2f circleCenter = agent.getVelocity();
            if (Math::magnitudeSq(circleCenter) == 0.f) {
                circleCenter = { 1.f, 0.f }; //if agent still
            }
            circleCenter = Math::normalize(circleCenter) * m_distance;

            sf::Vector2f heading = Math::normalize(agent.getVelocity());
            if (Math::magnitudeSq(heading) == 0.f) heading = { 1.f, 0.f };

            sf::Transform transform;
            float angleInDegrees = atan2(heading.y, heading.x) * (180.f / 3.14159f);

            transform.rotate(sf::degrees(angleInDegrees));

            sf::Vector2f worldTarget = agent.getPosition() + circleCenter + transform.transformPoint(m_wanderTarget);

            sf::Vector2f desiredVelocity = Math::normalize(worldTarget - agent.getPosition()) * agent.getMaxSpeed();

            return desiredVelocity - agent.getVelocity();
        }
        case WanderState::WAITING:
        {

        
            if (m_timer.getElapsedTime() > m_currentDuration)
            {
                m_currentState = WanderState::WANDERING;
                m_timer.restart();
                calculateNewDuration();
            }
            return {};
        }

	}
    return {};
}