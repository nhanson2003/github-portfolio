#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

#include "OrderingScreen.hpp"

using namespace sf;
using namespace std;

class Tab {
public:
    RectangleShape shape;
    Text label;
    float width, height, x, y;
    OrderingScreen order;

    Tab(float width, float height, float x, float y, const Font& font, const string& title) 
        : width(width), height(height), x(x), y(y), order(y, height, font)
    {
        shape.setSize(Vector2f(width, height));
        shape.setPosition(x, y);
        shape.setOutlineColor(Color::Black);
        shape.setOutlineThickness(1.f);

        label.setFont(font);
        label.setString(title);
        label.setCharacterSize(18);
        label.setFillColor(Color::Black);
        // Center label in tab
        label.setPosition(x + width/2 - label.getLocalBounds().width/2, y + height/2 - label.getLocalBounds().height/2 - 5);
    }

    void setSize(float width, float height) 
    {
        shape.setSize(Vector2f(width, height));
    }

    void setPosition(float x, float y) 
    {
        shape.setPosition(x, y);
        label.setPosition(x + shape.getSize().x/2 - label.getLocalBounds().width/2, y + shape.getSize().y/2 - label.getLocalBounds().height/2 - 5);
    }

    void rename(int newIndex) 
    {
        label.setString("Item " + to_string(newIndex + 1));
    }

    void rename(int newIndex, string& name) 
    {
        label.setString("Item " + to_string(newIndex + 1) + ": " + name);
    }

    void centerLabel()
    {
        label.setPosition(x + width/2 - label.getLocalBounds().width/2, y + height/2 - label.getLocalBounds().height/2 - 5);
    }

    void drawOrder(RenderWindow& window)
    {
        order.draw(window);
    }
};

class TabBar {
public:
    vector<Tab> tabs;
    float y, height;
    const Font& font;
    float windowWidth;
    int currentTab = -1;
    

    RectangleShape addTabButton;
    Text addTabLabel;

    TabBar(float y, float height, float windowWidth, const Font& font)
        : y(y), height(height), windowWidth(windowWidth), font(font),
          addTabButton(Vector2f(height, height)),
          addTabLabel("+", font, 18)
    {
        addTabButton.setOutlineColor(Color::Black);
        addTabButton.setOutlineThickness(1.f);
        addTabButton.setSize(Vector2f(height, height));
        addTabLabel.setFillColor(Color::Black);
    }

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
        currentTab = tabs.size() - 1;
    }

    void draw(RenderWindow& window) 
    {
        for (auto& tab : tabs) 
        {
            if(&tab == &tabs[currentTab])
                tab.shape.setFillColor(Color(Color(100, 100, 150, 50))); // highlight selected tab
            else
                tab.shape.setFillColor(Color::White);

            window.draw(tab.shape);
            window.draw(tab.label);
            tab.drawOrder(window);
        }

        if(tabs.size() < 5) // limit to 5 tabs for now
        {
            addTabButton.setPosition(tabs.size() * (windowWidth / (tabs.size() + 1)), y);
            addTabLabel.setPosition(addTabButton.getPosition().x + height/2 - addTabLabel.getLocalBounds().width/2, 
                                    addTabButton.getPosition().y + height/2 - addTabLabel.getLocalBounds().height/2 - 5);
            
            window.draw(addTabButton);
            window.draw(addTabLabel);
        }
    }

    void check(const Vector2f& mousePos) 
    {
        //checks add tab button
        if (addTabButton.getGlobalBounds().contains(mousePos) && tabs.size() < 5)
        {
            float tabWidth = windowWidth / (tabs.size() < 4 ? (tabs.size() + 2) : (tabs.size() + 1));

            // Add new tab
            Tab newTab(tabWidth, height, tabs.size() * tabWidth, y, font, "Item " + to_string(tabs.size() + 1));
            tabs.push_back(newTab);

            //select the new tab and deselect previous
            currentTab = tabs.size() - 1;

            // Resize all tabs
            for (size_t i = 0; i < tabs.size(); ++i) 
                {
                    tabs[i].setSize(tabWidth, height);
                    tabs[i].setPosition(i * tabWidth, y);
                }

            //cout << "Added new tab. Total tabs: " << tabs.size() << "\n";
        }

        // Check if any tab was clicked
        for (size_t i = 0; i < tabs.size(); ++i) 
        {
            if (tabs[i].shape.getGlobalBounds().contains(mousePos)) 
                currentTab = i;
        }
    }

    void closeTab()
    {
        if(currentTab != -1)
        {
            tabs.erase(tabs.begin() + currentTab);
            // Resize remaining tabs
            if(tabs.size() > 0)
            {
                float tabWidth = windowWidth / (tabs.size() + 1);
                for (size_t i = 0; i < tabs.size(); ++i) 
                {
                    tabs[i].setSize(tabWidth, height);
                    tabs[i].setPosition(i * tabWidth, y);
                    tabs[i].rename(i); // rename to maintain order
                }
                currentTab = min(currentTab, (int)tabs.size() - 1); // adjust currentTab index
            }
            else
            {
                currentTab = -1; // no tabs left
            }
        }
    }

    void renameTab(string name)
    {
        tabs[currentTab].rename(currentTab, name);
        tabs[currentTab].centerLabel();
    }

    void clearTabs()
    {
        tabs.clear();
        currentTab = -1;
    }
};