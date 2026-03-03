#include "Snake.h"

Snake::Snake(sf::Vector2i startPos)
{
	m_direction = { 0, 1 };
	m_nextDirection = { 0,1 };
	m_body.push_front(startPos);
}

void Snake::move()
{
	grow();
	m_body.pop_back();
}

void Snake::grow()
{
	sf::Vector2i head = getHeadPosition();
	m_body.push_front({ head.x + m_nextDirection.x, head.y + m_nextDirection.y });
}

void Snake::setDirection(sf::Vector2i newDirection)
{
	if (newDirection * -1 == m_direction) return;
	m_nextDirection = newDirection;
}

std::deque<sf::Vector2i> Snake::getBody()
{
	return m_body;
}

sf::Vector2i Snake::getHeadPosition()
{
	return m_body.front();
}