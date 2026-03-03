#pragma once

#include <memory>
#include <random>

#include "IGameState.h"
#include "../core/IGameContext.h"
#include "../utils/ResourceManager.h"
#include "../entities/Snake.h"
#include "../entities/Food.h"

class PlayState : public IGameState
{
private:
	sf::Font& m_font;

	IGameContext& m_context;
	ResourceManager& m_resources;

	unsigned int m_gridWidth;
	unsigned int m_gridHeight;
	unsigned int m_cellSize;
	sf::Vector2f m_gridOffset;

	std::unique_ptr<Snake> m_snake;
	std::unique_ptr<Food> m_food;

	unsigned int m_score;
	bool m_isPaused;

	float m_moveTimer;
	float m_moveInterval;

	std::mt19937 m_rng;

	// Collision Functions
	void checkWallCollision();
	void checkSelfCollision();
	void checkFoodCollision();

	// Helper Functions
	void drawGridLines(sf::RenderWindow& window);
	void drawSnake(sf::RenderWindow& window);
	void drawFood(sf::RenderWindow& window);

public:
	PlayState(IGameContext& context, ResourceManager& resources);
	void handleEvent(const sf::Event& event);
	void update(float dt);
	void render(sf::RenderWindow& window);
};