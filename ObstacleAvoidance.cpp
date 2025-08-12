#include "ObstacleAvoidance.h"
#include "Agent.h" 
#include "IObstacle.h" 
#include "Math.h"
#include <limits>

sf::Vector2f getRectCenter(const sf::FloatRect& rect)
{
    return rect.position + (rect.size / 2.0f);
}

sf::Vector2f ObstacleAvoidance::calculate(const Agent& agent,
    const std::vector<Agent*>&,
    const std::vector<IObstacle*>& obstacles, const sf::FloatRect& bounds)
{
    if (Math::magnitude(agent.getVelocity()) < 0.1f)
    {
        return {};
    }

    float feelerLength = agent.getRadius() + Math::magnitude(agent.getVelocity()) * 0.7f;
    sf::Vector2f feelerEnd = agent.getPosition() + Math::normalize(agent.getVelocity()) * feelerLength;

    IObstacle* closestObstacle = nullptr;
    float closestDist = std::numeric_limits<float>::max();

    for (IObstacle* obstacle : obstacles)
    {
        ICollideable* collidable = dynamic_cast<ICollideable*>(obstacle);

        if (collidable)
        {
            BoundingCircle originalBounds = collidable->getCollisionBounds();
            float agentRadius = agent.getRadius();

            float dangerRadius = originalBounds.radius + agentRadius;

            if (Math::magnitudeSq(feelerEnd - originalBounds.position) < (dangerRadius * dangerRadius))
            {
                float dist = Math::magnitude(agent.getPosition() - originalBounds.position);
                if (dist < closestDist)
                {
                    closestDist = dist;
                    closestObstacle = obstacle;
                }
            }
        }
    }

    if (closestObstacle)
    {
        ICollideable* collideable = dynamic_cast<ICollideable*>(closestObstacle);

        if (collideable)
        {
            sf::Vector2f obstacleCenter = collideable->getCollisionBounds().position;
            sf::Vector2f heading = Math::normalize(agent.getVelocity());
            sf::Vector2f toObstacle = obstacleCenter - agent.getPosition();
            float projection = Math::DotProduct(toObstacle, heading);

            sf::Vector2f lateralForce = (projection * heading) - toObstacle;
            float strength = 1.0f + (feelerLength - projection) / feelerLength;

            if (Math::magnitudeSq(lateralForce) > 0.0001f)
            {
                return Math::normalize(lateralForce) * strength;
            }
            else 
            {
                sf::Vector2f sideStep = { -heading.y, heading.x };
                return sideStep * strength;
            }

        }
        
    }

    return {};
}