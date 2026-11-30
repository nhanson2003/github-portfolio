#pragma once

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

#include "OrderData.hpp"

class OrderSearchScreen
{
public:
    OrderSearchScreen(const sf::Font& font, const OrderStore& store)
        : font(font), store(store), includePending(true), includeFilled(true),
          includeCancelled(true), hasSearched(false), firstVisible(0), visibleRowsCached(1),
          selectedOrderId("")
    {
    }

    void open()
    {
        runSearch();
    }

    void draw(sf::RenderWindow& window)
    {
        updateLayout(window.getSize());
        drawInput(window);
        drawFilter(window, pendingFilter, "Pending", includePending);
        drawFilter(window, filledFilter, "Filled", includeFilled);
        drawFilter(window, cancelledFilter, "Cancelled", includeCancelled);

        sf::Text heading("Search by customer name or phone", font, 20);
        heading.setFillColor(sf::Color::Black);
        heading.setPosition(searchField.getPosition().x,
                            searchField.getPosition().y - 31.f);
        window.draw(heading);

        sf::Text message(messageText, font, 16);
        message.setFillColor(messageText.empty() ? sf::Color::Black : sf::Color(150, 25, 25));
        message.setPosition(searchField.getPosition().x,
                            cancelledFilter.getPosition().y + 39.f);
        window.draw(message);

        sf::Text resultsTitle("Orders (newest first)", font, 18);
        resultsTitle.setFillColor(sf::Color::Black);
        resultsTitle.setPosition(searchField.getPosition().x, resultsTop - 29.f);
        window.draw(resultsTitle);

        if (hasSearched)
        {
            const size_t visibleCount = visibleRows(window.getSize());
            for (size_t row = 0; row < visibleCount && firstVisible + row < results.size(); ++row)
            {
                const size_t index = firstVisible + row;
                const OrderRecord& order = results[index];
                const float y = resultsTop + row * rowHeight;

                sf::RectangleShape card(sf::Vector2f(window.getSize().x * 0.82f, rowHeight - 8.f));
                card.setPosition(window.getSize().x * 0.09f, y);
                card.setFillColor(order.id == selectedOrderId ? sf::Color(225, 232, 250) :
                                  sf::Color(248, 248, 248));
                card.setOutlineColor(sf::Color(120, 120, 120));
                card.setOutlineThickness(1.f);
                window.draw(card);

                sf::Text firstLine(order.customerName + "  |  " + order.phone +
                                   "  |  Pickup: " + order.pickupDate + " " + order.pickupTime,
                                   font, 16);
                firstLine.setFillColor(sf::Color::Black);
                firstLine.setPosition(card.getPosition().x + 9.f, card.getPosition().y + 5.f);
                window.draw(firstLine);

                sf::Text secondLine(OrderStore::itemsSummary(order.items), font, 15);
                secondLine.setFillColor(sf::Color::Black);
                secondLine.setPosition(card.getPosition().x + 9.f, card.getPosition().y + 27.f);
                window.draw(secondLine);

                std::ostringstream details;
                details << "Total: $" << std::fixed << std::setprecision(2) << order.total
                        << "  |  Employee: " << order.employeeId << "  |  Status: " << order.status
                        << "  |  Order: " << order.id;
                sf::Text thirdLine(details.str(), font, 14);
                thirdLine.setFillColor(sf::Color::Black);
                thirdLine.setPosition(card.getPosition().x + 9.f, card.getPosition().y + 49.f);
                window.draw(thirdLine);
            }
        }

        drawButton(window, pendingButton, "Pending");
        drawButton(window, filledButton, "Filled");
        drawButton(window, cancelledButton, "Cancelled");
        drawButton(window, backButton, "Back");
    }

