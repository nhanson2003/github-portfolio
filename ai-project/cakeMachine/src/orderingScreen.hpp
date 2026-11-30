#pragma once

#include <SFML/Graphics.hpp>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

#include "ContactScreen.hpp"
#include "OrderData.hpp"

class OrderingScreen
{
public:
    ContactScreen contactInfo;

    OrderingScreen(float y, float height, const sf::Font& font, bool isContactInfo,
                   const MenuCatalog& menu)
        : y(y), height(height), font(&font), isContactInfo(isContactInfo), menu(&menu),
          contactInfo(font, y, height), productOpen(false), sizeOpen(false)
    {
    }

    void draw(sf::RenderWindow& window)
    {
        if (isContactInfo)
        {
            contactInfo.draw(window);
            return;
        }

        updateLayout(window.getSize());
        sf::Text priceNotice("Prices are placeholders; edit menu.txt before taking paid orders.",
                             *font, 16);
        priceNotice.setFillColor(sf::Color(145, 75, 20));
        priceNotice.setPosition(productButton.getPosition().x,
                                productButton.getPosition().y - 53.f);
        window.draw(priceNotice);
        drawDropdown(window, productButton, "Product", product.empty() ? "Select a product" : product);
        drawDropdown(window, sizeButton, "Size", size.empty() ? "Select a size" : size);

        if (productOpen)
            drawOptions(window, productButton, menu->products());
        else if (sizeOpen && !product.empty())
            drawOptions(window, sizeButton, menu->sizesFor(product));

        if (!product.empty() && !size.empty())
        {
            double price = 0.0;
            if (menu->priceFor(product, size, price))
            {
                std::ostringstream priceText;
                priceText << "Price: $" << std::fixed << std::setprecision(2) << price;
                sf::Text priceLabel(priceText.str(), *font, 20);
                priceLabel.setFillColor(sf::Color::Black);
                priceLabel.setPosition(productButton.getPosition().x,
                                       sizeButton.getPosition().y + sizeButton.getSize().y + 28.f);
                window.draw(priceLabel);
            }
        }
    }

    void check(const sf::Vector2f& mousePosition, const sf::Vector2u& windowSize)
    {
        if (isContactInfo)
        {
            contactInfo.checkClick(mousePosition, windowSize);
            return;
        }

        updateLayout(windowSize);
        if (productOpen)
        {
            const std::vector<std::string> options = menu->products();
            const int selected = optionAt(productButton, options.size(), mousePosition);
            if (selected >= 0)
            {
                product = options[selected];
                size.clear();
                productOpen = false;
                sizeOpen = false;
                return;
            }
        }
        else if (sizeOpen && !product.empty())
        {
            const std::vector<std::string> options = menu->sizesFor(product);
            const int selected = optionAt(sizeButton, options.size(), mousePosition);
            if (selected >= 0)
            {
                size = options[selected];
                sizeOpen = false;
                return;
            }
        }

        if (productButton.getGlobalBounds().contains(mousePosition))
        {
            productOpen = !productOpen;
            sizeOpen = false;
        }
        else if (sizeButton.getGlobalBounds().contains(mousePosition) && !product.empty())
        {
            sizeOpen = !sizeOpen;
            productOpen = false;
        }
        else
        {
            productOpen = false;
            sizeOpen = false;
        }
    }

    void textEntered(sf::Uint32 unicode)
    {
        if (isContactInfo)
            contactInfo.textEntered(unicode);
    }

    void backspace()
    {
        if (isContactInfo)
            contactInfo.backspace();
    }

    bool selectedItem(OrderItem& item) const
    {
        if (isContactInfo || product.empty() || size.empty())
            return false;
        item.product = product;
        item.size = size;
        return menu->priceFor(product, size, item.price);
    }

private:
    float y;
    float height;
    const sf::Font* font;
    bool isContactInfo;
    const MenuCatalog* menu;
    std::string product;
    std::string size;
    bool productOpen;
    bool sizeOpen;
    sf::RectangleShape productButton;
    sf::RectangleShape sizeButton;

    void updateLayout(const sf::Vector2u& windowSize)
    {
        const float x = windowSize.x * 0.1f;
        const float width = windowSize.x * 0.38f;
        const float top = y + height + 65.f;
        productButton.setSize(sf::Vector2f(width, 48.f));
        productButton.setPosition(x, top + 32.f);
        sizeButton.setSize(sf::Vector2f(width, 48.f));
        sizeButton.setPosition(x, top + 290.f);
    }

    void drawDropdown(sf::RenderWindow& window, const sf::RectangleShape& button,
                      const std::string& label, const std::string& value) const
    {
        sf::Text title(label, *font, 18);
        title.setFillColor(sf::Color::Black);
        title.setPosition(button.getPosition().x, button.getPosition().y - 27.f);
        window.draw(title);

        sf::RectangleShape box = button;
        box.setFillColor(sf::Color::White);
        box.setOutlineColor(sf::Color::Black);
        box.setOutlineThickness(2.f);
        window.draw(box);

        sf::Text text(value, *font, 19);
        text.setFillColor(sf::Color::Black);
        text.setPosition(button.getPosition().x + 10.f, button.getPosition().y + 9.f);
        window.draw(text);
    }

    void drawOptions(sf::RenderWindow& window, const sf::RectangleShape& button,
                     const std::vector<std::string>& options) const
    {
        const float rowHeight = 38.f;
        for (size_t i = 0; i < options.size(); ++i)
        {
            sf::RectangleShape row(sf::Vector2f(button.getSize().x, rowHeight));
            row.setPosition(button.getPosition().x,
                            button.getPosition().y + button.getSize().y + i * rowHeight);
            row.setFillColor(sf::Color::White);
            row.setOutlineColor(sf::Color(110, 110, 110));
            row.setOutlineThickness(1.f);
            window.draw(row);

            sf::Text text(options[i], *font, 17);
            text.setFillColor(sf::Color::Black);
            text.setPosition(row.getPosition().x + 9.f, row.getPosition().y + 7.f);
            window.draw(text);
        }
    }

    int optionAt(const sf::RectangleShape& button, size_t count,
                 const sf::Vector2f& mousePosition) const
    {
        const float rowHeight = 38.f;
        const float top = button.getPosition().y + button.getSize().y;
        if (mousePosition.x < button.getPosition().x ||
            mousePosition.x > button.getPosition().x + button.getSize().x ||
            mousePosition.y < top)
            return -1;
        const size_t index = static_cast<size_t>((mousePosition.y - top) / rowHeight);
        if (index >= count)
            return -1;
        return static_cast<int>(index);
    }
};
