#pragma once

#include "IGameState.h"
#include "../core/IGameContext.h"
#include "../utils/ResourceManager.h"

class GameOverState : public IGameState
{
public:
	GameOverState(IGameContext& context, ResourceManager& resources);
	void handleEvent(const sf::Event& event);
	void update(float dt);
	void render(sf::RenderWindow& window);
};