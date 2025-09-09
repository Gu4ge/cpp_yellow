#include "database.h"

#include <algorithm>

std::ostream &operator<<(std::ostream &out, const DATABASE &db)
{
    for (auto &[date, vec_event] : db)
    {
        for (auto event : vec_event)
        {
            out << date << ' ' << event << '\n';
        }
    }
    return out;
}

void Database::Add(const Date date, const std::string event)
{
    std::ostringstream s("");
    s << date << ' ' << event;
    if (events_.count(s.str()) == 0)
    {
        events_.insert(s.str());
        database_[date].push_back(event);
    }
}

void Database::Print(std::ostream &out) const
{
    out << database_;
}

std::string Database::Last(const Date &date) const
{
    if (database_.empty() || database_.begin()->first > date)
    {
        return "No entries";
    }

    auto it = database_.upper_bound(date);

    if (it != database_.begin())
    {
        --it;
    }
    else
    {
        return "No entries";
    }

    if (it->second.empty())
    {
        return "No entries";
    }

    std::ostringstream s("");
    s << it->first << ' ' << it->second.back();
    return s.str();
}

int Database::RemoveIf(PREDICATE predicate)
{
    int count = 0;
    auto it = database_.begin();
    while (it != database_.end())
    {
        const Date &current_date = it->first;
        auto &vec_event = it->second;

        auto last = std::stable_partition(vec_event.begin(), vec_event.end(), [&predicate, &current_date](const std::string &event)
                                          { return !(predicate(current_date, event)); });
        for (auto it1 = last; it1 != vec_event.end(); ++it1)
        {
            std::ostringstream s("");
            s << current_date << ' ' << *it1;
            events_.erase(s.str());
        }
        count += std::distance(last, vec_event.end());
        vec_event.erase(last, vec_event.end());
        if (vec_event.empty())
        {
            it = database_.erase(it);
        }
        else
        {
            it++;
        }
    };
    return count;
}

std::vector<std::string> Database::FindIf(PREDICATE predicate) const
{
    std::vector<std::string> res;
    DATABASE db = Remove(predicate);
    for (auto &[date, vec_event] : db)
    {
        for (auto event : vec_event)
        {
            std::ostringstream s("");
            s << date << ' ' << event;
            res.push_back(s.str());
        }
    }
    return res;
}

DATABASE Database::Remove(PREDICATE predicate) const
{
    DATABASE res = database_;
    auto it = res.begin();
    while (it != res.end())
    {
        const Date &current_date = it->first;
        auto &vec_event = it->second;

        auto last = std::stable_partition(vec_event.begin(), vec_event.end(), [&predicate, &current_date](const std::string &event)
                                          { return (predicate(current_date, event)); });
        vec_event.erase(last, vec_event.end());
        if (vec_event.empty())
        {
            it = res.erase(it);
        }
        else
        {
            it++;
        }
    };
    return res;
}
