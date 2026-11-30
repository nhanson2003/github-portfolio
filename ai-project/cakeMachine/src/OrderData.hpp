#pragma once

#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

struct MenuOption
{
    std::string product;
    std::string size;
    double price;
};

struct OrderItem
{
    std::string product;
    std::string size;
    double price;
    std::string cakeFlavor;
    std::string icing;
    bool creamCheeseNuts;
    std::string writing;
    std::string decorations;
    std::string cookieShape;

    OrderItem() : price(0.0), creamCheeseNuts(false) {}
};

struct OrderRecord
{
    std::string id;
    std::string customerName;
    std::string phone;
    std::string pickupDate;
    std::string pickupTime;
    std::vector<OrderItem> items;
    double total;
    std::string employeeId;
    std::string status;
    std::string createdAt;
};

class MenuCatalog
{
public:
    bool load(const std::string& path, std::string& error)
    {
        error.clear();
        errno = 0;
        std::ifstream file(path.c_str());
        if (!file.is_open())
        {
            error = "Could not open " + path;
            return false;
        }

        options.clear();
        std::string line;
        size_t lineNumber = 0;
        while (std::getline(file, line))
        {
            ++lineNumber;
            if (!line.empty() && line[line.size() - 1] == '\r')
                line.erase(line.size() - 1);
            if (line.empty() || line[0] == '#')
                continue;

            const size_t first = line.find('|');
            const size_t second = first == std::string::npos ? first : line.find('|', first + 1);
            if (first == std::string::npos || second == std::string::npos ||
                line.find('|', second + 1) != std::string::npos)
            {
                error = path + ":" + std::to_string(lineNumber) +
                        " must have product|size|price";
                return false;
            }

            MenuOption option;
            option.product = trim(line.substr(0, first));
            option.size = trim(line.substr(first + 1, second - first - 1));
            const std::string priceText = trim(line.substr(second + 1));
            char* end = NULL;
            errno = 0;
            option.price = std::strtod(priceText.c_str(), &end);

            if (option.product.empty() || option.size.empty() || hasDelimiter(option.product) ||
                hasDelimiter(option.size) || end == priceText.c_str() || *end != '\0' ||
                errno == ERANGE || !std::isfinite(option.price) || option.price < 0.0)
            {
                error = path + ":" + std::to_string(lineNumber) + " contains an invalid menu entry";
                return false;
            }
            option.price = std::round(option.price * 100.0) / 100.0;
            options.push_back(option);
        }

        if (options.empty())
        {
            error = path + " does not contain any menu options";
            return false;
        }
        return true;
    }

    std::vector<std::string> products() const
    {
        std::vector<std::string> result;
        for (size_t i = 0; i < options.size(); ++i)
        {
            bool found = false;
            for (size_t j = 0; j < result.size(); ++j)
                found = found || result[j] == options[i].product;
            if (!found)
                result.push_back(options[i].product);
        }
        return result;
    }

    std::vector<std::string> sizesFor(const std::string& product) const
    {
        std::vector<std::string> result;
        for (size_t i = 0; i < options.size(); ++i)
            if (options[i].product == product)
                result.push_back(options[i].size);
        return result;
    }

    bool priceFor(const std::string& product, const std::string& size, double& price) const
    {
        for (size_t i = 0; i < options.size(); ++i)
        {
            if (options[i].product == product && options[i].size == size)
            {
                price = options[i].price;
                return true;
            }
        }
        return false;
    }

private:
    std::vector<MenuOption> options;

    static std::string trim(const std::string& value)
    {
        const size_t first = value.find_first_not_of(" \t\r\n");
        if (first == std::string::npos)
            return "";
        const size_t last = value.find_last_not_of(" \t\r\n");
        return value.substr(first, last - first + 1);
    }

    static bool hasDelimiter(const std::string& value)
    {
        return value.find('|') != std::string::npos || value.find(';') != std::string::npos;
    }
};

class OrderStore
{
public:
    explicit OrderStore(const std::string& path) : path(path) {}

