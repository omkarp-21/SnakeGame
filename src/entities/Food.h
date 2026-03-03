#pragma once
#include <random>

#include <SFML/System.hpp>


class Food
{
	sf::Vector2i m_location;
	sf::Vector2i m_gridDim;

public:
	Food(sf::Vector2i gridDimensions);
	void spawnFood(std::mt19937& rng);
	sf::Vector2i getLocation();
};