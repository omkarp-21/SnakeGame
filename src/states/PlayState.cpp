#include <algorithm>

#include "PlayState.h"

PlayState::PlayState(IGameContext& context, ResourceManager& resources)
	: m_context(context), m_resources(resources), m_font(resources.getFont())
{
	m_gridWidth = 20;
	m_gridHeight = 20;

	sf::Vector2f baseResolution = m_context.getBaseResolution();
	unsigned int playableWidth, playableHeight; // TODO
	m_cellSize = std::min(0,0);
	m_gridOffset = {1,1};

	std::unique_ptr<Snake> m_snake;
	std::unique_ptr<Food> m_food;

	unsigned int m_score;
	bool m_isPaused;

	float m_moveTimer;
	float m_moveInterval;
}

void PlayState::handleEvent(const sf::Event& event)
{

}

void PlayState::update(float dt)
{

}

void PlayState::render(sf::RenderWindow& window)
{

}