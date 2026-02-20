#include <string>

#include <SFML/System.hpp>
#include "MenuState.h"

MenuState::MenuState(IGameContext& context, ResourceManager& resources)
	: m_context(context), m_resources(resources), m_font(resources.getFont()), m_title(sf::Text(resources.getFont(), "Default"))
{
	m_currentIndex = 0;
	m_prevIndex = 0;
	m_mode = MenuMode::Main;
	
	rebuildMenu();
	highlightSelection();
}

void MenuState::handleEvent(const sf::Event& event)
{
	// Resize Event
	if (const auto* newSize = event.getIf<sf::Event::Resized>())
		updateLayout(newSize->size);

	// Keypress Events
	const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
	if (!keyPressed) 
		return;
	if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
	{
		m_prevIndex = m_currentIndex;
		m_currentIndex = (m_currentIndex + 1) % (m_options.size());
		highlightSelection();
	}
	else if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
	{
		m_prevIndex = m_currentIndex;
		m_currentIndex = (m_currentIndex - 1 + m_options.size()) % (m_options.size());
		highlightSelection();
	}
	else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
	{
		if (m_mode == MenuMode::Main)
		{
			if (m_currentIndex == 0)
				m_context.requestStateChange(IGameContext::Play);
			else
			{
				m_mode = MenuMode::ConfirmExit;
				m_currentIndex = 0;
				m_prevIndex = 0;
				rebuildMenu();
				highlightSelection();
			}
		}
		else if (m_mode == MenuMode::ConfirmExit)
		{
			if (m_currentIndex == 0)
				m_context.requestQuit();
			else
			{
				m_mode = MenuMode::Main;
				m_currentIndex = 1;
				m_prevIndex = 1;
				rebuildMenu();
				highlightSelection();
			}
		}
		
	}
}

void MenuState::update(float dt)
{
	
}

void MenuState::render(sf::RenderWindow& window)
{
	const sf::Vector2u windowSize = window.getSize();
	
	updateLayout(windowSize);

	window.draw(m_title);
	for (auto& text : m_options)
		window.draw(text);
}

//Helper Functions

void MenuState::rebuildMenu()
{
	if (m_mode == MenuMode::Main)
	{
		m_title = sf::Text(m_font, "Snake Game", 50U);
		sf::FloatRect textRect = m_title.getLocalBounds();
		m_title.setOrigin(textRect.position + textRect.size / 2.0f);

		m_options.clear();
		std::vector<std::string> optionsList = { "Start", "Exit" };
		for (int i = 0; i < optionsList.size(); ++i)
		{
			sf::Text text(m_font, optionsList[i]);
			sf::FloatRect textRect = text.getLocalBounds();
			text.setOrigin(textRect.position + textRect.size / 2.0f);
			m_options.push_back(text);
		}
	}
	else if (m_mode == MenuMode::ConfirmExit)
	{
		m_title = sf::Text(m_font, "Are you Sure?", 50U);
		sf::FloatRect textRect = m_title.getLocalBounds();
		m_title.setOrigin(textRect.position + textRect.size / 2.0f);

		m_options.clear();
		std::vector<std::string> optionsList = { "Yes", "No" };
		for (int i = 0; i < optionsList.size(); ++i)
		{
			sf::Text text(m_font, optionsList[i]);
			sf::FloatRect textRect = text.getLocalBounds();
			text.setOrigin(textRect.position + textRect.size / 2.0f);
			m_options.push_back(text);
		}
	}
}

void MenuState::highlightSelection()
{
	m_options[m_prevIndex].setFillColor(sf::Color::White);
	m_options[m_currentIndex].setFillColor(sf::Color::Cyan);
}

void MenuState::updateLayout(const sf::Vector2u& windowSize)
{
	// Title
	m_title.setPosition({ windowSize.x / 2.0f, windowSize.y / 4.0f});

	// Options
	unsigned int optionsOffset = windowSize.y / 2;
	unsigned int gap = optionsOffset;
	for (auto& text : m_options)
	{
		text.setPosition({ windowSize.x / 2.0f, gap + text.getLocalBounds().size.y / 2.0f });
		gap += text.getLocalBounds().size.y * 2;
	}

}