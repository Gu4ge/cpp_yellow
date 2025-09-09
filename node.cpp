#include "node.h"

bool EmptyNode::Evaluate(const Date &date, const std::string &event) const{
    return true;
}

DateComparisonNode::DateComparisonNode(const Comparison cmp, const Date date) : cmp_(cmp), date_(date) {}
bool DateComparisonNode::Evaluate(const Date &date, const std::string &event) const{
    switch (cmp_)
    {
    case Comparison::Less:
        return date < date_;
    case Comparison::LessOrEqual:
        return date <= date_;
    case Comparison::Equal:
        return date == date_;
    case Comparison::NotEqual:
        return date != date_;
    case Comparison::Greater:
        return date > date_;
    case Comparison::GreaterOrEqual:
        return date >= date_;
    default:
        throw std::invalid_argument("invalid_argument");
    }
}

EventComparisonNode::EventComparisonNode(const Comparison cmp, const std::string& value) : cmp_(cmp), value_(value) {}
bool EventComparisonNode::Evaluate(const Date &date, const std::string& event) const{
    switch (cmp_)
    {
    case Comparison::Less:
        return event < value_;
    case Comparison::LessOrEqual:
        return event <= value_;
    case Comparison::Equal:
        return event == value_;
    case Comparison::NotEqual:
        return event != value_;
    case Comparison::Greater:
        return event > value_;
    case Comparison::GreaterOrEqual:
        return event >= value_;
    default:
        throw std::invalid_argument("invalid_argument");
    }
}

LogicalOperationNode::LogicalOperationNode(const LogicalOperation lo, const std::shared_ptr<Node> left, const std::shared_ptr<Node> right) : lo_(lo), left_(left), right_(right) {}
bool LogicalOperationNode::Evaluate(const Date &date, const std::string &event) const {
    switch (lo_)
    {
    case LogicalOperation::Or:
        return left_->Evaluate(date, event) || right_->Evaluate(date, event);
    case LogicalOperation::And:
        return left_->Evaluate(date, event) && right_->Evaluate(date, event);
    default:
        throw std::invalid_argument("invalid_argument");
    }
}