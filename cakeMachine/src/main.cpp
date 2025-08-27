#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <vector>

using namespace std;
using namespace sf;

int main() {
    RenderWindow window(VideoMode(800, 600), "Cake Machine");

    window.clear(Color::White);
    window.display();

    Font font;
    if (!font.loadFromFile("arial.ttf")) {
        cerr << "Error loading font\n";
        return -1;
    }

    Text text("Welcome to the Cake Machine!", font, 24);
    text.setFillColor(Color::Black);
    text.setPosition(window.getSize().x / 2 - text.getGlobalBounds().width / 2, window.getSize().y / 3 - text.getGlobalBounds().height / 2);

    Clock timeoutClock;
    bool loggedIn = false;

    while (window.isOpen()) 
    {

        Event event;
        while (window.pollEvent(event)) 
        {
            if (event.type == Event::Closed)
                window.close();
            if (event.type == Event::KeyPressed || event.type == Event::MouseButtonPressed) 
            {
                timeoutClock.restart(); // reset timer when there is activity
            }
        }

        window.clear(Color::White);

        //======= Timeout Handler =======
        if (timeoutClock.getElapsedTime().asSeconds() > 10) // Time out is set to 10 seconds for testing
        { 
            //Save order progress if needed
            //signs out employee and sets loggedIn = false

            window.draw(text); // times out
        } 
        else    // ======= Main GUI =======
        {
            // ======= Employee Login =======
            if(loggedIn == false) 
            {
                // Draw login interface
                //  store input (employee ID which is a number 3 digits long?)
                // If login successful, set loggedIn = true
            } 
            else // ordering system
            {
                // button to search past orders in corner?
                // Partial order can be stored and then edited/completed later
            }
        }

        window.display();
    }

    return 0;
}