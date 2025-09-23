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

    Tab(float width, float height, float x, float y, const Font& font, const string& title, bool contactInfo) 
        : width(width), height(height), x(x), y(y), order(y, height, font, contactInfo)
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

    void draw(RenderWindow& window) 
    {
        window.draw(shape);
        window.draw(label);
    }

    void check(Event& event, const Vector2f& mousePos) 
    {
        order.check(event, mousePos);
    }
};

class TabBar {
public:
    vector<Tab> tabs;
    float y, height;
    const Font& font;
    float windowWidth;
    int currentTab = -1;
    float tabBarWidth;
    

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
        
        tabBarWidth = (windowWidth - (windowWidth / 6)); // initial tab width before any tabs are added
    }

    void addTab(const string& title) 
    {
        float tabWidth = tabBarWidth / tabs.size(); // 5/6 * 1 / number of tabs ( + 1 is contact tab )

        // Resize all existing tabs
        for (size_t i = 1; i < tabs.size(); ++i) 
        {
            tabs[i].setSize(tabWidth, height);
            tabs[i].setPosition((windowWidth / 6) + ((i - 1) * tabWidth), y);
        } 

        // Add new tab
        Tab newTab(tabWidth, height, (windowWidth / 6) + ((tabs.size() - 1) * tabWidth), y, font, title, false);
        tabs.push_back(newTab);
        currentTab = tabs.size() - 1; // select the new tab
    }

    void addContactTab() 
    {
        // Add new tab
        Tab newTab(windowWidth / 6, height, 0, y, font, "Contact Info", true);
        tabs.push_back(newTab);
        currentTab = 0;
    }

    void draw(RenderWindow& window) 
    {
        for (auto& tab : tabs) 
        {
            if(&tab == &tabs[currentTab])
            {
                tab.shape.setFillColor(Color(Color(100, 100, 150, 50))); // highlight selected tab
                tab.drawOrder(window); // draw the ordering screen for the selected tab
            }
            else
                tab.shape.setFillColor(Color::White);

            tab.draw(window);
            
        }

        if(tabs.size() < 6) // limit to 6 tabs for now
        {
            addTabButton.setPosition((tabs.size()-1) * (tabBarWidth / tabs.size()) + windowWidth / 6, y);
            addTabLabel.setPosition(addTabButton.getPosition().x + height/2 - addTabLabel.getLocalBounds().width/2, 
                                    addTabButton.getPosition().y + height/2 - addTabLabel.getLocalBounds().height/2 - 5);
            
            window.draw(addTabButton);
            window.draw(addTabLabel);
        }
    }

    void check(Event& event, const Vector2f& mousePos) 
    {
        //checks add tab button
        if (addTabButton.getGlobalBounds().contains(mousePos) && tabs.size() < 6)
        {
            float tabWidth = tabBarWidth / (tabs.size() < 5 ? (tabs.size() + 1) : (tabs.size()));

            // Add new tab
            Tab newTab(tabWidth, height, ((tabs.size() - 1) * tabWidth) + windowWidth / 6, y, font, "Item " + to_string(tabs.size()), false);
            tabs.push_back(newTab);

            //select the new tab and deselect previous
            currentTab = tabs.size() - 1;

            // Resize all tabs
            for (size_t i = 1; i < tabs.size(); ++i) 
                {
                    tabs[i].setSize(tabWidth, height);
                    tabs[i].setPosition((windowWidth / 6) + ((i - 1) * tabWidth), y);
                }

            //cout << "Added new tab. Total tabs: " << tabs.size() << "\n";
        }

        // Check if any tab was clicked and each tab itself
        for (size_t i = 0; i < tabs.size(); ++i) 
        {
            if (tabs[i].shape.getGlobalBounds().contains(mousePos)) 
                currentTab = i;
            tabs[i].check(event, mousePos); // check each tab's ordering screen   
        }

    }

    void closeTab()
    {
        if(currentTab != 0)
        {

           tabs.erase(tabs.begin() + currentTab);

            // Resize remaining tabs
            if(tabs.size() > 1)
            {
                float tabWidth = tabBarWidth / tabs.size();

                for (size_t i = 1; i < tabs.size(); ++i) 
                {
                    tabs[i].setSize(tabWidth, height);
                    tabs[i].setPosition((windowWidth / 6) + ((i - 1) * tabWidth), y);
                    tabs[i].rename(i - 1); // rename to maintain order
                }
                currentTab = min(currentTab, (int)tabs.size() - 1); // adjust currentTab index
            }
            else
            {
                currentTab = 0; // no tabs left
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
        currentTab = 0;
    }
};