#include "Food.h"

Food::Food(sf::Vector2i gridDimensions)
	: m_gridDim(gridDimensions)
{
	
}

void Food::spawnFood(std::mt19937& rng)
{
	std::uniform_int_distribution<int> distX(0, m_gridDim.x - 1);
	std::uniform_int_distribution<int> distY(0, m_gridDim.y - 1);

	int locX = distX(rng);
	int locY = distY(rng);

	m_location = { locX, locY };
}

sf::Vector2i Food::getLocation()
{
	return m_location;
}