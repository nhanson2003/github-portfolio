
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>

using namespace sf;

enum Screen { EMPLOYEE_ID, MAIN_MENU };

int main() {
    RenderWindow window(VideoMode(800, 600), "Cake Shop Order System");
    Screen currentScreen = EMPLOYEE_ID;
    std::string employeeId = "";

    Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Could not load font!\n";
        return -1;
    }

    Text prompt("Enter Employee ID:", font, 32);
    prompt.setFillColor(Color::Black);
    prompt.setPosition(100, 200);

    Text input("", font, 32);
    input.setFillColor(Color::Blue);
    input.setPosition(100, 250);

    // Menu buttons
    Text makeOrder("Make Order", font, 32);
    makeOrder.setFillColor(Color::Black);
    makeOrder.setPosition(100, 200);

    Text searchOrders("Search Orders", font, 32);
    searchOrders.setFillColor(Color::Black);
    searchOrders.setPosition(100, 300);

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();

            if (currentScreen == EMPLOYEE_ID) {
                if (event.type == Event::TextEntered) {
                    if (event.text.unicode == '\r' || event.text.unicode == '\n') {
                        if (!employeeId.empty()) {
                            currentScreen = MAIN_MENU;
                        }
                    } else if (event.text.unicode == 8) { // Backspace
                        if (!employeeId.empty())
                            employeeId.pop_back();
                    } else if (event.text.unicode < 128 && isprint(event.text.unicode)) {
                        employeeId += static_cast<char>(event.text.unicode);
                    }
                }
            } else if (currentScreen == MAIN_MENU) {
                if (event.type == Event::MouseButtonPressed) {
                    Vector2i mousePos = Mouse::getPosition(window);
                    if (makeOrder.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                        // TODO: Go to order screen
                        std::cout << "Make Order pressed\n";
                    }
                    if (searchOrders.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                        // TODO: Go to search orders screen
                        std::cout << "Search Orders pressed\n";
                    }
                }
            }
        }

        window.clear(Color::White);

        if (currentScreen == EMPLOYEE_ID) {
            window.draw(prompt);
            input.setString(employeeId);
            window.draw(input);
        } else if (currentScreen == MAIN_MENU) {
            window.draw(makeOrder);
            window.draw(searchOrders);
        }

        window.display();
    }
    return 0;
}
