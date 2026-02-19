#pragma once

#include "IGameState.h"
#include "../core/IGameContext.h"
#include "../utils/ResourceManager.h"

class MenuState : public IGameState
{
public:
	MenuState(IGameContext &context, ResourceManager &resources);
	void handleEvent(const sf::Event& event);
	void update(float dt);
	void render(sf::RenderWindow& window);
};