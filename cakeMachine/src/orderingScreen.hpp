#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

using namespace sf;
using namespace std;

class ContactScreen
{
public:

    ContactScreen() {}

    void draw(RenderWindow& window)
    {
        // Draw contact information elements here
    }
};


class OrderingScreen
{
    public:
    float y;
    float height;
    bool isContactInfo;
    ContactScreen contactInfo;

    bool setSize;
    RectangleShape background; // will mainly be used for layout purposes

        OrderingScreen(float y, float height, const Font& font, bool isContactInfo) : setSize(false), y(y), height(height), isContactInfo(isContactInfo)
        {
            if(isContactInfo)
                contactInfo = ContactScreen();
        }

        void draw(RenderWindow& window)
        {
            if(isContactInfo)
            {
                contactInfo.draw(window);
                return;
            }

            if(!setSize)
            {
                background.setSize(Vector2f(window.getSize().x, window.getSize().y - 2*(y + height -6))); // leave space for tab bar and bottom bar
                background.setPosition(0, y + height + 1); // position below tab bar
                setSize = true;
            }

            // isContactInfo is a special tab that will display contact information instead of being able to order items

            //will draw ordering screen elements here            
            //window.draw(background);
        }

};
