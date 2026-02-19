#pragma once

#include <memory>

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

#include "../utils/ResourceManager.h"
#include "../states/IGameState.h"

class Game 
{
private:
	sf::RenderWindow m_window;
	sf::Clock clock;

	ResourceManager m_resources;

	std::unique_ptr<IGameState> m_currentState;

	//System Functions
	void processEvent();
	void update(float dt);
	void render();

public:
	Game();
	void run();
};