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
        : contactInfo(font, y, height), y(y), height(height), font(&font),
          isContactInfo(isContactInfo), menu(&menu),
          productOpen(false), sizeOpen(false), flavorOpen(false), icingOpen(false),
          creamCheeseNuts(false), focusedTextField(-1)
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
        drawDropdown(window, productButton, "Product",
                     product.empty() ? "Select a product" : product);
        drawDropdown(window, sizeButton, "Size",
                     size.empty() ? "Select a size" : size);

        if (isCake())
        {
            drawDropdown(window, flavorButton, "Cake flavor",
                         cakeFlavor.empty() ? "Select a flavor" : cakeFlavor);
            drawDropdown(window, icingButton, "Icing",
                         icing.empty() ? "Select icing" : icing);
            if (icing == "Cream cheese")
                drawNutsOption(window);
        }

        if (isCake() || isCookieCake())
        {
            drawTextField(window, writingField, "Writing", writing,
                          "Enter writing for the cake", 0);
            drawTextField(window, decorationsField, "Decorations", decorations,
                          "Describe decorations", 1);
        }
        else if (isCutOuts())
        {
            drawTextField(window, shapeField, "Cookie shape", cookieShape,
                          "Enter the shape to cut", 2);
            drawTextField(window, decorationsField, "Decorations", decorations,
                          "Describe what to draw", 1);
        }
        else if (isCupcakes())
        {
            drawTextField(window, decorationsField, "Decorations", decorations,
                          "Describe cupcake decorations", 1);
        }

        drawPrice(window);

        if (productOpen)
            drawOptions(window, productButton, menu->products());
        else if (sizeOpen && !product.empty())
            drawOptions(window, sizeButton, menu->sizesFor(product));
        else if (flavorOpen && isCake())
            drawOptions(window, flavorButton, cakeFlavors());
        else if (icingOpen && isCake())
            drawOptions(window, icingButton, icingChoices());
    }

    void check(const sf::Vector2f& mousePosition, const sf::Vector2u& windowSize)
    {
        if (isContactInfo)
        {
            contactInfo.checkClick(mousePosition, windowSize);
            return;
        }

        updateLayout(windowSize);
        focusedTextField = -1;

        if ((isCake() || isCookieCake()) && writingField.getGlobalBounds().contains(mousePosition))
        {
            focusedTextField = 0;
            closeDropdowns();
            return;
        }
        if ((isCake() || isCookieCake() || isCutOuts() || isCupcakes()) &&
            decorationsField.getGlobalBounds().contains(mousePosition))
        {
            focusedTextField = 1;
            closeDropdowns();
            return;
        }
        if (isCutOuts() && shapeField.getGlobalBounds().contains(mousePosition))
        {
            focusedTextField = 2;
            closeDropdowns();
            return;
        }

        if (creamCheeseNutsButton.getGlobalBounds().contains(mousePosition) &&
            isCake() && icing == "Cream cheese")
        {
            creamCheeseNuts = !creamCheeseNuts;
            closeDropdowns();
            return;
        }

        if (productOpen)
        {
            const std::vector<std::string> options = menu->products();
            const int selected = optionAt(productButton, options.size(), mousePosition);
            if (selected >= 0)
            {
                product = options[selected];
                size.clear();
                cakeFlavor.clear();
                icing.clear();
                creamCheeseNuts = false;
                writing.clear();
                decorations.clear();
                cookieShape.clear();
                closeDropdowns();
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
                closeDropdowns();
                return;
            }
        }
        else if (flavorOpen && isCake())
        {
            const std::vector<std::string> options = cakeFlavors();
            const int selected = optionAt(flavorButton, options.size(), mousePosition);
            if (selected >= 0)
            {
                cakeFlavor = options[selected];
                closeDropdowns();
                return;
            }
        }
        else if (icingOpen && isCake())
        {
            const std::vector<std::string> options = icingChoices();
            const int selected = optionAt(icingButton, options.size(), mousePosition);
            if (selected >= 0)
            {
                icing = options[selected];
                if (icing != "Cream cheese")
                    creamCheeseNuts = false;
                closeDropdowns();
                return;
            }
        }

        if (productButton.getGlobalBounds().contains(mousePosition))
        {
            productOpen = !productOpen;
            sizeOpen = flavorOpen = icingOpen = false;
        }
        else if (sizeButton.getGlobalBounds().contains(mousePosition) && !product.empty())
        {
            sizeOpen = !sizeOpen;
            productOpen = flavorOpen = icingOpen = false;
        }
        else if (flavorButton.getGlobalBounds().contains(mousePosition) && isCake())
        {
            flavorOpen = !flavorOpen;
            productOpen = sizeOpen = icingOpen = false;
        }
        else if (icingButton.getGlobalBounds().contains(mousePosition) && isCake())
        {
            icingOpen = !icingOpen;
            productOpen = sizeOpen = flavorOpen = false;
        }
        else
            closeDropdowns();
    }

    void textEntered(sf::Uint32 unicode)
    {
        if (isContactInfo)
        {
            contactInfo.textEntered(unicode);
            return;
        }
        if (focusedTextField < 0 || unicode < 32 || unicode > 126)
            return;

        std::string* value = textValue(focusedTextField);
        if (value && value->size() < 120)
            value->push_back(static_cast<char>(unicode));
    }

    void backspace()
    {
        if (isContactInfo)
        {
            contactInfo.backspace();
            return;
        }
        std::string* value = textValue(focusedTextField);
        if (value && !value->empty())
            value->erase(value->size() - 1);
    }

    bool selectedItem(OrderItem& item) const
    {
        if (isContactInfo || product.empty() || size.empty())
            return false;

        item.product = product;
        item.size = size;
        if (!menu->priceFor(product, size, item.price))
            return false;

        if (isCake())
        {
            if (cakeFlavor.empty() || icing.empty())
                return false;
            item.cakeFlavor = cakeFlavor;
            item.icing = icing;
            item.creamCheeseNuts = creamCheeseNuts && icing == "Cream cheese";
            if (cakeFlavor == "Italian" || cakeFlavor == "Carrot")
                item.price += 5.0;
            if (icing == "Colored" || icing == "Cream cheese" ||
                icing == "German chocolate icing")
                item.price += 2.0;
        }
        if (isCake() || isCookieCake())
        {
            item.writing = writing;
            item.decorations = decorations;
        }
        else if (isCutOuts())
        {
            item.cookieShape = cookieShape;
            item.decorations = decorations;
        }
        else if (isCupcakes())
            item.decorations = decorations;
        return true;
    }

