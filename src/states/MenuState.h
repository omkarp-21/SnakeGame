#pragma once

#include "IGameState.h"
#include "../core/Game.h"
#include "../utils/ResourceManager.h"

class MenuState : public IGameState
{
public:
	MenuState(Game &game, ResourceManager &resources);
	void handleEvent(const sf::Event& event);
	void update(float dt);
	void render(sf::RenderWindow& window);
};