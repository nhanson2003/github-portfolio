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
    RenderWindow window(VideoMode::getDesktopMode(), "Cake Machine", Style::Fullscreen);

    window.clear(Color::White);
    window.display();

    Font font;
    if (!font.loadFromFile("arial.ttf")) 
        {
            cerr << "Error loading font\n";
            return -1;
        }

    Text idleText("Welcome to the Cake Machine!", font, 24);
    idleText.setFillColor(Color::Black);
    idleText.setPosition(window.getSize().x / 2 - idleText.getGlobalBounds().width / 2, window.getSize().y / 3 - idleText.getGlobalBounds().height / 2);
    
    Text escapeText("Press ESC to exit", font, 16);
    escapeText.setFillColor(Color::Black);
    escapeText.setPosition(window.getSize().x - escapeText.getGlobalBounds().width - 20, window.getSize().y - escapeText.getGlobalBounds().height - 10);

    Clock timeoutClock;
    int timeoutTime = 10;       // How long (in seconds) before idle timeout; 10 seconds for testing
    bool loggedIn = false;      // true if employee is logged in
    bool orderSearch = false;   // boolean flag tells GUI to show order search interface
    bool newEvent = false;      // true if there is a new event (click or key press)
    Vector2f MousePos;          // Holds position of last mouse click | Used to check button clicks
    string employeeID;        // stores employee ID input during login

        Text enteredID("ID: " + employeeID, font, 24);
        Text lengthTest("ID: 123", font, 24); // test text to get width of longest possible employee ID
        enteredID.setFillColor(Color::Black);
        enteredID.setPosition(window.getSize().x / 2 - lengthTest.getGlobalBounds().width / 2, window.getSize().y / 3 - enteredID.getGlobalBounds().height / 2);

    // ==================== Buttons ====================

    // ======= GUI Buttons =======
        RectangleShape searchOrdersButton(Vector2f(200, 50));
            searchOrdersButton.setFillColor(Color::Transparent);
            searchOrdersButton.setOutlineColor(Color::Black);
            searchOrdersButton.setOutlineThickness(2.f);
            searchOrdersButton.setPosition(50, window.getSize().y - 100);
        Text searchOrdersText("Search Orders", font, 20);
            searchOrdersText.setFillColor(Color::Black);
            searchOrdersText.setPosition(50 + (searchOrdersButton.getSize().x / 2) - (searchOrdersText.getGlobalBounds().width / 2), 
                                        window.getSize().y - 100 + (searchOrdersButton.getSize().y / 2) - (searchOrdersText.getGlobalBounds().height / 2) - 5);
        
        RectangleShape saveOrderButton(Vector2f(200, 50));
            saveOrderButton.setFillColor(Color::Transparent);
            saveOrderButton.setOutlineColor(Color::Black);
            saveOrderButton.setOutlineThickness(2.f);
            saveOrderButton.setPosition(searchOrdersButton.getPosition().x + searchOrdersButton.getSize().x + 50, window.getSize().y - 100);
        Text saveOrderText("Save Order", font, 20);
            saveOrderText.setFillColor(Color::Black);
            saveOrderText.setPosition(saveOrderButton.getPosition().x + (saveOrderButton.getSize().x / 2) - (saveOrderText.getGlobalBounds().width / 2), 
                                    window.getSize().y - 100 + (saveOrderButton.getSize().y / 2) - (saveOrderText.getGlobalBounds().height / 2) - 5);
        
        RectangleShape cancelCallOrderButton(Vector2f(200, 50));
            cancelCallOrderButton.setFillColor(Color::Transparent);
            cancelCallOrderButton.setOutlineColor(Color::Black);
            cancelCallOrderButton.setOutlineThickness(2.f);
            cancelCallOrderButton.setPosition(saveOrderButton.getPosition().x + saveOrderButton.getSize().x + 50, window.getSize().y - 100);
        Text cancelCallOrderText("Cancel Call Order", font, 20);
            cancelCallOrderText.setFillColor(Color::Black);
            cancelCallOrderText.setPosition(cancelCallOrderButton.getPosition().x + (cancelCallOrderButton.getSize().x / 2) - (cancelCallOrderText.getGlobalBounds().width / 2), 
                                    window.getSize().y - 100 + (cancelCallOrderButton.getSize().y / 2) - (cancelCallOrderText.getGlobalBounds().height / 2) - 5);
        
        RectangleShape cancelOrderButton(Vector2f(200, 50));
            cancelOrderButton.setFillColor(Color::Transparent);
            cancelOrderButton.setOutlineColor(Color::Black);
            cancelOrderButton.setOutlineThickness(2.f);
            cancelOrderButton.setPosition(cancelCallOrderButton.getPosition().x + cancelCallOrderButton.getSize().x + 50, window.getSize().y - 100);
        Text cancelOrderText("Cancel Order", font, 20);
            cancelOrderText.setFillColor(Color::Black);
            cancelOrderText.setPosition(cancelOrderButton.getPosition().x + (cancelOrderButton.getSize().x / 2) - (cancelOrderText.getGlobalBounds().width / 2), 
                                    window.getSize().y - 100 + (cancelOrderButton.getSize().y / 2) - (cancelOrderText.getGlobalBounds().height / 2) - 5);
        
        RectangleShape editOrderButton(Vector2f(200, 50));
            editOrderButton.setFillColor(Color::Transparent);
            editOrderButton.setOutlineColor(Color::Black);
            editOrderButton.setOutlineThickness(2.f);
            editOrderButton.setPosition(cancelOrderButton.getPosition().x + cancelOrderButton.getSize().x + 50, window.getSize().y - 100);
        Text editOrderText("Edit Order", font, 20);
            editOrderText.setFillColor(Color::Black);
            editOrderText.setPosition(editOrderButton.getPosition().x + (editOrderButton.getSize().x / 2) - (editOrderText.getGlobalBounds().width / 2), 
                                    window.getSize().y - 100 + (editOrderButton.getSize().y / 2) - (editOrderText.getGlobalBounds().height / 2) - 5);


    // ======= Keypad Buttons =======
        map<string, CircleShape> keypadButtons;
        map<string, Text> keypadButtonTexts;
        float buttonRadius = window.getSize().x / 40.f; // button radius scales with window size
        float offset = buttonRadius / 3.f; // space between buttons
        for (int i = 1; i <= 10; ++i)  // create keypad buttons 1-9 and 0
        {
            CircleShape button(buttonRadius);
            button.setFillColor(Color::Transparent);
            button.setOutlineColor(Color::Black);
            button.setOutlineThickness(2.f);

            button.setPosition(((window.getSize().x / 2) - (buttonRadius*3 + offset)) + ((i-1) % 3) * (buttonRadius * 2 + offset),
                            ((window.getSize().y / 2.5) + (buttonRadius + offset)) + ((i-1) / 3) * (buttonRadius * 2 + offset));
            
            if(i == 10) // position 0 button
                button.setPosition(((window.getSize().x / 2) - (buttonRadius*3 + offset)) + (1) * (buttonRadius * 2 + offset), 
                                ((window.getSize().y / 2.5) + (buttonRadius + offset)) + (3) * (buttonRadius * 2 + offset));
            
            keypadButtons[to_string(i%10)] = button;


            Text buttonText(to_string(i%10), font, 24);
            buttonText.setFillColor(Color::Black);

            buttonText.setPosition((window.getSize().x / 2) - (buttonRadius*3 + offset) + ((i-1) % 3) * (buttonRadius * 2 + offset) + buttonRadius - buttonText.getGlobalBounds().width / 2,
                                ((window.getSize().y / 2.5) + (buttonRadius + offset - 4)) + ((i-1) / 3) * (buttonRadius * 2 + offset) + buttonRadius - buttonText.getGlobalBounds().height / 2);

            if(i == 10) // position 0 buttons text
                buttonText.setPosition((window.getSize().x / 2) - (buttonRadius*3 + offset) + (1) * (buttonRadius * 2 + offset) + buttonRadius - buttonText.getGlobalBounds().width / 2,
                                    ((window.getSize().y / 2.5) + (buttonRadius + offset - 4)) + (3) * (buttonRadius * 2 + offset) + buttonRadius - buttonText.getGlobalBounds().height / 2);
            
            keypadButtonTexts[to_string(i%10)] = buttonText;
        }  
    
        // ==============================================================

    while (window.isOpen()) 
    {

        Event event; // create an event object to handle events
        newEvent = window.pollEvent(event); // populates event if there is one (click or key press)
        
        if (event.type == Event::Closed || (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape))
                window.close();     //exits while loop and exits program

        if (event.type == Event::KeyPressed) 
            {
                if(event.key.code == Keyboard::BackSpace && !employeeID.empty() && !loggedIn) // handle backspace during login
                    {
                        newEvent = false; // reset new event
                        employeeID.pop_back(); // remove last character from employee ID input
                        cout << "LOGIN KEYPAD: Backspace pressed\n";
                    }

                newEvent = false; // reset new event
                timeoutClock.restart(); // reset timer when there is activity
            }   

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
                                            if(employeeID.length() < 3) // limit employee ID to 3 digits
                                                employeeID += buttonPressed.first; // Append button value to employee ID
                                            cout << "LOGIN KEYPAD: Button " << buttonPressed.first << " clicked === EmployeeId: " << employeeID << "\n";
                                            // Handle button click (e.g., append to employee ID input)
                                        }
                                    }
                            }
                        else if(loggedIn == true && !orderSearch) //buttons from main ordering screen
                            {

                                // Check if save order button was clicked
                                if (saveOrderButton.getGlobalBounds().contains(MousePos)) 
                                    {
                                        cout << "Save Order Button clicked\n";
                                        // Handle save order button click
                                    }
                                else if (searchOrdersButton.getGlobalBounds().contains(MousePos)) 
                                    {
                                        cout << "Search Orders Button clicked\n";
                                        orderSearch = true; // switch to order search interface
                                    }  
                                else if (cancelOrderButton.getGlobalBounds().contains(MousePos)) 
                                    {
                                        cout << "Cancel Order Button clicked\n";
                                        // Handle cancel order button click
                                    }  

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
                if(!loggedIn && timeoutClock.getElapsedTime().asSeconds() < timeoutTime)
                    {
                        // Draw login interface

                        for(auto& button : keypadButtons) 
                            window.draw(button.second);

                        for (auto& buttonText : keypadButtonTexts)
                            window.draw(buttonText.second);

                        Text loginPrompt("Enter Employee ID", font, 24);
                        loginPrompt.setFillColor(Color::Black);
                        loginPrompt.setPosition(window.getSize().x / 2 - loginPrompt.getGlobalBounds().width / 2, window.getSize().y / 3 - loginPrompt.getGlobalBounds().height / 2 - 50);
                        window.draw(loginPrompt); 

                    
                        enteredID.setString("ID: " + employeeID);
                        window.draw(enteredID); 

                        if(employeeID.length() == 3 && employeeID == "123") // temp hardcoded employee ID for testing
                        {
                            loggedIn = true;
                            cout << "Employee " << employeeID << " logged in successfully.\n\n";
                        }
                        else if(employeeID.length() == 3 && employeeID != "123")
                        {
                            cout << "===Invalid Employee ID. Cleared input.===\n\n";
                            employeeID = ""; // clear employee ID input
                        }
                    }
                // ====== ordering system =======
                else if(!orderSearch)
                    {
                        window.draw(saveOrderButton);
                        window.draw(saveOrderText);
                        window.draw(searchOrdersButton);
                        window.draw(searchOrdersText);
                        window.draw(cancelCallOrderButton);
                        window.draw(cancelCallOrderText);

                    // "save order," "cancel order," and "search orders" buttons bottom of screen
                    // Button handling will be done in mouse click event handler above
                    // If "search orders" button clicked, set orderSearch = true
                    // If "save order" button clicked, save order to database
                    // If "cancel order" button clicked, clear current order input

                    // Partial order can be stored and then edited later
                    }
                else if(orderSearch)
                {

                    window.draw(cancelOrderButton);
                    window.draw(cancelOrderText);
                    window.draw(editOrderButton);
                    window.draw(editOrderText);
                    // ======= Order Search Interface =======
                    //if(orderSearch == true)
                    //{
                    //    // Draw search order interface
                    //}
                }

                
            }

        //======= Timeout Handler =======
            if (timeoutClock.getElapsedTime().asSeconds() > timeoutTime)
            { 
                //Save order progress if needed

                //signs out employee and sets loggedIn = false
                employeeID = ""; // clear employee ID input
                loggedIn = false;

                window.draw(idleText); // times out to cakeMachine idle screen
            } 

            //save order method
            //load order method

        // Display Window
            window.draw(escapeText); // always show escape text
            window.display();
        }

    cout << "\n\n========================\nExit Code: 0\nSuccessful Execution\n" << endl;
    return 0;
}