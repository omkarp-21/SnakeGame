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
	m_baseResolution = { 800, 600 };

	m_hasPendingStateChange = true;
	m_pendingStateChange = std::make_unique<MenuState>(*this, m_resources);
	changeState();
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
		if (m_hasPendingStateChange) changeState();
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
		else if (const auto* resized = event->getIf<sf::Event::Resized>())
		{
			sf::FloatRect visibleArea({ 0.f, 0.f }, sf::Vector2f(resized->size));
			sf::View view(visibleArea);
			
			m_window.setView(view);

			std::cout << "New width: " << resized->size.x << std::endl;
			std::cout << "New height: " << resized->size.y << std::endl;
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
	m_window.clear();
	m_currentState->render(m_window);
	m_window.display();
}

void Game::changeState()
{
	m_currentState = std::move(m_pendingStateChange);
	m_hasPendingStateChange = false;
}

void Game::requestStateChange(StateId id)
{
	m_hasPendingStateChange = true;
	switch (id)
	{
	case Game::Menu:
		m_pendingStateChange = std::make_unique<MenuState>(*this, m_resources);
		break;

	case Game::Play:
		m_pendingStateChange = std::make_unique<PlayState>(*this, m_resources);
		break;

	case Game::GameOver:
		m_pendingStateChange = std::make_unique<GameOverState>(*this, m_resources);
		break;
	}
}

void Game::requestQuit()
{
	std::cout << "Closing Window..." << std::endl;
	m_window.close();
}

ResourceManager& Game::getResources()
{
	return m_resources;
}

sf::Vector2f Game::getBaseResolution()
{
	return sf::Vector2f(m_baseResolution.x, m_baseResolution.y);
}