    bool load(std::vector<OrderRecord>& orders, std::string& error) const
    {
        error.clear();
        errno = 0;
        std::ifstream file(path.c_str());
        if (!file.is_open())
        {
            if (errno == ENOENT)
            {
                orders.clear();
                return true;
            }
            error = "Could not open " + path + " for reading";
            return false;
        }

        orders.clear();
        std::string line;
        if (!std::getline(file, line))
        {
            if (file.bad())
            {
                error = "Error reading " + path;
                return false;
            }
            error = path + " is empty; expected a CSV header";
            return false;
        }
        if (!line.empty() && line[line.size() - 1] == '\r')
            line.erase(line.size() - 1);

        const std::string expectedHeader =
            "order_id,customer_name,phone,pickup_date,pickup_time,items,total_owed,employee_id,status,created_at";
        if (line != expectedHeader)
        {
            error = path + " has an invalid CSV header";
            return false;
        }

        size_t lineNumber = 1;
        while (std::getline(file, line))
        {
            ++lineNumber;
            if (!line.empty() && line[line.size() - 1] == '\r')
                line.erase(line.size() - 1);
            std::vector<std::string> fields;
            if (!parseCsvRow(line, fields) || fields.size() != 10)
            {
                error = path + ":" + std::to_string(lineNumber) + " is not a valid order row";
                return false;
            }

            OrderRecord order;
            order.id = fields[0];
            order.customerName = fields[1];
            order.phone = fields[2];
            order.pickupDate = fields[3];
            order.pickupTime = fields[4];
            order.total = 0.0;
            order.employeeId = fields[7];
            order.status = fields[8];
            order.createdAt = fields[9];

            char* end = NULL;
            errno = 0;
            order.total = std::strtod(fields[6].c_str(), &end);
            if (end == fields[6].c_str() || *end != '\0' || errno == ERANGE ||
                !std::isfinite(order.total) || order.total < 0.0 ||
                !deserializeItems(fields[5], order.items) ||
                (order.status != "Pending" && order.status != "Filled" && order.status != "Cancelled"))
            {
                error = path + ":" + std::to_string(lineNumber) + " contains invalid order data";
                return false;
            }
            orders.push_back(order);
        }

        if (file.bad())
        {
            error = "Error reading " + path;
            return false;
        }
        return true;
    }

    bool save(const OrderRecord& order, std::string& error) const
    {
        std::vector<OrderRecord> orders;
        if (!load(orders, error))
            return false;
        orders.push_back(order);
        return write(orders, error);
    }

    bool updateStatus(const std::string& orderId, const std::string& status,
                      std::string& error) const
    {
        if (status != "Pending" && status != "Filled" && status != "Cancelled")
        {
            error = "Invalid order status";
            return false;
        }

        std::vector<OrderRecord> orders;
        if (!load(orders, error))
            return false;
        bool found = false;
        for (size_t i = 0; i < orders.size(); ++i)
        {
            if (orders[i].id == orderId)
            {
                orders[i].status = status;
                found = true;
                break;
            }
        }
        if (!found)
        {
            error = "Order was not found in " + path;
            return false;
        }
        return write(orders, error);
    }

    static std::string itemsSummary(const std::vector<OrderItem>& items)
    {
        std::string result;
        for (size_t i = 0; i < items.size(); ++i)
        {
            if (!result.empty())
                result += "; ";
            result += items[i].product + " (" + items[i].size + ")";
            if (!items[i].cakeFlavor.empty())
                result += " - Flavor: " + items[i].cakeFlavor;
            if (!items[i].icing.empty())
            {
                result += " - Icing: " + items[i].icing;
                if (items[i].creamCheeseNuts)
                    result += " with nuts";
            }
            if (!items[i].writing.empty())
                result += " - Writing: " + items[i].writing;
            if (!items[i].decorations.empty())
                result += " - Decorations: " + items[i].decorations;
            if (!items[i].cookieShape.empty())
                result += " - Cut-out shape: " + items[i].cookieShape;
        }
        return result;
    }

private:
    std::string path;

    bool write(const std::vector<OrderRecord>& orders, std::string& error) const
    {
        const std::string temporaryPath = path + ".tmp";
        std::ofstream file(temporaryPath.c_str(), std::ios::out | std::ios::trunc);
        if (!file.is_open())
        {
            error = "Could not open " + temporaryPath + " for writing";
            return false;
        }

        file << "order_id,customer_name,phone,pickup_date,pickup_time,items,total_owed,employee_id,status,created_at\n";
        for (size_t i = 0; i < orders.size(); ++i)
        {
            const OrderRecord& order = orders[i];
            file << csvEscape(order.id) << ','
                 << csvEscape(order.customerName) << ','
                 << csvEscape(order.phone) << ','
                 << csvEscape(order.pickupDate) << ','
                 << csvEscape(order.pickupTime) << ','
                 << csvEscape(serializeItems(order.items)) << ','
                 << std::fixed << std::setprecision(2) << order.total << std::defaultfloat << ','
                 << csvEscape(order.employeeId) << ','
                 << csvEscape(order.status) << ','
                 << csvEscape(order.createdAt) << '\n';
        }
        file.close();
        if (!file)
        {
            std::remove(temporaryPath.c_str());
            error = "Error writing " + temporaryPath;
            return false;
        }
        if (std::rename(temporaryPath.c_str(), path.c_str()) != 0)
        {
            std::remove(temporaryPath.c_str());
            error = "Could not replace " + path;
            return false;
        }
        return true;
    }

    static std::string csvEscape(const std::string& value)
    {
        if (value.find_first_of(",\"\r\n") == std::string::npos)
            return value;
        std::string escaped = "\"";
        for (size_t i = 0; i < value.size(); ++i)
        {
            if (value[i] == '"')
                escaped += '"';
            escaped += value[i];
        }
        escaped += '"';
        return escaped;
    }

