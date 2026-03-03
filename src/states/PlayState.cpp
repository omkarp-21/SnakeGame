#include <algorithm>
#include <iostream>
#include <cmath>
#include <ctime>

#include <SFML/Graphics.hpp>

#include "PlayState.h"

PlayState::PlayState(IGameContext& context, ResourceManager& resources)
	: m_context(context), m_resources(resources), m_font(resources.getFont()), m_moveTimer(0), m_moveInterval(0.15f), m_isPaused(false), m_score(0)
{
	std::random_device rd;
	m_rng = std::mt19937(rd());

	m_gridWidth = 20;
	m_gridHeight = 20;

	sf::Vector2f baseResolution = m_context.getBaseResolution();
	unsigned int hudHeight = 80;
	unsigned int playableWidth = baseResolution.x;
	unsigned int playableHeight = baseResolution.y - hudHeight;
	m_cellSize = floor(std::min(playableWidth / m_gridWidth, playableHeight / m_gridHeight));
	
	unsigned int gridPixelWidth = m_cellSize * m_gridWidth;
	unsigned int gridPixelHeight = m_cellSize * m_gridHeight;

	m_gridOffset = { (playableWidth - gridPixelWidth) / 2.0f, (playableHeight - gridPixelHeight) / 2.0f + hudHeight };

	std::cout << playableWidth << ' ' << playableHeight << '\n';
	std::cout << m_cellSize << '\n';
	std::cout << gridPixelWidth << ' ' << gridPixelHeight << '\n';
	std::cout << m_gridOffset.x << ' ' << m_gridOffset.y << '\n';

	m_snake = std::make_unique<Snake>(sf::Vector2i(m_gridWidth / 2, m_gridHeight / 2));
	m_food = std::make_unique<Food>(sf::Vector2i(m_gridWidth, m_gridHeight));
	m_food->spawnFood(m_rng);
}

void PlayState::handleEvent(const sf::Event& event)
{
	// Keypress Events
	const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
	if (!keyPressed)
		return;
	if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
	{
		m_snake->setDirection({ 0, -1 });
	}
	else if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
	{
		m_snake->setDirection({ 0, 1 });
	}
	else if (keyPressed->scancode == sf::Keyboard::Scancode::Left)
	{
		m_snake->setDirection({ -1, 0 });
	}
	else if (keyPressed->scancode == sf::Keyboard::Scancode::Right)
	{
		m_snake->setDirection({ 1, 0 });
	}
	else if (keyPressed->scancode == sf::Keyboard::Scancode::P)
	{
		m_isPaused = !m_isPaused;
	}
	else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
	{
		m_context.requestStateChange(IGameContext::Menu);
	}
}

void PlayState::update(float dt)
{
	if (m_isPaused) return;

	m_moveTimer += dt;
	while (m_moveTimer >= m_moveInterval)
	{
		m_snake->move();

		// Collisions
		checkWallCollision();
		checkSelfCollision();
		checkFoodCollision();

		m_moveTimer -= m_moveInterval;
	}
}

void PlayState::render(sf::RenderWindow& window)
{
	drawGridLines(window);
	drawFood(window);
	drawSnake(window);
}

void PlayState::drawGridLines(sf::RenderWindow& window)
{
	sf::VertexArray vLines(sf::PrimitiveType::Lines, 42);
	sf::VertexArray hLines(sf::PrimitiveType::Lines, 42);

	// Vertical Lines
	for (int x = 0; x < 21; ++x)
	{
		float pixelX = m_gridOffset.x + x * m_cellSize;
		float startY = m_gridOffset.y;
		float endY = m_gridOffset.y + m_gridHeight * m_cellSize;
		vLines[ 2 * x ].position = sf::Vector2f(pixelX, startY);
		vLines[2 * x].color = sf::Color::White;
		vLines[2 * x + 1].position = sf::Vector2f(pixelX, endY);
		vLines[2 * x + 1].color = sf::Color::White;
	}

	// Horizontal Lines
	for (int y = 0; y < 21; ++y)
	{
		float pixelY = m_gridOffset.y + y * m_cellSize;
		float startX = m_gridOffset.x;
		float endX = m_gridOffset.x + m_gridWidth * m_cellSize;
		hLines[2 * y].position = sf::Vector2f(startX, pixelY);
		hLines[2 * y].color = sf::Color::White;
		hLines[2 * y + 1].position = sf::Vector2f(endX, pixelY);
		hLines[2 * y + 1].color = sf::Color::White;
	}

	window.draw(vLines);
	window.draw(hLines);
}

void PlayState::drawFood(sf::RenderWindow& window)
{
	sf::Vector2i foodLoc = m_food->getLocation();
	sf::RectangleShape rect;

	float pixelX = m_gridOffset.x + foodLoc.x * m_cellSize;
	float pixelY = m_gridOffset.y + foodLoc.y * m_cellSize;
	rect.setPosition({ pixelX, pixelY });
	rect.setSize({ m_cellSize * 1.0f, m_cellSize * 1.0f });
	rect.setFillColor(sf::Color::Red);
	window.draw(rect);
}

void PlayState::drawSnake(sf::RenderWindow& window)
{
	std::deque<sf::Vector2i> snakeBody = m_snake->getBody();
	sf::RectangleShape rect;
	for (sf::Vector2i& cell : snakeBody)
	{
		float pixelX = m_gridOffset.x + cell.x * m_cellSize;
		float pixelY = m_gridOffset.y + cell.y * m_cellSize;
		rect.setPosition({ pixelX, pixelY });
		rect.setSize({ m_cellSize * 1.0f, m_cellSize * 1.0f });
		rect.setFillColor(sf::Color::Green);
		window.draw(rect);
	}
}

void PlayState::checkWallCollision()
{
	sf::Vector2i snakeHead = m_snake->getHeadPosition();
	if (snakeHead.x < 0 || snakeHead.x >= m_gridWidth || snakeHead.y < 0 || snakeHead.y >= m_gridHeight)
	{
		m_context.requestStateChange(IGameContext::GameOver);
	}
}

void PlayState::checkSelfCollision()
{
	sf::Vector2i snakeHead = m_snake->getHeadPosition();
	std::deque<sf::Vector2i> snakeBody = m_snake->getBody();
	int ct = 0;
	for (sf::Vector2i& cell : snakeBody)
	{
		if (snakeHead == cell) ct++;
	}
	if (ct >= 2)
	{
		m_context.requestStateChange(IGameContext::GameOver);
	}
}

void PlayState::checkFoodCollision()
{
	sf::Vector2i snakeHead = m_snake->getHeadPosition();
	std::deque<sf::Vector2i> snakeBody = m_snake->getBody();
	sf::Vector2i foodLoc = m_food->getLocation();

	if (snakeHead == foodLoc)
	{
		m_snake->grow();
		m_food->spawnFood(m_rng);
		foodLoc = m_food->getLocation();
		while (true)
		{
			bool spawnedOnSnake = false;
			for (sf::Vector2i& cell : snakeBody)
			{
				if (foodLoc == cell)
				{
					spawnedOnSnake = true;
					break;
				}
			}
			if (spawnedOnSnake)
			{
				m_food->spawnFood(m_rng);
				foodLoc = m_food->getLocation();
			}
			else break;
		}
	}
}