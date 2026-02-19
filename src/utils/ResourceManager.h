#pragma once

#include <SFML/Graphics.hpp>

class ResourceManager
{
private:
	sf::Font m_font;

public:
	ResourceManager();
	sf::Font& getFont();
};