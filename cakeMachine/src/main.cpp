#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <vector>

using namespace std;
using namespace sf;

int main() {
    // Create the main window
    RenderWindow window(VideoMode(800, 600), "Cake Machine");

    // Load a font
    Font font;
    if (!font.loadFromFile("arial.ttf")) {
        cerr << "Error loading font\n";
        return -1;
    }

    // Create a text object
    Text text("Welcome to the Cake Machine!", font, 24);
    text.setFillColor(Color::White);
    text.setPosition(200, 50);

    // Main loop
    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();
        }

        // Clear the window
        window.clear(Color::Black);

        // Draw the text
        window.draw(text);

        // Display the contents of the window
        window.display();
    }

    return 0;
}