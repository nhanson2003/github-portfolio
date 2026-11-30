#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class ContactScreen
{
public:
    std::string name;
    std::string phone;
    std::string pickupMonth;
    std::string pickupDay;
    std::string pickupTime;

    ContactScreen(const sf::Font& font, float tabY, float tabHeight)
        : font(&font), top(tabY + tabHeight + 45.f), focusedField(-1)
    {
    }

    void draw(sf::RenderWindow& window)
    {
        const float x = window.getSize().x * 0.1f;
        const float width = window.getSize().x * 0.42f;
        const float fieldHeight = 42.f;
        const float rowHeight = 65.f;
        const std::string labels[] = {"Customer name", "Phone number", "Pickup month (1-12)",
                                      "Pickup day", "Pickup time"};
        std::string* values[] = {&name, &phone, &pickupMonth, &pickupDay, &pickupTime};

        sf::Text heading("Customer and pickup details", *font, 26);
        heading.setFillColor(sf::Color::Black);
        heading.setPosition(x, top - 4.f);
        window.draw(heading);

        for (int i = 0; i < 5; ++i)
        {
            const float y = top + 48.f + i * rowHeight;
            sf::Text label(labels[i], *font, 17);
            label.setFillColor(sf::Color::Black);
            label.setPosition(x, y);
            window.draw(label);

            sf::RectangleShape field(sf::Vector2f(width, fieldHeight));
            field.setPosition(x, y + 23.f);
            field.setFillColor(sf::Color::White);
            field.setOutlineThickness(2.f);
            field.setOutlineColor(i == focusedField ? sf::Color(55, 85, 180) : sf::Color::Black);
            window.draw(field);

            sf::Text value(*values[i] + (i == focusedField ? "|" : ""), *font, 19);
            value.setFillColor(sf::Color::Black);
            value.setPosition(x + 9.f, y + 28.f);
            window.draw(value);
        }
    }

    void checkClick(const sf::Vector2f& mousePosition, const sf::Vector2u& windowSize)
    {
        const float x = windowSize.x * 0.1f;
        const float width = windowSize.x * 0.42f;
        const float fieldHeight = 42.f;
        const float rowHeight = 65.f;
        focusedField = -1;
        for (int i = 0; i < 5; ++i)
        {
            const float y = top + 48.f + i * rowHeight + 23.f;
            if (sf::FloatRect(x, y, width, fieldHeight).contains(mousePosition))
            {
                focusedField = i;
                break;
            }
        }
    }

    void textEntered(sf::Uint32 unicode)
    {
        if (focusedField < 0 || unicode < 32 || unicode > 126)
            return;

        std::string* values[] = {&name, &phone, &pickupMonth, &pickupDay, &pickupTime};
        std::string& value = *values[focusedField];
        if (value.size() >= 80)
            return;

        const char character = static_cast<char>(unicode);
        if ((focusedField == 2 || focusedField == 3) &&
            (character < '0' || character > '9' || value.size() >= 2))
            return;
        value += character;
    }

    void backspace()
    {
        if (focusedField < 0)
            return;
        std::string* values[] = {&name, &phone, &pickupMonth, &pickupDay, &pickupTime};
        std::string& value = *values[focusedField];
        if (!value.empty())
            value.erase(value.size() - 1);
    }

private:
    const sf::Font* font;
    float top;
    int focusedField;
};
