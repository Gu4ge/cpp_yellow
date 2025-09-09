#pragma once

#include "date.h"

#include <memory>

enum class LogicalOperation
{
    Or,
    And
};

enum class Comparison
{
    Less,
    LessOrEqual,
    Greater,
    GreaterOrEqual,
    Equal,
    NotEqual
};
class Node
{
public:
    virtual bool Evaluate(const Date &date, const std::string &event) const = 0;
    virtual ~Node() = default;
};

class EmptyNode : public Node
{
public:
    bool Evaluate(const Date &date, const std::string &event) const override;
};

class DateComparisonNode : public Node
{
public:
    DateComparisonNode(const Comparison cmp, const Date date);
    bool Evaluate(const Date &date, const std::string &event) const override;

private:
    Comparison cmp_;
    Date date_;
};

class EventComparisonNode : public Node
{
public:
    EventComparisonNode(const Comparison cmp, const std::string &value);
    bool Evaluate(const Date &date, const std::string &event) const override;

private:
    Comparison cmp_;
    std::string value_;
};

class LogicalOperationNode : public Node
{
public:
    LogicalOperationNode(const LogicalOperation lo, const std::shared_ptr<Node> left, const std::shared_ptr<Node> right);
    bool Evaluate(const Date &date, const std::string &event) const override;

private:
    LogicalOperation lo_;
    std::shared_ptr<Node> left_, right_;
};
