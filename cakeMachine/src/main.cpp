#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include <unistd.h>
#include "tabBar.hpp"

using namespace std;
using namespace sf;

int searchMethod(string search)
{
    //search handler
    cout << "Search Orders using: " << search << "\n";

    return 0;
}

int loadOrder(string orderID)
{
    //load order handler
    cout << "Loading Order ID: " << orderID << "\n";

    // opens an instance or main ordering screen with order loaded into be edited over the search screen
    // changes searchOrder button to back to the search screen

    // automatically saves changes to the order when exiting back to search screen or main screen

    return 0;
}

string keyboardEvent(Event event, bool loggedIn)
{
    if(loggedIn)
    {    
        if(event.key.code == Keyboard::A)
            return event.key.shift ?  "A" : "a";
        else if(event.key.code == Keyboard::B)
            return event.key.shift ? "B" : "b";
        else if(event.key.code == Keyboard::C)
            return event.key.shift ? "C" : "c";
        else if(event.key.code == Keyboard::D)
            return event.key.shift ? "D" : "d";
        else if(event.key.code == Keyboard::E)
            return event.key.shift ? "E" : "e";
        else if(event.key.code == Keyboard::F)
            return event.key.shift ? "F" : "f";
        else if(event.key.code == Keyboard::G)
            return event.key.shift ? "G" : "g";
        else if(event.key.code == Keyboard::H)
            return event.key.shift ? "H" : "h";
        else if(event.key.code == Keyboard::I)
            return event.key.shift ? "I" : "i";
        else if(event.key.code == Keyboard::J)
            return event.key.shift ? "J" : "j";
        else if(event.key.code == Keyboard::K)
            return event.key.shift ? "K" : "k";
        else if(event.key.code == Keyboard::L)
            return event.key.shift ? "L" : "l";
        else if(event.key.code == Keyboard::M)
            return event.key.shift ? "M" : "m";
        else if(event.key.code == Keyboard::N)
            return event.key.shift ? "N" : "n";
        else if(event.key.code == Keyboard::O)
            return event.key.shift ? "O" : "o";
        else if(event.key.code == Keyboard::P)
            return event.key.shift ? "P" : "p";
        else if(event.key.code == Keyboard::Q)
            return event.key.shift ? "Q" : "q";
        else if(event.key.code == Keyboard::R)
            return event.key.shift ? "R" : "r";
        else if(event.key.code == Keyboard::S)
            return event.key.shift ? "S" : "s";
        else if(event.key.code == Keyboard::T)
            return event.key.shift ? "T" : "t";
        else if(event.key.code == Keyboard::U)
            return event.key.shift ? "U" : "u";
        else if(event.key.code == Keyboard::V)
            return event.key.shift ? "V" : "v";
        else if(event.key.code == Keyboard::W)
            return event.key.shift ? "W" : "w";
        else if(event.key.code == Keyboard::X)
            return event.key.shift ? "X" : "x";
        else if(event.key.code == Keyboard::Y)
            return event.key.shift ? "Y" : "y";
        else if(event.key.code == Keyboard::Z)
            return event.key.shift ? "Z" : "z";
        else return ""; // Return empty string for non-handled keys
    }
    else
    {
        if(event.key.code == Keyboard::Num1)
            return "1";
        else if(event.key.code == Keyboard::Num2)
            return "2";
        else if(event.key.code == Keyboard::Num3)
            return "3";
        else if(event.key.code == Keyboard::Num4)
            return "4";
        else if(event.key.code == Keyboard::Num5)
            return "5";
        else if(event.key.code == Keyboard::Num6)
            return "6";
        else if(event.key.code == Keyboard::Num7)
            return "7";
        else if(event.key.code == Keyboard::Num8)
            return "8";
        else if(event.key.code == Keyboard::Num9)
            return "9";
        else if(event.key.code == Keyboard::Num0)
            return "0";
        else return ""; // Return empty string for non-handled keys
    }
}