    void checkClick(const sf::Vector2f& mousePosition, const sf::Vector2u& windowSize,
                    bool& searchMode)
    {
        updateLayout(windowSize);
        if (backButton.getGlobalBounds().contains(mousePosition))
        {
            searchMode = false;
            return;
        }
        if (searchButton.getGlobalBounds().contains(mousePosition))
        {
            runSearch();
            return;
        }
        if (pendingFilter.getGlobalBounds().contains(mousePosition))
        {
            includePending = !includePending;
            refreshIfSearched();
            return;
        }
        if (filledFilter.getGlobalBounds().contains(mousePosition))
        {
            includeFilled = !includeFilled;
            refreshIfSearched();
            return;
        }
        if (cancelledFilter.getGlobalBounds().contains(mousePosition))
        {
            includeCancelled = !includeCancelled;
            refreshIfSearched();
            return;
        }

        if (pendingButton.getGlobalBounds().contains(mousePosition))
            changeSelectedStatus("Pending");
        else if (filledButton.getGlobalBounds().contains(mousePosition))
            changeSelectedStatus("Filled");
        else if (cancelledButton.getGlobalBounds().contains(mousePosition))
            changeSelectedStatus("Cancelled");
        else if (hasSearched && mousePosition.y >= resultsTop &&
                 mousePosition.y < resultsTop + visibleRows(windowSize) * rowHeight)
        {
            const int row = static_cast<int>((mousePosition.y - resultsTop) / rowHeight);
            const size_t index = firstVisible + static_cast<size_t>(row);
            if (index < results.size())
                selectedOrderId = results[index].id;
        }
    }

    void textEntered(sf::Uint32 unicode)
    {
        if (unicode >= 32 && unicode <= 126 && query.size() < 80)
            query += static_cast<char>(unicode);
    }

    void backspace()
    {
        if (!query.empty())
            query.erase(query.size() - 1);
    }

    void enter()
    {
        runSearch();
    }

    void scroll(float delta)
    {
        if (delta < 0.f && firstVisible + visibleRowsCached < results.size())
            ++firstVisible;
        else if (delta > 0.f && firstVisible > 0)
            --firstVisible;
    }

private:
    const sf::Font& font;
    const OrderStore& store;
    std::string query;
    std::string messageText;
    std::vector<OrderRecord> results;
    bool includePending;
    bool includeFilled;
    bool includeCancelled;
    bool hasSearched;
    size_t firstVisible;
    size_t visibleRowsCached;
    std::string selectedOrderId;
    float resultsTop;
    float rowHeight;
    sf::RectangleShape searchField;
    sf::RectangleShape searchButton;
    sf::RectangleShape pendingFilter;
    sf::RectangleShape filledFilter;
    sf::RectangleShape cancelledFilter;
    sf::RectangleShape pendingButton;
    sf::RectangleShape filledButton;
    sf::RectangleShape cancelledButton;
    sf::RectangleShape backButton;

    void updateLayout(const sf::Vector2u& windowSize)
    {
        const float x = windowSize.x * 0.09f;
        const float y = windowSize.y * 0.13f;
        const float fieldHeight = 42.f;
        searchField.setSize(sf::Vector2f(windowSize.x * 0.54f, fieldHeight));
        searchField.setPosition(x, y);
        searchButton.setSize(sf::Vector2f(windowSize.x * 0.15f, fieldHeight));
        searchButton.setPosition(searchField.getPosition().x + searchField.getSize().x + 12.f, y);

        const float filterY = y + 56.f;
        pendingFilter.setSize(sf::Vector2f(24.f, 24.f));
        pendingFilter.setPosition(x, filterY);
        filledFilter.setSize(sf::Vector2f(24.f, 24.f));
        filledFilter.setPosition(x + 150.f, filterY);
        cancelledFilter.setSize(sf::Vector2f(24.f, 24.f));
        cancelledFilter.setPosition(x + 280.f, filterY);

        resultsTop = filterY + 92.f;
        rowHeight = 78.f;
        const float footerY = windowSize.y * 0.83f;
        const float buttonHeight = 42.f;
        pendingButton.setSize(sf::Vector2f(135.f, buttonHeight));
        pendingButton.setPosition(x, footerY);
        filledButton.setSize(sf::Vector2f(135.f, buttonHeight));
        filledButton.setPosition(x + 150.f, footerY);
        cancelledButton.setSize(sf::Vector2f(150.f, buttonHeight));
        cancelledButton.setPosition(x + 300.f, footerY);
        backButton.setSize(sf::Vector2f(120.f, buttonHeight));
        backButton.setPosition(windowSize.x - x - backButton.getSize().x, footerY);

        const float availableHeight = footerY - resultsTop - 8.f;
        visibleRowsCached = availableHeight > 0.f
            ? static_cast<size_t>(availableHeight / rowHeight)
            : 0;
        if (visibleRowsCached == 0)
            visibleRowsCached = 1;
    }

