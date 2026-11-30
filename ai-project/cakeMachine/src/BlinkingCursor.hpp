#pragma once
#include <SFML/Graphics.hpp>

#include <vector>
#include <string>

using namespace sf;
using namespace std;

class BlinkingCursor {
    public:
    RectangleShape cursor;
    Clock clock;
    bool visible;

    BlinkingCursor()
    {
        cursor.setSize(Vector2f(2.0f, 24.0f));
        cursor.setFillColor(Color::Black);
        visible = false;

        clock = Clock();
    }

    void draw(RenderWindow& window) 
    {
        if(!visible)
            return; // do not draw if not visible

        if(clock.getElapsedTime().asSeconds() > 0.5f) // blinking every .5 seconds
        {
            clock.restart();
            cursor.setFillColor(cursor.getFillColor() == Color::Black ? Color::Transparent : Color::Black);
        }

        window.draw(cursor);
    }

    void show(bool show) 
    {
        visible = show;
    }
    
    void advance(Text str)
    {
        if(str.getString().isEmpty())
            cursor.setPosition(str.getPosition().x + str.getLocalBounds().width, str.getPosition().y);
        else
            cursor.setPosition(str.getPosition().x + str.getLocalBounds().width + 16, str.getPosition().y); // position cursor at end of text with slight offset
    }
};