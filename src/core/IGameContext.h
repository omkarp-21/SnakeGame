#pragma once

#include "../utils/ResourceManager.h"

class IGameContext
{
public:
	enum StateId
	{
		Play,
		Menu,
		GameOver
	};
	virtual void requestStateChange(StateId id) = 0;
	virtual void requestQuit() = 0;
	virtual ResourceManager& getResources() = 0;
	virtual sf::Vector2f getBaseResolution() = 0;
	virtual ~IGameContext() = default;
};