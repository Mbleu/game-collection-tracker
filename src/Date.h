#pragma once
#include <expected>
#include <string>

enum class Day
{
    Monday = 1,
    Tuesday,
    Wednesday,
    Thursday,
    Friday,
    Saturday,
    Sunday
};

enum class Month
{
    January = 1,
    February,
    March,
    April,
    May,
    June,
    July,
    August,
    September,
    October,
    November,
    December
};

class Date
{
    private:
        int day;
        int month;
        int year;
        Date(int day, int month, int year);

    public:
        static std::expected<Date, std::string> create(int day, int month, int year);
        int get_day() const { return day; }
        int get_month() const { return month; }
        int get_year() const { return year; }
        std::string as_string() const { return {day + '/' + month + '/' + year}; }
};