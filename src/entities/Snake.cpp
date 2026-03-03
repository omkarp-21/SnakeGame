#include "Snake.h"

Snake::Snake(sf::Vector2i startPos)
{
	m_direction = { 1, 0 };
	m_nextDirection = { 1, 0 };
	m_body.push_front(startPos);
	m_shouldGrow = false;
}

void Snake::move()
{
	m_direction = m_nextDirection;
	sf::Vector2i head = getHeadPosition();
	m_body.push_front({ head.x + m_direction.x, head.y + m_direction.y });
	if (!m_shouldGrow)
	{
		m_body.pop_back();
	}
	else m_shouldGrow = false;

}

void Snake::grow()
{
	m_shouldGrow = true;
}

void Snake::setDirection(sf::Vector2i newDirection)
{
	if (newDirection.x * -1 == m_direction.x && newDirection.y * -1 == m_direction.y) return;
	m_nextDirection = newDirection;
}

std::deque<sf::Vector2i>& Snake::getBody()
{
	return m_body;
}

sf::Vector2i Snake::getHeadPosition()
{
	return m_body.front();
}