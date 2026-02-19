#include <iostream>
#include <optional>
#include <utility>

#include "Game.h"
#include "../states/MenuState.h"
#include "../states/PlayState.h"
#include "../states/GameOverState.h"

Game::Game() 
	: m_window(sf::VideoMode({ 800,600 }), "SnakeGame")
{
	requestStateChange(Game::Menu);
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

void Game::changeState(std::unique_ptr<IGameState> newState)
{
	m_currentState = std::move(newState);
}

void Game::requestStateChange(StateId id)
{
	switch (id)
	{
	case Game::Menu:
		m_currentState = std::make_unique<MenuState>(*this, m_resources);
		break;

	case Game::Play:
		m_currentState = std::make_unique<PlayState>(*this, m_resources);
		break;

	case Game::GameOver:
		m_currentState = std::make_unique<GameOverState>(*this, m_resources);
		break;
	}

}

ResourceManager& Game::getResources()
{
	return m_resources;
}