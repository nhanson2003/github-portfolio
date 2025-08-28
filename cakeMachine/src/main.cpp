#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <vector>

using namespace std;
using namespace sf;

int main() 
{
    RenderWindow window(VideoMode(800, 600), "Cake Machine");

    window.clear(Color::White);
    window.display();

    Font font;
    if (!font.loadFromFile("arial.ttf")) 
    {
        cerr << "Error loading font\n";
        return -1;
    }

    Text text("Welcome to the Cake Machine!", font, 24);
    text.setFillColor(Color::Black);
    text.setPosition(window.getSize().x / 2 - text.getGlobalBounds().width / 2, window.getSize().y / 3 - text.getGlobalBounds().height / 2);

    Clock timeoutClock;
    bool loggedIn = false;
    bool orderSearch = false;

    while (window.isOpen()) 
    {

        Event event; // create an event object to handle events
        window.pollEvent(event); // populates event if there is one (click or key press)
        
        if (event.type == Event::Closed)
                window.close();
        if (event.type == Event::KeyPressed || event.type == Event::MouseButtonPressed) 
                timeoutClock.restart(); // reset timer when there is activity

        window.clear(Color::White);


        // ======= Main GUI =======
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
                // search orders button somewhere on screen
                //if clicks search order button
                //orderSearch = true; // temp for testing
                //break;

                // Partial order can be stored and then edited
            }

            // ======= Order Search Interface =======
            //if(orderSearch == true)
            //{
            //    // Draw search order interface
            //}
        }

        //======= Timeout Handler =======
        if (timeoutClock.getElapsedTime().asSeconds() > 10) // Time out is set to 10 seconds for testing
        { 
            //Save order progress if needed
            //signs out employee and sets loggedIn = false
            
            loggedIn = false;

            window.draw(text); // times out to cakeMachine idle screen
        } 

        window.display();
    }

    return 0;
}