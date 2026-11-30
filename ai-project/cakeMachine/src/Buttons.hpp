#pragma once
#include <SFML/Graphics.hpp>
#include <map>
#include <string>
#include "MyKeyboard.hpp"

using namespace sf;
using namespace std;

class Button {
    public:
     RectangleShape shape;
     Text label;
     string title;
     
     Button(float x, float y, float width, float height, const Font& font, const string& title) : title(title)
        {
            shape.setSize(Vector2f(width, height));
            shape.setPosition(x, y);
            shape.setOutlineColor(Color::Black);
            shape.setOutlineThickness(1.f);

            label.setFont(font);
            label.setString(title);
            label.setCharacterSize(18);
            label.setFillColor(Color::Black);
            // Center label in button
            label.setPosition(x + width/2 - label.getLocalBounds().width/2, y + height/2 - label.getLocalBounds().height/2 - 5);
        }
};


class Buttons {
    public:
     vector<Button> buttons;

        Buttons() {}

        void addButton(float x, float y, float width, float height, const Font& font, const string& title) 
        {
            Button newButton(x, y, width, height, font, title);
            buttons.push_back(newButton);
        }

        void draw(RenderWindow& window) 
        {
             // how to draw buttons based on screen?
             // pass all boolean flags?
             
            for (auto& button : buttons)
            {
                window.draw(button.shape);
                window.draw(button.label);
            }
        }

        string check(const Vector2f& mousePos) 
        {
            for (size_t i = 0; i < buttons.size(); ++i) 
            {
                if (buttons[i].shape.getGlobalBounds().contains(mousePos)) 
                {
                    // Handle button click
                    cout << "Button " << buttons[i].title << " clicked.\n";
                    return buttons[i].title;
                }
            }
        }
    
    };