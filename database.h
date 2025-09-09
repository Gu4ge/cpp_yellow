#pragma once

#include <string>
#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include <sstream>
#include <functional>
#include <unordered_set>

#include "date.h"

using DATABASE = std::map<Date, std::vector<std::string>>;
using PREDICATE = std::function<bool(const Date&, const std::string&)>;

std::ostream& operator<<(std::ostream& out, const DATABASE& db);

class Database
{
public:
    void Add(const Date date, const std::string event);

    void Print(std::ostream &out) const;

    int RemoveIf(PREDICATE predicate);

    std::vector<std::string> FindIf(PREDICATE predicate) const;

    std::string Last(const Date &date) const;

private:
    DATABASE Remove(PREDICATE predicate) const;

    std::unordered_set<std::string> events_;
    DATABASE database_;
};