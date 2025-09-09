#pragma once

#include <iostream>

class Date;

std::ostream& operator<<(std::ostream& os, const Date& date);

bool operator<(const Date& lhs, const Date& rhs);
bool operator!=(const Date& lhs, const Date& rhs);
bool operator==(const Date& lhs, const Date& rhs);
bool operator<=(const Date& lhs, const Date& rhs);
bool operator>(const Date& lhs, const Date& rhs);
bool operator>=(const Date& lhs, const Date& rhs);
bool operator<(const Date& lhs, const Date& rhs);

Date ParseDate(std::istream &is);

class Date
{
public:
    Date(const int &y, const int &m, const int &d);
    int GetYear() const noexcept;
    int GetMonth() const noexcept;
    int GetDay() const noexcept;

private:
    const int year_;
    const int month_;
    const int day_;
};