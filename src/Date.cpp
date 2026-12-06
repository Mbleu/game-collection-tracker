#include "Date.h"

using enum Month;

// This factory function avoids throwing exceptions in constructor for unexceptional behaviour such as an invalid date
// Returns a valid Date or an error
std::expected<Date, std::string> Date::create(int day, int month, int year)
{
    switch (static_cast<Month>(month))
    {
        case January: case March: case May: case July: case August: case October: case December:
        {
            if (day < 0 || day > 31)
                return std::unexpected{"Invalid date."};                                    // fail
            break;
        }
        case April: case June: case September: case November:
        {
            if (day < 0 || day > 30)
                return std::unexpected{"Invalid date."};                                    // fail
            break;
        }
        case February:
        {
            if (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0))  // leap year check
                if (day < 0 || day > 29)
                    return std::unexpected{"Invalid date."};                                // fail
            else
                if (day < 0 || day > 28)
                    return std::unexpected{"Invalid date."};                                // fail
            break;
        }
        default:
             return std::unexpected{"Invalid month."};                                      // fail
    }

    return {Date{day, month, year}};                                                        // success
}

Date::Date(int day, int month, int year)
    : day{day}, month{month}, year{year} {}

std::string Date::as_string() const 
{
    std::string date_str;
    date_str.append(std::to_string(day));
    date_str.push_back('/');
    date_str.append(std::to_string(month));
    date_str.push_back('/');
    date_str.append(std::to_string(year));

    return date_str;
}