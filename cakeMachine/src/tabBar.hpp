#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

using namespace sf;
using namespace std;

class Tab {
public:
    RectangleShape shape;
    Text label;

    Tab(float width, float height, float x, float y, const Font& font, const string& title) {
        shape.setSize(Vector2f(width, height));
        shape.setPosition(x, y);
        shape.setFillColor(Color(200, 200, 200));
        shape.setOutlineColor(Color::Black);
        shape.setOutlineThickness(1.f);

        label.setFont(font);
        label.setString(title);
        label.setCharacterSize(18);
        label.setFillColor(Color::Black);
        // Center label in tab
        label.setPosition(x + width/2 - label.getLocalBounds().width/2, y + height/2 - label.getLocalBounds().height/2 - 5);
    }

    void setSize(float width, float height) {
        shape.setSize(Vector2f(width, height));
    }
    void setPosition(float x, float y) {
        shape.setPosition(x, y);
        label.setPosition(x + shape.getSize().x/2 - label.getLocalBounds().width/2, y + shape.getSize().y/2 - label.getLocalBounds().height/2 - 5);
    }
};

class TabBar {
public:
    vector<Tab> tabs;
    float y, height;
    const Font& font;
    float windowWidth;

    TabBar(float y, float height, float windowWidth, const Font& font)
        : y(y), height(height), windowWidth(windowWidth), font(font) {}

    void addTab(const string& title) 
    {
        float tabWidth = windowWidth / (tabs.size() + 2);
        // Resize all existing tabs
        for (size_t i = 0; i < tabs.size(); ++i) 
        {
            tabs[i].setSize(tabWidth, height);
            tabs[i].setPosition(i * tabWidth, y);
        }

        // Add new tab
        Tab newTab(tabWidth, height, tabs.size() * tabWidth, y, font, title);
        tabs.push_back(newTab);
    }

    void draw(RenderWindow& window) 
    {
        for (auto& tab : tabs) 
        {
            window.draw(tab.shape);
            window.draw(tab.label);
        }
    }
};