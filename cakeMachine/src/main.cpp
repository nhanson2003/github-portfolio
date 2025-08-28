#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <map>
#include <string>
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
    int timeoutTime = 10; // seconds for testing
    bool loggedIn = false;
    bool orderSearch = false;
    bool newEvent = false; // true if there is a new event (click or key press)
    Vector2f MousePos; // Holds position of last mouse click | Used to check button clicks
    
    //Buttons
    RectangleShape ordersButton(Vector2f(200, 50));

    map<string, CircleShape> keypadButtons;
    map<string, Text> keypadButtonTexts;
    float buttonRadius = 30.f;
    int offset = 10;
    for (int i = 1; i <= 10; ++i)  // create keypad buttons 1-9 and 0
    {
        CircleShape button(buttonRadius);
        button.setFillColor(Color::Transparent);
        button.setOutlineColor(Color::Black);
        button.setOutlineThickness(2);

        button.setPosition(((window.getSize().x / 2) - (buttonRadius*3 + offset)) + ((i-1) % 3) * (buttonRadius * 2 + offset),
                           ((window.getSize().y / 3) + (buttonRadius + offset)) + ((i-1) / 3) * (buttonRadius * 2 + offset));
        
        if(i == 10) // position 0 button
            button.setPosition(((window.getSize().x / 2) - (buttonRadius*3 + offset)) + (1) * (buttonRadius * 2 + offset), 
                               ((window.getSize().y / 3) + (buttonRadius + offset)) + (3) * (buttonRadius * 2 + offset));
        
        keypadButtons[to_string(i%10)] = button;


        Text buttonText(to_string(i%10), font, 20);
        buttonText.setFillColor(Color::Black);

        buttonText.setPosition((window.getSize().x / 2) - (buttonRadius*3 + offset) + ((i-1) % 3) * (buttonRadius * 2 + offset) + buttonRadius - buttonText.getGlobalBounds().width / 2,
                               ((window.getSize().y / 3) + (buttonRadius + offset - 4)) + ((i-1) / 3) * (buttonRadius * 2 + offset) + buttonRadius - buttonText.getGlobalBounds().height / 2);

        if(i == 10) // position 0 buttons text
            buttonText.setPosition((window.getSize().x / 2) - (buttonRadius*3 + offset) + (1) * (buttonRadius * 2 + offset) + buttonRadius - buttonText.getGlobalBounds().width / 2,
                                   ((window.getSize().y / 3) + (buttonRadius + offset - 4)) + (3) * (buttonRadius * 2 + offset) + buttonRadius - buttonText.getGlobalBounds().height / 2);
        
        keypadButtonTexts[to_string(i%10)] = buttonText;
    }  
    

    while (window.isOpen()) 
    {

        Event event; // create an event object to handle events
        newEvent = window.pollEvent(event); // populates event if there is one (click or key press)
        
        if (event.type == Event::Closed)
                window.close();     //exits while loop and exits program

        if (event.type == Event::KeyPressed) 
                timeoutClock.restart(); // reset timer when there is activity
        

        if(event.type == Event::MouseButtonPressed)
            {

                MousePos = Vector2f(static_cast<float>(Mouse::getPosition(window).x), static_cast<float>(Mouse::getPosition(window).y)); // get mouse position relative to window

                if(event.mouseButton.button == Mouse::Left && newEvent == true)
                    {
                        if(timeoutClock.getElapsedTime().asSeconds() > timeoutTime) // if timed out,  ignore clicks until screen resets
                            {
                                newEvent = false; // reset new event
                                timeoutClock.restart(); // reset timer when there is activity
                                continue; // ignore clicks until screen resets
                            }
                        else if(!loggedIn) // keypad button checks
                            {
                                newEvent = false; // reset new event
                                timeoutClock.restart(); // reset timer when there is activity

                                    // Check if any keypad button was clicked
                                    for (const auto& buttonPressed : keypadButtons) 
                                    {
                                        const CircleShape& button = buttonPressed.second;
                                        if (button.getGlobalBounds().contains(MousePos)) 
                                        {
                                            cout << "LOGIN KEYPAD: Button " << buttonPressed.first << " clicked\n";
                                            // Handle button click (e.g., append to employee ID input)
                                        }
                                    }
                            }
                        else if(loggedIn == true) //other button checks go here
                            {
                                newEvent = false; // reset new event
                                timeoutClock.restart(); // reset timer when there is activity

                                // Check if orders button was clicked
                                //if (ordersButton.getGlobalBounds().contains(MousePos)) 
                                //{
                                //    cout << "Orders Button clicked\n";
                                //    orderSearch = true; // temp for testing
                                //}
                            }
                    }

            }

            window.clear(Color::White);


            // ==================================== Main GUI ====================================
            {

                // ======= Employee Login =======
                if(loggedIn == false && timeoutClock.getElapsedTime().asSeconds() < timeoutTime)
                {
                    // Draw login interface

                    for(auto& button : keypadButtons) 
                        window.draw(button.second);

                    for (auto& buttonText : keypadButtonTexts)
                        window.draw(buttonText.second);
                    
                    //  store input (employee ID which is a number 3 digits long?)
                    // If login successful, set loggedIn = true
                } 

                // ====== ordering system =======
                else 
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
            if (timeoutClock.getElapsedTime().asSeconds() > timeoutTime)
            { 
                //Save order progress if needed
                //signs out employee and sets loggedIn = false
                
                loggedIn = false;

                window.draw(text); // times out to cakeMachine idle screen
            } 
            
            window.display();
        }

    cout << "\n\n========================\nExit Code: 0\nSuccessful Execution\n" << endl;
    return 0;
}