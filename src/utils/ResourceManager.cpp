#include <iostream>

#include "ResourceManager.h"

ResourceManager::ResourceManager()
{
	if (!m_font.openFromFile("assets/fonts/arial.ttf"))
	{
		std::cerr << "Failed to Load Font!" << std::endl;
	}
}

sf::Font& ResourceManager::getFont()
{
	return m_font;
}