int main() 
{

    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != NULL)
        cout << "Current working directory: " << cwd << endl; // debugging cwd



    RenderWindow window(VideoMode::getDesktopMode(), "Cake Machine", Style::Fullscreen);

    
    window.clear(Color::White);
    window.display();

    // ======== Fonts ========
    Font font;
    if (!font.loadFromFile("assets/arial.ttf")) 
        {
            cerr << "Error loading font\n";
            return -1;
        }

    Font font2;
    if(!font2.loadFromFile("assets/BigCaslon.ttf"))
        {
            cerr << "Error loading font2\n";
            return -1;
        }

    // ========= Colors =========
    // This was done as a test to see if there was any performance benefit.
    Color green = Color::Green;
    Color blue = Color::Blue;
    Color black = Color::Black;

    // ======== Constants =======
    float width = window.getSize().x;
    float height = window.getSize().y;


    Text idleText("Welcome to the Cake Machine!", font, 24);
    idleText.setFillColor(black);
    idleText.setPosition(width / 2 - idleText.getGlobalBounds().width / 2, height / 3 - idleText.getGlobalBounds().height / 2);
    
    Text escapeText("Press ESC to exit", font, 16);
    escapeText.setFillColor(black);
    escapeText.setPosition(width - escapeText.getGlobalBounds().width - 20, height - escapeText.getGlobalBounds().height - 10);

    Text logoText("CakeMachine", font2, 42);
        logoText.setFillColor(black);

    Clock timeoutClock;
    int timeoutTime = 10;       // How long (in seconds) before idle timeout; 10 seconds for testing

    //============= Boolean Flags ================

        bool loggedIn = false;      // true if employee is logged in
        bool orderSearch = false;   // boolean flag tells GUI to show order search interface
        bool newEvent = false;      // true if there is a new event (click or key press)
        bool savedOrder = false;    // true if Order is loaded from past orders. Used for cancel button logic
        bool orderFound = false;

    Vector2f MousePos;          // Holds position of last mouse click | Used to check button clicks
    string employeeID = "";     // stores employee ID input during login
    string search = "";         // stores the search, whenever search button is pressed, this is used to query the database/csv
    
    Text enteredID("ID: " + employeeID, font, 24);
    Text lengthTest("ID: 123", font, 24); // test text to get width of longest possible employee ID
    enteredID.setFillColor(black);
    enteredID.setPosition(width / 2 - lengthTest.getGlobalBounds().width / 2, height / 3 - enteredID.getGlobalBounds().height / 2);

    RectangleShape optionsBar(Vector2f(width, height/12));
            Color barColor = black;
            barColor.a = 35;
            optionsBar.setFillColor(barColor);
            optionsBar.setPosition(0, height - optionsBar.getGlobalBounds().height);
    
    RectangleShape topLine(Vector2f(width, 1));
            topLine.setFillColor(black);

        

    // ==================== Buttons ====================
    
    Vector2f buttonSize(width/5, optionsBar.getGlobalBounds().height/1.45);
    float genericGuiText = height - optionsBar.getSize().y + buttonSize.y/4;

    // ======= GUI Buttons =======
        RectangleShape searchOrdersButton(Vector2f(width / 5, logoText.getGlobalBounds().height * 1.35));
            searchOrdersButton.setFillColor(Color::Transparent);
            searchOrdersButton.setOutlineColor(black);
            searchOrdersButton.setOutlineThickness(1.f);
            searchOrdersButton.setPosition(width - (searchOrdersButton.getGlobalBounds().width + 50), height/60);
        Text searchOrdersText("Search Orders", font, 20);
            searchOrdersText.setFillColor(black);
            searchOrdersText.setPosition(width - (searchOrdersButton.getGlobalBounds().width + 50) + (searchOrdersButton.getSize().x / 2) - (searchOrdersText.getGlobalBounds().width / 2), 
                                        height/60 + (searchOrdersButton.getSize().y / 2) - (searchOrdersText.getGlobalBounds().height / 2) - 5);
        
        logoText.setPosition(width / 40, searchOrdersButton.getPosition().y - 5);
        topLine.setPosition(0, searchOrdersButton.getPosition().y + logoText.getGlobalBounds().height + logoText.getGlobalBounds().height / 2);

        RectangleShape cancelOrderButton(buttonSize);
            cancelOrderButton.setFillColor(Color::Transparent);
            cancelOrderButton.setOutlineColor(black);
            cancelOrderButton.setOutlineThickness(2.f);
            cancelOrderButton.setPosition(window.getSize().x / 50, genericGuiText);
        Text cancelOrderText("Cancel Order", font, 20);
            cancelOrderText.setFillColor(black);
            cancelOrderText.setPosition(cancelOrderButton.getPosition().x + (cancelOrderButton.getSize().x / 2) - (cancelOrderText.getGlobalBounds().width / 2), 
                                    genericGuiText + (cancelOrderButton.getSize().y / 2) - (cancelOrderText.getGlobalBounds().height / 2) - 5);
        
        RectangleShape editOrderButton(buttonSize);
            editOrderButton.setFillColor(Color::Transparent);
            editOrderButton.setOutlineColor(black);
            editOrderButton.setOutlineThickness(2.f);
            editOrderButton.setPosition(cancelOrderButton.getPosition().x + cancelOrderButton.getSize().x + 50, genericGuiText);
        Text editOrderText("Edit Order", font, 20);
            editOrderText.setFillColor(black);
            editOrderText.setPosition(editOrderButton.getPosition().x + (editOrderButton.getSize().x / 2) - (editOrderText.getGlobalBounds().width / 2), 
                                    genericGuiText + (editOrderButton.getSize().y / 2) - (editOrderText.getGlobalBounds().height / 2) - 5);

        RectangleShape saveOrderButton(buttonSize);
                    saveOrderButton.setFillColor(Color::Transparent);
                    saveOrderButton.setOutlineColor(black);
                    saveOrderButton.setOutlineThickness(2.f);
                    saveOrderButton.setPosition(editOrderButton.getPosition().x + editOrderButton.getSize().x + 50, genericGuiText);
                Text saveOrderText("Save Order", font, 20);
                    saveOrderText.setFillColor(black);
                    saveOrderText.setPosition(saveOrderButton.getPosition().x + (saveOrderButton.getSize().x / 2) - (saveOrderText.getGlobalBounds().width / 2), 
                                            genericGuiText + (saveOrderButton.getSize().y / 2) - (saveOrderText.getGlobalBounds().height / 2) - 5);

        // ======= Search Bar ========

        RectangleShape orderSearchBar(Vector2f(width / 1.5, height / 20));
                    orderSearchBar.setPosition((window.getSize().x - orderSearchBar.getGlobalBounds().width - width / 5) / 2 + 50, height / 12);
                    orderSearchBar.setFillColor(Color::Transparent);
                    orderSearchBar.setOutlineColor(black);
                    orderSearchBar.setOutlineThickness(2.f);
       
        RectangleShape searchButton(Vector2f(window.getSize().x - orderSearchBar.getGlobalBounds().width - window.getPosition().x - 300, height / 20)); 
                    searchButton.setPosition(orderSearchBar.getPosition().x + orderSearchBar.getGlobalBounds().width + 20, height / 12);
                    searchButton.setFillColor(Color::Transparent);
                    searchButton.setOutlineColor(black);
                    searchButton.setOutlineThickness(2.f);

        Text orderSearchText("Search", font, 24);
                orderSearchText.setFillColor(black);
                orderSearchText.setPosition(searchButton.getPosition().x + (searchButton.getSize().x / 2) - (orderSearchText.getGlobalBounds().width / 2), 
                                            searchButton.getPosition().y + (searchButton.getSize().y / 2) - (orderSearchText.getGlobalBounds().height / 2) - 5);

        Text enteredSearch("" + search, font, 24);
                enteredSearch.setFillColor(black);
                enteredSearch.setPosition(orderSearchBar.getPosition().x + 10, orderSearchBar.getPosition().y + (orderSearchBar.getGlobalBounds().height / 2.8 - enteredSearch.getGlobalBounds().height / 2));
                    
    
        // ======= Keypad Buttons =======
        map<string, CircleShape> keypadButtons; // easier to keep these here instead of in a method
        map<string, Text> keypadButtonTexts; // used only for text on buttons not for input checking

        float buttonRadius = width / 40.f; // button radius scales with window size
        float offset = buttonRadius / 3.f; // space between buttons
        for (int i = 1; i <= 10; ++i)  // create keypad buttons 1-9 and 0
        {
            CircleShape button(buttonRadius);
            button.setFillColor(Color::Transparent);
            button.setOutlineColor(black);
            button.setOutlineThickness(2.f);

            button.setPosition(((width / 2) - (buttonRadius*3 + offset)) + ((i-1) % 3) * (buttonRadius * 2 + offset),
                            ((height / 2.5) + (buttonRadius + offset)) + ((i-1) / 3) * (buttonRadius * 2 + offset));
            
            if(i == 10) // position 0 button
                button.setPosition(((width / 2) - (buttonRadius*3 + offset)) + (1) * (buttonRadius * 2 + offset), 
                                ((height / 2.5) + (buttonRadius + offset)) + (3) * (buttonRadius * 2 + offset));
            
            keypadButtons[to_string(i%10)] = button;


            Text buttonText(to_string(i%10), font, 24);
            buttonText.setFillColor(black);

            buttonText.setPosition((width / 2) - (buttonRadius*3 + offset) + ((i-1) % 3) * (buttonRadius * 2 + offset) + buttonRadius - buttonText.getGlobalBounds().width / 2,
                                ((height / 2.5) + (buttonRadius + offset - 4)) + ((i-1) / 3) * (buttonRadius * 2 + offset) + buttonRadius - buttonText.getGlobalBounds().height / 2);

            if(i == 10) // position 0 buttons text
                buttonText.setPosition((width / 2) - (buttonRadius*3 + offset) + (1) * (buttonRadius * 2 + offset) + buttonRadius - buttonText.getGlobalBounds().width / 2,
                                    ((height / 2.5) + (buttonRadius + offset - 4)) + (3) * (buttonRadius * 2 + offset) + buttonRadius - buttonText.getGlobalBounds().height / 2);
            
            keypadButtonTexts[to_string(i%10)] = buttonText;
        }  
    
        // ==============================================================

    float tabBarY = topLine.getPosition().y + topLine.getSize().y; // place below topLine
    TabBar tabBar(tabBarY, 40, width, font); // y=tabBarY, height=40

    while (window.isOpen()) 
    {
        window.clear(Color::White);

        Event event; // create an event object to handle events
        newEvent = window.pollEvent(event); // populates event if there is one (click or key press)
        
        if (event.type == Event::Closed || (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape))
                window.close();     //exits while loop and exits program

        if (event.type == Event::KeyPressed) 
            {
                if(event.key.code == Keyboard::BackSpace && !employeeID.empty() && !loggedIn) // handle backspace during login
                    {
                        employeeID.pop_back(); // remove last character from employee ID input
                        cout << "LOGIN KEYPAD: Backspace pressed\n";
                    }
                else if(!loggedIn) // ignore other key presses if not logged in
                    {
                        employeeID += keyboardEvent(event, loggedIn);
                        cout << "LOGIN KEYPAD: Key " << employeeID.substr(employeeID.length() - 1) << " pressed === EmployeeId: " << employeeID << "\n";
                    }

                if(orderSearch)
                {
                    if(event.key.code == Keyboard::Backspace && !search.empty())
                        search.pop_back();
                    else if(event.key.code == Keyboard::Enter && !search.empty())
                    {
                        searchMethod(search);
                        orderFound = true; // only for testing
                        // search handler
                    }
                    else
                    {
                        search += keyboardEvent(event, loggedIn);
                    }
                        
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
                                    timeoutClock.restart(); // resests due to activity
                                    continue; // continue; ignores the click until screen resets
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
                                }
                                else if(orderSearch)
                                {
                                    if(searchButton.getGlobalBounds().contains(MousePos) && !search.empty())
                                        {
                                            //search handler (or set flag and handle elsewhere)
                                            searchMethod(search);
                                            orderFound = true; // testing purposes
                                        }

                                    if(orderFound)
                                    {
                                        if(editOrderButton.getGlobalBounds().contains(MousePos))
                                            {
                                                //loads order into ordering screen
                                                cout << "Edit Order Button clicked\n";
                                            }
                                        else if(cancelOrderButton.getGlobalBounds().contains(MousePos)) 
                                            {
                                                // sets flag | ignored on baking list, not deleted. Can still be found.
                                                cout << "Cancel Order Button clicked\n";
                                                // Handle cancel order button click
                                            }
                                    }
                                }


                                    newEvent = false; // reset new event
                                    timeoutClock.restart(); // reset timer when there is activity
                                
                        }

            }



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

                        Text loginPrompt("Enter Employee ID:", font, 24);
                        loginPrompt.setFillColor(Color::Black);
                        loginPrompt.setPosition(width / 2 - loginPrompt.getGlobalBounds().width / 2, height / 3 - loginPrompt.getGlobalBounds().height / 2 - 50);
                        window.draw(loginPrompt); 

                    
                        enteredID.setString("ID: " + employeeID);
                        window.draw(enteredID); 

                        if(employeeID.length() == 3 && employeeID == "123") // temp hardcoded employee ID for testing
                        {
                            loggedIn = true;
                            tabBar.addTab("Item " + to_string(tabBar.tabs.size() + 1)); // add a new tab for each login
                            cout << "Employee " << employeeID << " logged in successfully.\n\n";
                        }
                        else if(employeeID.length() == 3 && employeeID != "123")
                        {
                            cout << "===Invalid Employee ID. Cleared input.===\n\n";
                            employeeID = ""; // clear employee ID input
                        }
                    }
                // ====== ordering system =======
                else if(!orderSearch && loggedIn)
                    {
                        window.draw(saveOrderButton);
                        window.draw(saveOrderText);
                        window.draw(searchOrdersButton);
                        window.draw(searchOrdersText);
                        window.draw(cancelOrderButton);
                        window.draw(cancelOrderText);

                    // "save order," "cancel order," and "search orders" buttons bottom of screen
                    // Button handling will be done in mouse click event handler above
                    // If "search orders" button clicked, set orderSearch = true
                    // If "save order" button clicked, save order to database
                    // If "cancel order" button clicked, clear current order input



                    // Partial order can be stored and then edited later
                    }
                else if(orderSearch && loggedIn)
                {
                    window.draw(orderSearchBar);
                    window.draw(searchButton);
                    window.draw(orderSearchText);
                    enteredSearch.setString(search);
                    window.draw(enteredSearch);

                    //handle search bar logic above;

                    //default displays previously taken orders or upcoming orders?
                    //display orders here based on search criteria
                    
                    if(orderFound)
                        {
                            window.draw(cancelOrderButton);
                            window.draw(cancelOrderText);
                            window.draw(editOrderButton);
                            window.draw(editOrderText);
                        }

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
                    if(loggedIn)
                    {
                        cout << "\n ==================== TIMEOUT ====================\n\n Logging " << employeeID << " out." << endl;

                        //Save order progress if needed

                        //signs out employee and sets loggedIn = false
                        employeeID = ""; // clear employee ID input
                        orderSearch = false;
                        loggedIn = false;
                        orderFound = false;
                    }

                    window.draw(idleText); // times out to cakeMachine idle screen
                } 

            //save order method
            //load order method

        // Display Window
            if(loggedIn) // always displayed when logged in
            {
                window.draw(logoText);
                window.draw(topLine);
                window.draw(optionsBar); // draws a semi-transparent bar behind (in front of) buttons
            }

            window.draw(escapeText); // always show escape text
            tabBar.draw(window);
            window.display();
        }

    cout << "\n\n========================\nExit Code: 0\nSuccessful Execution\n" << endl;
    return 0;
}