    static bool parseCsvRow(const std::string& line, std::vector<std::string>& fields)
    {
        fields.clear();
        std::string field;
        bool quoted = false;
        bool closedQuote = false;
        for (size_t i = 0; i < line.size(); ++i)
        {
            const char ch = line[i];
            if (quoted)
            {
                if (ch == '"')
                {
                    if (i + 1 < line.size() && line[i + 1] == '"')
                    {
                        field += '"';
                        ++i;
                    }
                    else
                    {
                        quoted = false;
                        closedQuote = true;
                    }
                }
                else
                    field += ch;
            }
            else if (ch == ',')
            {
                fields.push_back(field);
                field.clear();
                closedQuote = false;
            }
            else if (ch == '"' && field.empty() && !closedQuote)
                quoted = true;
            else if (closedQuote)
                return false;
            else
                field += ch;
        }
        if (quoted)
            return false;
        fields.push_back(field);
        return true;
    }

    static std::string serializeItems(const std::vector<OrderItem>& items)
    {
        std::ostringstream result;
        for (size_t i = 0; i < items.size(); ++i)
        {
            if (i != 0)
                result << ';';
            result << items[i].product << '|' << items[i].size << '|'
                   << std::fixed << std::setprecision(2) << items[i].price << std::defaultfloat
                   << '|' << encodeText(items[i].cakeFlavor)
                   << '|' << encodeText(items[i].icing)
                   << '|' << (items[i].creamCheeseNuts ? '1' : '0')
                   << '|' << encodeText(items[i].writing)
                   << '|' << encodeText(items[i].decorations)
                   << '|' << encodeText(items[i].cookieShape);
        }
        return result.str();
    }

    static bool deserializeItems(const std::string& text, std::vector<OrderItem>& items)
    {
        items.clear();
        if (text.empty())
            return false;
        std::istringstream input(text);
        std::string entry;
        while (std::getline(input, entry, ';'))
        {
            const size_t first = entry.find('|');
            const size_t second = first == std::string::npos ? first : entry.find('|', first + 1);
            if (first == std::string::npos || second == std::string::npos)
                return false;
            OrderItem item;
            item.product = entry.substr(0, first);
            item.size = entry.substr(first + 1, second - first - 1);
            std::vector<std::string> fields;
            size_t fieldStart = 0;
            while (true)
            {
                const size_t delimiter = entry.find('|', fieldStart);
                fields.push_back(entry.substr(fieldStart, delimiter == std::string::npos
                    ? delimiter : delimiter - fieldStart));
                if (delimiter == std::string::npos)
                    break;
                fieldStart = delimiter + 1;
            }
            if (fields.size() != 3 && fields.size() != 9)
                return false;

            const std::string priceText = fields[2];
            char* end = NULL;
            errno = 0;
            item.price = std::strtod(priceText.c_str(), &end);
            if (item.product.empty() || item.size.empty() || end == priceText.c_str() ||
                *end != '\0' || errno == ERANGE || !std::isfinite(item.price) || item.price < 0.0)
                return false;

            if (fields.size() == 9)
            {
                if ((fields[5] != "0" && fields[5] != "1") ||
                    !decodeText(fields[3], item.cakeFlavor) ||
                    !decodeText(fields[4], item.icing) ||
                    !decodeText(fields[6], item.writing) ||
                    !decodeText(fields[7], item.decorations) ||
                    !decodeText(fields[8], item.cookieShape))
                    return false;
                item.creamCheeseNuts = fields[5] == "1";
            }
            items.push_back(item);
        }
        return !items.empty();
    }

    static std::string encodeText(const std::string& value)
    {
        static const char hex[] = "0123456789ABCDEF";
        std::string encoded;
        for (size_t i = 0; i < value.size(); ++i)
        {
            const unsigned char ch = static_cast<unsigned char>(value[i]);
            if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                (ch >= '0' && ch <= '9') || ch == ' ' || ch == '-' || ch == '_' || ch == '.')
                encoded += static_cast<char>(ch);
            else
            {
                encoded += '%';
                encoded += hex[ch >> 4];
                encoded += hex[ch & 0x0F];
            }
        }
        return encoded;
    }

    static bool decodeText(const std::string& value, std::string& decoded)
    {
        decoded.clear();
        for (size_t i = 0; i < value.size(); ++i)
        {
            if (value[i] != '%')
                decoded += value[i];
            else
            {
                if (i + 2 >= value.size())
                    return false;
                const int high = hexValue(value[i + 1]);
                const int low = hexValue(value[i + 2]);
                if (high < 0 || low < 0)
                    return false;
                decoded += static_cast<char>((high << 4) | low);
                i += 2;
            }
        }
        return true;
    }

    static int hexValue(char value)
    {
        if (value >= '0' && value <= '9')
            return value - '0';
        if (value >= 'A' && value <= 'F')
            return value - 'A' + 10;
        if (value >= 'a' && value <= 'f')
            return value - 'a' + 10;
        return -1;
    }
};
