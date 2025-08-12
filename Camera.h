#pragma once
#include <SFML/Graphics.hpp>

class Agent;

class Camera
{
public:
	const sf::View& getView() const { return m_view; }
	explicit Camera(sf::RenderWindow& window);
	void update(sf::Time dt);
	void handleEvent(const sf::Event& event);

	void applyView(); //before drawing world objects

	void applyDefaultView(); //before ui

	void setTarget(Agent* target);

	sf::FloatRect getBounds() const;

private:
	sf::View m_view;
	sf::RenderWindow& m_window;
	Agent* m_target;
	float m_followSpeed;
};