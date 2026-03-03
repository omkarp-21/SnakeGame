#pragma once

#include <memory>

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

#include "../utils/ResourceManager.h"
#include "../states/IGameState.h"
#include "IGameContext.h"

class Game : public IGameContext
{
private:
	sf::RenderWindow m_window;
	sf::Clock clock;

	ResourceManager m_resources;

	std::unique_ptr<IGameState> m_currentState;

	sf::Vector2f m_baseResolution;

	bool m_hasPendingStateChange;
	std::unique_ptr<IGameState> m_pendingStateChange;

	//System Functions
	void ProcessEvent();
	void Update(float dt);
	void Render();

	//Helper Functions
	void changeState();

public:
	Game();
	void run();
	void requestStateChange(StateId id);
	void requestQuit();
	ResourceManager& getResources();
	sf::Vector2f getBaseResolution();
};