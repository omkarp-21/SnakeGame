#pragma once
#include "IGameState.h"

class MenuState : public IGameState
{
public:
	void handleEvent();
	void update(float dt);
	void render();
};