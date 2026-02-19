#pragma once

#include <vector>

#include <SFML/Graphics.hpp>
#include "IGameState.h"
#include "../core/IGameContext.h"
#include "../utils/ResourceManager.h"

class MenuState : public IGameState
{
private:
	std::vector<sf::Text> m_textVector;
	IGameContext &m_context;
	ResourceManager m_resources;
	int m_currentIndex;

public:
	MenuState(IGameContext &context, ResourceManager &resources);
	void handleEvent(const sf::Event& event);
	void update(float dt);
	void render(sf::RenderWindow& window);
};