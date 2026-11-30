#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;
using namespace std;

class IdleScreen {
public:
    Text idleText;
    Text escapeText;
    Font font;

    IdleScreen(float width, float height, const Font& font)
        : font(font)
    {
        idleText.setFont(font);
        idleText.setString("Welcome to the Cake Machine!");
        idleText.setCharacterSize(26);
        idleText.setFillColor(Color::Black);
        idleText.setPosition(width / 2 - idleText.getLocalBounds().width / 2, height / 3 - idleText.getLocalBounds().height / 2);

        escapeText.setFont(font);
        escapeText.setString("Press ESC to exit");
        escapeText.setCharacterSize(14);
        escapeText.setFillColor(Color::Black);
        escapeText.setPosition(width - escapeText.getLocalBounds().width - 5, height - escapeText.getLocalBounds().height - 15);
    }

    void draw(RenderWindow& window, bool idle) 
    {
        if(idle)
        {
            window.clear(Color::White);
            window.draw(idleText);
        }
        window.draw(escapeText); // always draw escape text
    }
};
