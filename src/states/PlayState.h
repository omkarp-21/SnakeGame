#pragma once

#include "IGameState.h"
#include "../core/Game.h"
#include "../utils/ResourceManager.h"

class PlayState : public IGameState
{
public:
	PlayState(Game& game, ResourceManager& resources);
	void handleEvent(const sf::Event& event);
	void update(float dt);
	void render(sf::RenderWindow& window);
};