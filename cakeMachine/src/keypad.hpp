#pragma once
#include <SFML/Graphics.hpp>
#include <map>
#include <string>

class Keypad {
public:
    std::map<std::string, sf::CircleShape> buttons;
    std::map<std::string, sf::Text> buttonTexts;

    Keypad(float width, float height, const sf::Font& font, sf::Color color, float yOffset = 0) {
        float buttonRadius = width / 40.f;
        float offset = buttonRadius / 3.f;
        for (int i = 1; i <= 10; ++i) {
            sf::CircleShape button(buttonRadius);
            button.setFillColor(sf::Color::Transparent);
            button.setOutlineColor(color);
            button.setOutlineThickness(2.f);

            float x = (width / 2) - (buttonRadius * 3 + offset) + ((i - 1) % 3) * (buttonRadius * 2 + offset);
            float y = ((height / 2.5f) + (buttonRadius + offset - 4)) + ((i - 1) / 3) * (buttonRadius * 2 + offset) + yOffset;
            button.setPosition(x, y);

            if (i == 10) // position 0 button
                button.setPosition((width / 2) - (buttonRadius * 3 + offset) + (1) * (buttonRadius * 2 + offset),
                                  ((height / 2.5f) + (buttonRadius + offset - 4)) + (3) * (buttonRadius * 2 + offset) + yOffset);

            buttons[std::to_string(i % 10)] = button;

            sf::Text buttonText(std::to_string(i % 10), font, 24);
            buttonText.setFillColor(color);
            buttonText.setPosition(
                button.getPosition().x + buttonRadius - buttonText.getGlobalBounds().width / 2,
                button.getPosition().y + buttonRadius - buttonText.getGlobalBounds().height / 2
            );
            buttonTexts[std::to_string(i % 10)] = buttonText;
        }
    }

    void draw(sf::RenderWindow& window) {
        for (auto& [_, button] : buttons)
            window.draw(button);
        for (auto& [_, text] : buttonTexts)
            window.draw(text);
    }

    // Returns the string of the button pressed, or "" if none
    std::string check(const sf::Vector2f& mousePos) {
        for (auto& [key, button] : buttons) {
            if (button.getGlobalBounds().contains(mousePos))
                return key;
        }
        return "";
    }
};