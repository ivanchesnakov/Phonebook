
#include "Date.h"

#include <ctime>

Date::Date()
    : day(1), month(1), year(2000)
{
}

Date::Date(int day, int month, int year)
    : day(day), month(month), year(year)
{
}

int Date::getDay() const
{
    return day;
}

int Date::getMonth() const
{
    return month;
}

int Date::getYear() const
{
    return year;
}

void Date::setDay(int day)
{
    this->day = day;
}

void Date::setMonth(int month)
{
    this->month = month;
}

void Date::setYear(int year)
{
    this->year = year;
}

bool Date::isLeapYear() const
{
    return (year % 400 == 0) ||
           (year % 4 == 0 && year % 100 != 0);
}

bool Date::isValid() const
{
    if (year < 1 || month < 1 || month > 12)
        return false;

    const int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    int maxDays = daysInMonth[month - 1];

    if (month == 2 && isLeapYear())
        maxDays = 29;

    return day >= 1 && day <= maxDays;
}

bool Date::isBeforeCurrentDate() const
{
    if (!isValid())
        return false;

    std::time_t now = std::time(nullptr);
    std::tm* current = std::localtime(&now);

    if (current == nullptr)
        return false;

    int currentYear = current->tm_year + 1900;
    int currentMonth = current->tm_mon + 1;
    int currentDay = current->tm_mday;

    if (year != currentYear)
        return year < currentYear;

    if (month != currentMonth)
        return month < currentMonth;

    return day < currentDay;
}