private:
    float y;
    float height;
    const sf::Font* font;
    bool isContactInfo;
    const MenuCatalog* menu;
    std::string product;
    std::string size;
    std::string cakeFlavor;
    std::string icing;
    std::string writing;
    std::string decorations;
    std::string cookieShape;
    bool creamCheeseNuts;
    bool productOpen;
    bool sizeOpen;
    bool flavorOpen;
    bool icingOpen;
    int focusedTextField;
    sf::RectangleShape productButton;
    sf::RectangleShape sizeButton;
    sf::RectangleShape flavorButton;
    sf::RectangleShape icingButton;
    sf::RectangleShape creamCheeseNutsButton;
    sf::RectangleShape writingField;
    sf::RectangleShape decorationsField;
    sf::RectangleShape shapeField;

    static std::vector<std::string> cakeFlavors()
    {
        return {"White", "Yellow", "Chocolate", "Red velvet", "Strawberry",
                "Lemon", "German chocolate", "Italian", "Carrot"};
    }

    static std::vector<std::string> icingChoices()
    {
        return {"White", "Chocolate", "Colored", "Cream cheese",
                "German chocolate icing"};
    }

    bool isCake() const
    {
        return product == "Round Cake" || product == "Sheet Cake";
    }

    bool isCookieCake() const
    {
        return product == "Cookie Cakes";
    }

    bool isCutOuts() const
    {
        return product == "Cut Outs";
    }

    bool isCupcakes() const
    {
        return product == "Cupcakes";
    }

    std::string* textValue(int field)
    {
        if (field == 0)
            return &writing;
        if (field == 1)
            return &decorations;
        if (field == 2)
            return &cookieShape;
        return NULL;
    }

    void closeDropdowns()
    {
        productOpen = sizeOpen = flavorOpen = icingOpen = false;
    }

    void updateLayout(const sf::Vector2u& windowSize)
    {
        const float leftX = windowSize.x * 0.1f;
        const float leftWidth = windowSize.x * 0.38f;
        const float rightX = windowSize.x * 0.55f;
        const float rightWidth = windowSize.x * 0.35f;
        const float top = y + height + 65.f;
        const float buttonHeight = 44.f;

        productButton.setSize(sf::Vector2f(leftWidth, buttonHeight));
        productButton.setPosition(leftX, top + 28.f);
        sizeButton.setSize(sf::Vector2f(leftWidth, buttonHeight));
        sizeButton.setPosition(leftX, top + 108.f);
        flavorButton.setSize(sf::Vector2f(leftWidth, buttonHeight));
        flavorButton.setPosition(leftX, top + 188.f);
        icingButton.setSize(sf::Vector2f(leftWidth, buttonHeight));
        icingButton.setPosition(leftX, top + 268.f);
        creamCheeseNutsButton.setSize(sf::Vector2f(22.f, 22.f));
        creamCheeseNutsButton.setPosition(leftX, top + 330.f);

        writingField.setSize(sf::Vector2f(rightWidth, 54.f));
        writingField.setPosition(rightX, top + 50.f);
        decorationsField.setSize(sf::Vector2f(rightWidth, 54.f));
        decorationsField.setPosition(rightX, top + 142.f);
        shapeField.setSize(sf::Vector2f(rightWidth, 54.f));
        shapeField.setPosition(rightX, top + 50.f);
    }

    void drawDropdown(sf::RenderWindow& window, const sf::RectangleShape& button,
                      const std::string& label, const std::string& value) const
    {
        sf::Text title(label, *font, 17);
        title.setFillColor(sf::Color::Black);
        title.setPosition(button.getPosition().x, button.getPosition().y - 24.f);
        window.draw(title);

        sf::RectangleShape box = button;
        box.setFillColor(sf::Color::White);
        box.setOutlineColor(sf::Color::Black);
        box.setOutlineThickness(2.f);
        window.draw(box);

        sf::Text text(value, *font, 17);
        text.setFillColor(sf::Color::Black);
        text.setPosition(button.getPosition().x + 9.f, button.getPosition().y + 10.f);
        window.draw(text);
    }

    void drawTextField(sf::RenderWindow& window, const sf::RectangleShape& field,
                       const std::string& label, const std::string& value,
                       const std::string& placeholder, int fieldIndex) const
    {
        sf::Text title(label, *font, 17);
        title.setFillColor(sf::Color::Black);
        title.setPosition(field.getPosition().x, field.getPosition().y - 25.f);
        window.draw(title);

        sf::RectangleShape box = field;
        box.setFillColor(sf::Color::White);
        box.setOutlineColor(focusedTextField == fieldIndex ? sf::Color(55, 85, 180) :
                            sf::Color::Black);
        box.setOutlineThickness(2.f);
        window.draw(box);

        std::string displayed = value.empty() ? placeholder : value;
        if (focusedTextField == fieldIndex && !value.empty())
            displayed += "|";
        sf::Text text(displayed, *font, 16);
        text.setFillColor(value.empty() ? sf::Color(110, 110, 110) : sf::Color::Black);
        text.setPosition(field.getPosition().x + 8.f, field.getPosition().y + 15.f);
        std::string visible = displayed;
        while (text.getLocalBounds().width > field.getSize().x - 16.f && visible.size() > 4)
        {
            visible.erase(0, 1);
            text.setString("..." + visible);
        }
        window.draw(text);
    }

    void drawNutsOption(sf::RenderWindow& window) const
    {
        sf::RectangleShape box = creamCheeseNutsButton;
        box.setFillColor(sf::Color::White);
        box.setOutlineColor(sf::Color::Black);
        box.setOutlineThickness(2.f);
        window.draw(box);

        if (creamCheeseNuts)
        {
            sf::Text checkmark("x", *font, 17);
            checkmark.setFillColor(sf::Color::Black);
            checkmark.setPosition(box.getPosition().x + 4.f, box.getPosition().y - 1.f);
            window.draw(checkmark);
        }
        sf::Text label("Cream cheese with nuts (+$0.00)", *font, 16);
        label.setFillColor(sf::Color::Black);
        label.setPosition(box.getPosition().x + 30.f, box.getPosition().y + 1.f);
        window.draw(label);
    }

    void drawPrice(sf::RenderWindow& window) const
    {
        double price = 0.0;
        if (product.empty() || size.empty() || !menu->priceFor(product, size, price))
            return;
        if (isCake())
        {
            if (cakeFlavor.empty() || icing.empty())
                return;
            if (cakeFlavor == "Italian" || cakeFlavor == "Carrot")
                price += 5.0;
            if (icing == "Colored" || icing == "Cream cheese" ||
                icing == "German chocolate icing")
                price += 2.0;
        }

        std::ostringstream priceText;
        priceText << "Price: $" << std::fixed << std::setprecision(2) << price;
        sf::Text priceLabel(priceText.str(), *font, 20);
        priceLabel.setFillColor(sf::Color::Black);
        priceLabel.setPosition(window.getSize().x * 0.55f, y + height + 65.f + 222.f);
        window.draw(priceLabel);
    }

    void drawOptions(sf::RenderWindow& window, const sf::RectangleShape& button,
                     const std::vector<std::string>& options) const
    {
        const float rowHeight = 32.f;
        for (size_t i = 0; i < options.size(); ++i)
        {
            sf::RectangleShape row(sf::Vector2f(button.getSize().x, rowHeight));
            row.setPosition(button.getPosition().x,
                            button.getPosition().y + button.getSize().y + i * rowHeight);
            row.setFillColor(sf::Color::White);
            row.setOutlineColor(sf::Color(110, 110, 110));
            row.setOutlineThickness(1.f);
            window.draw(row);

            sf::Text text(options[i], *font, 15);
            text.setFillColor(sf::Color::Black);
            text.setPosition(row.getPosition().x + 9.f, row.getPosition().y + 6.f);
            window.draw(text);
        }
    }

    int optionAt(const sf::RectangleShape& button, size_t count,
                 const sf::Vector2f& mousePosition) const
    {
        const float rowHeight = 32.f;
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
