#pragma once

#include <vector>

#include <SFML/Graphics.hpp>
#include "IGameState.h"
#include "../core/IGameContext.h"
#include "../utils/ResourceManager.h"

class MenuState : public IGameState
{
private:
	sf::Text m_title;
	std::vector<sf::Text> m_options;

	sf::Font &m_font;

	IGameContext &m_context;
	ResourceManager &m_resources;

	int m_currentIndex;
	int m_prevIndex;

	enum class MenuMode
	{
		Main,
		ConfirmExit
	};

	MenuMode m_mode;

	//Helper Functions
	void rebuildMenu();
	void highlightSelection();
	void updateLayout(const sf::Vector2u &windowSize);

public:
	MenuState(IGameContext &context, ResourceManager &resources);
	void handleEvent(const sf::Event& event);
	void update(float dt);
	void render(sf::RenderWindow& window);
};