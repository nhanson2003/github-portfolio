#pragma once
#include <SFML/Graphics.hpp>
#include <map>
#include <string>
#include "MyKeyboard.hpp"

using namespace sf;
using namespace std;

class Keypad {
public:
    map<string, CircleShape> buttons;
    map<string, Text> buttonTexts;
    MyKeyboard keyboard;
    float buttonRadius;
    float offset;
    float width, height;
    Font font;
    Text loginPrompt;

    Keypad(float width, float height, const Font& font)
        : width(width), height(height), font(font)
    {
        loginPrompt.setString("Enter Employee ID:");
        loginPrompt.setFont(font);
        loginPrompt.setCharacterSize(24);
        loginPrompt.setFillColor(Color::Black);
        loginPrompt.setPosition(width / 2 - loginPrompt.getGlobalBounds().width / 2, height / 3 - loginPrompt.getGlobalBounds().height / 2 - 50);

        buttonRadius = width / 40.f;
        offset = buttonRadius / 3.f;

        for (int i = 1; i <= 10; ++i) 
        {
            CircleShape button(buttonRadius);
            button.setFillColor(Color::Transparent);
            button.setOutlineColor(Color::Black);
            button.setOutlineThickness(2.f);

            float x = ((width / 2) - (buttonRadius * 3 + offset)) + ((i - 1) % 3) * (buttonRadius * 2 + offset);
            float y = ((height / 2.5f) + (buttonRadius + offset)) + ((i - 1) / 3) * (buttonRadius * 2 + offset);

            if (i == 10) // position 0 button
                button.setPosition(((width / 2) - (buttonRadius * 3 + offset)) + (1) * (buttonRadius * 2 + offset),
                                  ((height / 2.5f) + (buttonRadius + offset)) + (3) * (buttonRadius * 2 + offset));
            else
                button.setPosition(x, y);

            buttons[to_string(i % 10)] = button;

            Text buttonText(to_string(i % 10), font, 24);
            buttonText.setFillColor(Color::Black);

            if (i == 10)
                buttonText.setPosition(
                    ((width / 2) - (buttonRadius * 3 + offset)) + (1) * (buttonRadius * 2 + offset) + buttonRadius - buttonText.getGlobalBounds().width / 2,
                    ((height / 2.5f) + (buttonRadius + offset - 4)) + (3) * (buttonRadius * 2 + offset) + buttonRadius - buttonText.getGlobalBounds().height / 2
                );
            else
                buttonText.setPosition(
                    x + buttonRadius - buttonText.getGlobalBounds().width / 2,
                    y + buttonRadius - buttonText.getGlobalBounds().height / 2
                );

            buttonTexts[to_string(i % 10)] = buttonText;
        }
    }

    void draw(RenderWindow& window) 
    {
        for (auto& button : buttons)
            window.draw(button.second);
        for (auto& buttonText : buttonTexts)
            window.draw(buttonText.second);
        window.draw(loginPrompt);
    }

    // Handles key events for keypad (numbers only)
    string check(Event event) 
    {
        Vector2f mousePos;

        if (event.type == Event::MouseButtonPressed)
        {
            Vector2f mousePos = Vector2f(static_cast<float>(Mouse::getPosition().x), static_cast<float>(Mouse::getPosition().y));

            for (const auto& button : buttons) // check each button for a click
            {
                if (button.second.getGlobalBounds().contains(mousePos))
                    return button.first;
            }
        }
        else // key press handling
            return keyboard.check(event, false);

        return ""; // no button pressed
    }
};