    void drawInput(sf::RenderWindow& window)
    {
        searchField.setFillColor(sf::Color::White);
        searchField.setOutlineColor(sf::Color::Black);
        searchField.setOutlineThickness(2.f);
        window.draw(searchField);

        sf::Text value(query + "|", font, 18);
        value.setFillColor(sf::Color::Black);
        value.setPosition(searchField.getPosition().x + 8.f, searchField.getPosition().y + 8.f);
        window.draw(value);
        drawButton(window, searchButton, "Search");
    }

    void drawFilter(sf::RenderWindow& window, sf::RectangleShape& box,
                    const std::string& label, bool checked)
    {
        box.setFillColor(checked ? sf::Color(75, 105, 190) : sf::Color::White);
        box.setOutlineColor(sf::Color::Black);
        box.setOutlineThickness(1.f);
        window.draw(box);

        sf::Text text(label, font, 16);
        text.setFillColor(sf::Color::Black);
        text.setPosition(box.getPosition().x + 32.f, box.getPosition().y + 2.f);
        window.draw(text);
    }

    void drawButton(sf::RenderWindow& window, sf::RectangleShape& button,
                    const std::string& label)
    {
        button.setFillColor(sf::Color::White);
        button.setOutlineColor(sf::Color::Black);
        button.setOutlineThickness(1.f);
        window.draw(button);

        sf::Text text(label, font, 16);
        text.setFillColor(sf::Color::Black);
        text.setPosition(button.getPosition().x + 8.f,
                         button.getPosition().y + (button.getSize().y - text.getLocalBounds().height) / 2.f - 4.f);
        window.draw(text);
    }

    size_t visibleRows(const sf::Vector2u& windowSize)
    {
        updateLayout(windowSize);
        return visibleRowsCached;
    }

    void refreshIfSearched()
    {
        if (hasSearched)
            runSearch();
    }

    void runSearch()
    {
        std::vector<OrderRecord> orders;
        std::string error;
        if (!store.load(orders, error))
        {
            results.clear();
            messageText = error;
            hasSearched = true;
            return;
        }

        results.clear();
        const std::string needle = lower(query);
        const std::string phoneNeedle = digitsOnly(query);
        for (size_t i = 0; i < orders.size(); ++i)
        {
            const bool statusAllowed =
                (orders[i].status == "Pending" && includePending) ||
                (orders[i].status == "Filled" && includeFilled) ||
                (orders[i].status == "Cancelled" && includeCancelled);
            const std::string name = lower(orders[i].customerName);
            const std::string phone = lower(orders[i].phone);
            const std::string normalizedPhone = digitsOnly(orders[i].phone);
            if (statusAllowed && (needle.empty() || name.find(needle) != std::string::npos ||
                                 phone.find(needle) != std::string::npos ||
                                 (!phoneNeedle.empty() &&
                                  normalizedPhone.find(phoneNeedle) != std::string::npos)))
                results.push_back(orders[i]);
        }

        std::stable_sort(results.begin(), results.end(),
                         [](const OrderRecord& left, const OrderRecord& right)
                         {
                             return left.createdAt > right.createdAt;
                         });
        if (!selectedOrderId.empty())
        {
            bool selectedStillVisible = false;
            for (size_t i = 0; i < results.size(); ++i)
                selectedStillVisible = selectedStillVisible || results[i].id == selectedOrderId;
            if (!selectedStillVisible)
                selectedOrderId.clear();
        }
        firstVisible = 0;
        hasSearched = true;
        messageText = results.empty() ? "No matching orders." :
                      std::to_string(results.size()) + " matching order(s).";
    }

    void changeSelectedStatus(const std::string& status)
    {
        if (selectedOrderId.empty())
            return;
        std::string error;
        if (!store.updateStatus(selectedOrderId, status, error))
        {
            messageText = error;
            return;
        }
        runSearch();
    }

    static std::string lower(const std::string& value)
    {
        std::string result = value;
        for (size_t i = 0; i < result.size(); ++i)
            result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i])));
        return result;
    }

    static std::string digitsOnly(const std::string& value)
    {
        std::string result;
        for (size_t i = 0; i < value.size(); ++i)
            if (value[i] >= '0' && value[i] <= '9')
                result += value[i];
        return result;
    }
};
