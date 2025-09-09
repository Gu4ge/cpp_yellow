#include "date.h"
#include <iomanip>
#include <iostream>
#include <exception>
#include <tuple>


Date ParseDate(std::istream& is){
    std::string date_is;
    is >> date_is;

    auto it1 = date_is.find('-');
    int year = std::stoi(date_is.substr(0, it1));

    if(year < 0 || year > 9999) throw std::invalid_argument("invalid year"); 

    it1++;

    auto it2 = date_is.find('-', it1);
    int month = std::stoi(date_is.substr(it1, it2 - it1));
    if(month < 1 || month > 12) throw std::invalid_argument("invalid month"); 

    it2++;

    int day = std::stoi(date_is.substr(it2));
    if(day < 1 || day > 31) throw std::invalid_argument("invalid day"); 

    
    return Date(year, month, day);
}

Date::Date(const int &y, const int &m, const int &d) : year_(y), month_(m), day_(d) {}
int Date::GetDay() const noexcept {return day_;}
int Date::GetMonth() const noexcept {return month_;}
int Date::GetYear()const noexcept {return year_;}


std::ostream& operator<<(std::ostream& out, const Date& date) {
    out << std::setfill('0') 
        << std::setw(4) << date.GetYear() << '-'
        << std::setw(2) << date.GetMonth() << '-'
        << std::setw(2) << date.GetDay();
    return out;
}

bool operator<(const Date& lhs, const Date& rhs) {
    return std::make_tuple(lhs.GetYear(), lhs.GetMonth(), lhs.GetDay())
         < std::make_tuple(rhs.GetYear(), rhs.GetMonth(), rhs.GetDay());
}

bool operator==(const Date& lhs, const Date& rhs) {
    return std::make_tuple(lhs.GetYear(), lhs.GetMonth(), lhs.GetDay())
         == std::make_tuple(rhs.GetYear(), rhs.GetMonth(), rhs.GetDay());
}

bool operator!=(const Date& lhs, const Date& rhs) {
    return !(lhs == rhs);
}

bool operator<=(const Date& lhs, const Date& rhs) {
    return !(rhs < lhs);
}

bool operator>(const Date& lhs, const Date& rhs) {
    return rhs < lhs;
}

bool operator>=(const Date& lhs, const Date& rhs) {
    return !(lhs < rhs);
}