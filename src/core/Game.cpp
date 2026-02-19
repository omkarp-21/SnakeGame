#include <iostream>
#include <optional>

#include "Game.h"

Game::Game()
{

}

void Game::run()
{
	float dt = clock.restart().asSeconds();
	processEvent();
	update(dt);
	render();
}

void Game::processEvent()
{
	while (m_window.isOpen())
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
}

void Game::update(float dt)
{
	m_currentState->update(dt);
}

void Game::render()
{
	m_currentState->render(m_window);
}