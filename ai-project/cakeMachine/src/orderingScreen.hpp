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

                button1.setSize(Vector2f(200, 50));
                button1.setPosition(100, y + height + 50);
                button1.setFillColor(Color::Transparent);
                button1.setOutlineColor(Color::Black);
                button1.setOutlineThickness(2.f);
            }

            void draw(RenderWindow& window)
            {
                if(isContactInfo) // isContactInfo is a special tab that will display contact information instead of being able to order items
                {
                    contactInfo.draw(window);
                    return; // skip the rest of this draw function, special case
                }

                if(!setSize)
                {
                    background.setSize(Vector2f(window.getSize().x, window.getSize().y - 2*(y + height -6))); // leave space for tab bar and bottom bar
                    background.setPosition(0, y + height + 1); // position below tab bar
                    setSize = true;
                }

                window.draw(button1);
                //will draw ordering screen elements here            
                //window.draw(background);
            }

            void check(Event& event, const Vector2f& mousePos) 
            {
                // Handle ordering screen events here
            }
   
    private:
        RectangleShape button1; // example button / text
        RectangleShape button2; // example button
};
