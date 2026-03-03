#pragma once
#include <deque>

#include <SFML/System.hpp>

class Snake
{
	std::deque<sf::Vector2i> m_body;
	sf::Vector2i m_direction;
	sf::Vector2i m_nextDirection;

public:
	void move();
	void grow();
	void setDirection(sf::Vector2i newDirection);
	std::deque<sf::Vector2i> getBody();
	sf::Vector2i getHeadPosition();
};