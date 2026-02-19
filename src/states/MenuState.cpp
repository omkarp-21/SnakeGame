#include <string>

#include <SFML/System.hpp>
#include "MenuState.h"

MenuState::MenuState(IGameContext& context, ResourceManager& resources)
	: m_context(context), m_resources(resources), m_font(resources.getFont())
{
	m_currentIndex = 0;
	m_prevIndex = 0;

	std::vector<std::string> optionsList = { "Start", "Exit" };
	for (int i = 0; i < optionsList.size(); ++i)
	{
		sf::Text text(m_font, optionsList[i]);
		sf::FloatRect textRect = text.getLocalBounds();
		text.setOrigin(textRect.position + textRect.size / 2.0f);
		m_textVector.push_back(text);
	}

}

void MenuState::handleEvent(const sf::Event& event)
{
	const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
	if (!keyPressed);
	else if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
	{
		m_prevIndex = m_currentIndex;
		m_currentIndex = (m_currentIndex + 1) % (m_textVector.size());
	}
	else if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
	{
		m_prevIndex = m_currentIndex;
		m_currentIndex = (m_currentIndex - 1 + m_textVector.size()) % (m_textVector.size());
	}
	else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
	{
		if (m_currentIndex == 0)
			m_context.requestStateChange(IGameContext::Play);
		else
			m_context.requestQuit();
	}
}

void MenuState::update(float dt)
{
	m_textVector[m_prevIndex].setFillColor(sf::Color::White);
	m_textVector[m_currentIndex].setFillColor(sf::Color::Cyan);
}

void MenuState::render(sf::RenderWindow& window)
{
	sf::Vector2u windowSize = window.getSize();
	unsigned int gap = 0;
	for (auto& text : m_textVector)
	{
		text.setPosition({windowSize.x / 2.0f, gap + text.getLocalBounds().size.y / 2.0f});
		window.draw(text);
		gap += text.getLocalBounds().size.y;
	}
	
}