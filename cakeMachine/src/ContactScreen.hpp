#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

using namespace sf;
using namespace std;

class ContactScreen
{
    public:
        float y;
        float height;

        bool setSize;
        RectangleShape background; // can be changed color, but will mainly be used for layout purposes

            ContactScreen(float y, float height, const Font& font) : setSize(false), y(y), height(height)
            {
                // nothing yet
            }

            void draw(RenderWindow& window)
            {
                if(!setSize)
                {
                    background.setSize(Vector2f(window.getSize().x, window.getSize().y - 2*(y + height -6))); // leave space for tab bar and bottom bar
                    background.setPosition(0, y + height + 1); // position below tab bar
                    setSize = true;
                }

                //will draw ordering screen elements here            
                //window.draw(background);
            }

};