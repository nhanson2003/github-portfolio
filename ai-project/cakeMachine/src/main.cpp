#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <ctime>
#include <vector>
#include <chrono>

#include <unistd.h>
#include "TabBar.hpp"
#include "MyKeyboard.hpp"
#include "IdleScreen.hpp"
#include "Keypad.hpp"
#include "OrderSearchScreen.hpp"

using namespace std;
using namespace sf;

static bool pickupDateFromMonthDay(const string& monthText, const string& dayText,
                                   string& date, string& error)
{
    if (monthText.empty() || dayText.empty())
    {
        error = "Enter the pickup month and day.";
        return false;
    }

    const int month = atoi(monthText.c_str());
    const int day = atoi(dayText.c_str());
    time_t now = time(NULL);
    tm* localTime = localtime(&now);
    if (!localTime || month < 1 || month > 12 || day < 1)
    {
        error = "Enter a valid pickup month and day.";
        return false;
    }

    const int year = localTime->tm_year + 1900;
    const bool leapYear = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    const int monthDays[] = {31, leapYear ? 29 : 28, 31, 30, 31, 30,
                             31, 31, 30, 31, 30, 31};
    if (day > monthDays[month - 1])
    {
        error = "The pickup day is not valid for that month.";
        return false;
    }

    ostringstream formatted;
    formatted << setw(4) << setfill('0') << year << '-'
              << setw(2) << month << '-' << setw(2) << day;
    date = formatted.str();
    return true;
}


