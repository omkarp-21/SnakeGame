#include <iostream>
#include <optional>

#include "Game.h"
#include "../states/MenuState.h"

Game::Game() 
	: m_window(sf::VideoMode({ 800,600 }), "SnakeGame")
{
	m_currentState = std::make_unique<MenuState>(*this, m_resources);
}

void Game::run()
{
	float dt = 0;
	while (m_window.isOpen())
	{
		dt = clock.restart().asSeconds();
		ProcessEvent();
		Update(dt);
		Render();
	}
}

void Game::ProcessEvent()
{
	while (const std::optional<sf::Event> event = m_window.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			std::cout << "Closing Window..." << std::endl;
			m_window.close();
		}
		m_currentState->handleEvent(*event);
	}
}

void Game::Update(float dt)
{
	m_currentState->update(dt);
}

void Game::Render()
{
	m_currentState->render(m_window);
}