int main() 
{
    set<string> validEmployeeIDs;
    ifstream employeeIDFile("employee_ids.txt");
    if (!employeeIDFile.is_open())
    {
        cerr << "Error opening employee_ids.txt\n";
        return -1;
    }

    string employeeIDLine;
    while (getline(employeeIDFile, employeeIDLine))
    {
        const size_t first = employeeIDLine.find_first_not_of(" \t\r\n");
        if (first != string::npos)
        {
            const size_t last = employeeIDLine.find_last_not_of(" \t\r\n");
            validEmployeeIDs.insert(employeeIDLine.substr(first, last - first + 1));
        }
    }

    MenuCatalog menu;
    string menuError;
    if (!menu.load("menu.txt", menuError))
    {
        cerr << menuError << "\n";
        return -1;
    }
    OrderStore orderStore("orders.csv");

    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != NULL)
        cout << "Current working directory: " << cwd << endl; // debugging cwd



    RenderWindow window(VideoMode::getDesktopMode(), "Cake Machine", Style::Fullscreen);
    MyKeyboard keyboard;

    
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

    Text logoText("CakeMachine", font2, 42);
        logoText.setFillColor(black);

    Clock timeoutClock;
    Clock orderMessageClock;
    int timeoutTime = 10;       // How long (in seconds) before idle timeout; 10 seconds for testing

    //============= Boolean Flags ================

        bool loggedIn = false;      // true if employee is logged in
        bool orderSearch = false;   // boolean flag tells GUI to show order search interface
        bool newEvent = false;      // true if there is a new event (click or key press)

    Vector2f MousePos;          // Holds position of last mouse click | Used to check button clicks
    string employeeID = "";     // stores employee ID input during login
    string orderMessage;
    
    Text enteredID("ID: " + employeeID, font, 24);
    Text lengthTest("ID: 123", font, 24); // test text to get width of longest possible employee ID
    enteredID.setFillColor(black);
    enteredID.setPosition(width / 2 - lengthTest.getGlobalBounds().width / 2, height / 3 - enteredID.getGlobalBounds().height / 2);

    RectangleShape optionsBar(Vector2f(width, height/12));
            Color barColor = black;
            barColor.a = 25;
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


        RectangleShape cancelItemButton(buttonSize);
            cancelItemButton.setFillColor(Color::Transparent);
            cancelItemButton.setOutlineColor(black);
            cancelItemButton.setOutlineThickness(2.f);
            cancelItemButton.setPosition(saveOrderButton.getPosition().x + editOrderButton.getSize().x + 50, genericGuiText);
        Text cancelItemText("Cancel Item", font, 20);
            cancelItemText.setFillColor(black);
            cancelItemText.setPosition(cancelItemButton.getPosition().x + (cancelItemButton.getSize().x / 2) - (cancelItemText.getGlobalBounds().width / 2), 
                                    genericGuiText + (cancelItemButton.getSize().y / 2) - (cancelItemText.getGlobalBounds().height / 2) - 5);                                  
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
    TabBar tabBar(tabBarY, 40, width, height, font, menu); // y=tabBarY, height=40
    OrderSearchScreen searchScreen(font, orderStore);
    Text orderMessageText("", font, 18);
    orderMessageText.setFillColor(Color(150, 25, 25));
    Event event; // create an event object to handle events
    IdleScreen idleScreen(width, height, font); // create idle screen object
    Keypad keypad(width, height, font); // create keypad object

    while (window.isOpen()) 
    {
        window.clear(Color::White);

        newEvent = window.pollEvent(event); // populates event if there is one (click or key press)
        
        if (event.type == Event::Closed || (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape))
                window.close();     //exits while loop and exits program
        

        if (newEvent && event.type == Event::TextEntered && loggedIn)
        {
            if (orderSearch)
                searchScreen.textEntered(event.text.unicode);
            else
            {
                tabBar.textEntered(event.text.unicode);
                orderMessage.clear();
            }
            newEvent = false;
            timeoutClock.restart();
        }

        if (event.type == Event::KeyPressed && newEvent == true)
            {
                if(timeoutClock.getElapsedTime().asSeconds() > timeoutTime) // if timed out,  ignore clicks until screen resets
                                {
                                    newEvent = false; // reset new event
                                    timeoutClock.restart(); // resests due to activity
                                    continue; // continue; ignores the click until screen resets
                                }

                if (event.key.code == Keyboard::BackSpace)
                {
                    if (!loggedIn && !employeeID.empty())
                    {
                        employeeID.pop_back();
                        cout << "LOGIN KEYPAD: Backspace pressed\n";
                    }
                    else if (loggedIn && orderSearch)
                        searchScreen.backspace();
                    else if (loggedIn)
                    {
                        tabBar.backspace();
                        orderMessage.clear();
                    }
                }
                else if (!loggedIn)
                    employeeID += keyboard.check(event, false);
                else if (orderSearch && event.key.code == Keyboard::Enter)
                    searchScreen.enter();

                newEvent = false; // reset new event
                timeoutClock.restart(); // reset timer when there is activity
            }   

        if (newEvent && event.type == Event::MouseWheelScrolled && loggedIn && orderSearch)
        {
            searchScreen.scroll(event.mouseWheelScroll.delta);
            newEvent = false;
            timeoutClock.restart();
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

                                    const int previousTab = tabBar.currentTab;
                                    const size_t previousTabCount = tabBar.tabs.size();
                                    tabBar.check(event, MousePos); // check if tab bar was clicked
                                    if (tabBar.currentTab != previousTab ||
                                        tabBar.tabs.size() != previousTabCount)
                                        orderMessage.clear();

                                    // Check if save order button was clicked
                                    if (saveOrderButton.getGlobalBounds().contains(MousePos)) 
                                    {
                                        orderMessage.clear();
                                        if (tabBar.tabs.empty())
                                            orderMessage = "Start a new order before saving.";
                                        else
                                        {
                                            const ContactScreen& contact = tabBar.tabs[0].order.contactInfo;
                                            if (contact.name.find_first_not_of(" \t") == string::npos)
                                                orderMessage = "Enter the customer's name in Contact Info.";
                                            else if (contact.phone.find_first_not_of(" \t") == string::npos)
                                                orderMessage = "Enter the customer's phone number in Contact Info.";
                                            else if (contact.pickupTime.find_first_not_of(" \t") == string::npos)
                                                orderMessage = "Enter the pickup time in Contact Info.";

                                            string pickupDate;
                                            if (orderMessage.empty())
                                                pickupDateFromMonthDay(contact.pickupMonth, contact.pickupDay,
                                                                       pickupDate, orderMessage);

                                            OrderRecord order;
                                            order.total = 0.0;
                                            if (orderMessage.empty() && tabBar.tabs.size() < 2)
                                                orderMessage = "Add at least one product tab before saving.";
                                            for (size_t i = 1; orderMessage.empty() && i < tabBar.tabs.size(); ++i)
                                            {
                                                OrderItem item;
                                                if (!tabBar.tabs[i].order.selectedItem(item))
                                                    orderMessage = "Complete product, size, cake flavor, and icing where applicable.";
                                                else
                                                {
                                                    order.total += item.price;
                                                    order.items.push_back(item);
                                                }
                                            }

                                            if (orderMessage.empty())
                                            {
                                                const chrono::system_clock::time_point savedAt =
                                                    chrono::system_clock::now();
                                                const long long savedAtMilliseconds =
                                                    chrono::duration_cast<chrono::milliseconds>(
                                                        savedAt.time_since_epoch()).count();
                                                time_t now = chrono::system_clock::to_time_t(savedAt);
                                                tm* localTime = localtime(&now);
                                                char createdAt[32];
                                                if (!localTime || strftime(createdAt, sizeof(createdAt),
                                                                           "%Y-%m-%d %H:%M:%S", localTime) == 0)
                                                    orderMessage = "Could not read the current date and time.";
                                                else
                                                {
                                                    order.id = to_string(savedAtMilliseconds);
                                                    order.customerName = contact.name;
                                                    order.phone = contact.phone;
                                                    order.pickupDate = pickupDate;
                                                    order.pickupTime = contact.pickupTime;
                                                    order.employeeId = employeeID;
                                                    order.status = "Pending";
                                                    ostringstream orderedAt;
                                                    orderedAt << createdAt << '.'
                                                              << setw(3) << setfill('0')
                                                              << savedAtMilliseconds % 1000;
                                                    order.createdAt = orderedAt.str();
                                                    if (!orderStore.save(order, orderMessage))
                                                        cerr << orderMessage << "\n";
                                                    else
                                                    {
                                                        cout << "Saved order " << order.id << ".\n";
                                                        orderMessage = "Order saved as Pending.";
                                                        tabBar.clearTabs();
                                                        tabBar.addContactTab();
                                                    }
                                                }
                                            }
                                            orderMessageClock.restart();
                                        }
                                    }
                                    else if (searchOrdersButton.getGlobalBounds().contains(MousePos)) 
                                        {
                                            cout << "Search Orders Button clicked\n";
                                            orderSearch = true; // switch to order search interface
                                            searchScreen.open();
                                        }  
                                    else if (cancelOrderButton.getGlobalBounds().contains(MousePos)) 
                                        {
                                            cout << "Cancel Order Button clicked\n";

                                            tabBar.clearTabs(); // delete all tabs when order is cancelled
                                            loggedIn = false; // logs out employee
                                            employeeID = ""; // clear employee ID input
                                            cout << "Logging out due to order cancellation.\n\n";
                                            
                                        }
                                    else if (cancelItemButton.getGlobalBounds().contains(MousePos)) 
                                        {
                                            tabBar.closeTab();
                                            cout << "Cancel Item Button clicked\n";
                                            // Handle cancel item button click
                                        }
                                }
                                else if(orderSearch)
                                {
                                    searchScreen.checkClick(MousePos, window.getSize(), orderSearch);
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

                        keypad.draw(window); // draws keypad buttons 

                        enteredID.setString("ID: " + employeeID);

                        if(employeeID.length() == 3 && validEmployeeIDs.count(employeeID) > 0)
                        {
                            loggedIn = true;

                            // no need to add condition to check if there is already a tab, tabs will close during logout
                            tabBar.addContactTab(); // add a new tab for each login
                            
                            cout << "Employee " << employeeID << " logged in successfully.\n\n";
                        }
                        else if(employeeID.length() == 3 && validEmployeeIDs.count(employeeID) == 0)
                        {
                            cout << "===Invalid Employee ID. Cleared input.===\n\n";
                            employeeID = ""; // clear employee ID input
                        }
                        else if(employeeID.length() > 3) // added predominately because of a backspace bug that allowed employeeID to exceed 3 digits. This is a failsafe.
                        {
                            cout << "===Employee ID input exceeded 3 digits. Cleared input.===\n\n";
                            employeeID = ""; // clear employee ID input
                        }

                        window.draw(enteredID); // moved to after to prevent visual bugs and enfore confidentiality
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
                        window.draw(cancelItemButton);
                        window.draw(cancelItemText);

                    // "save order," "cancel order," and "search orders" buttons bottom of screen
                    // Button handling will be done in mouse click event handler above
                    // If "search orders" button clicked, set orderSearch = true
                    // If "save order" button clicked, save order to database
                    // If "cancel order" button clicked, clear current order input



                    // Partial order can be stored and then edited later
                    }
                else if(orderSearch && loggedIn)
                {
                    searchScreen.draw(window);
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

                        // must be the very last thing and only after confirmation that the order is saved
                        tabBar.clearTabs(); // delete all tabs when timed out
                    }
                } 

            //save order method
            //load order method

        // Display Window
            if(loggedIn) // always displayed when logged in
            {
                window.draw(logoText);
                window.draw(topLine);
                window.draw(optionsBar); // draws a semi-transparent bar behind (in front of) buttons

                if(!orderSearch)
                {
                    tabBar.draw(window);
                    if (!orderMessage.empty())
                    {
                        const float elapsed = orderMessageClock.getElapsedTime().asSeconds();
                        if (elapsed >= 2.f)
                            orderMessage.clear();
                        else
                        {
                            orderMessageText.setString(orderMessage);
                            Color messageColor = orderMessage == "Order saved as Pending."
                                ? Color(20, 120, 40) : Color(150, 25, 25);
                            messageColor.a = static_cast<Uint8>(255.f * (1.f - elapsed / 2.f));
                            orderMessageText.setFillColor(messageColor);
                            orderMessageText.setPosition(width * 0.25f, tabBarY + tabBar.getHeight() + 10.f);
                            window.draw(orderMessageText);
                        }
                    }
                }
                //tabBar.renameTab("Sample Item Name"); // testing purposes   
            }


             if(timeoutClock.getElapsedTime().asSeconds() < timeoutTime)
                idleScreen.draw(window, false);
            else
                idleScreen.draw(window, true);

            window.display();
        }

    cout << "\n\n========================\nExit Code: 0\nSuccessful Execution\n" << endl;
    return 0;
}

