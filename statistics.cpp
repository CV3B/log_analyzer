#include <stdexcept>
#include <algorithm>

#include "statistics.hpp"

void analysis::Statistics::add(int value)
{
    if (value < 0 || value > 100) {
        throw std::out_of_range{"Value must be between 0..100"};
    }

    ++count_;
    sum_ += value;
    minimum_ = std::min(minimum_, value);
    maximum_ = std::max(maximum_, value);
}

long long analysis::Statistics::count() const
{
    return count_;
}

long long analysis::Statistics::sum() const
{
    return sum_;
}

int analysis::Statistics::minimum() const
{
    require_data();
    return minimum_;
}

int analysis::Statistics::maximum() const
{
    require_data();
    return maximum_;
}

double analysis::Statistics::mean() const
{
    require_data();
    return static_cast<double>(sum_) / count_;
}

void analysis::Statistics::merge(const Statistics& item)
{
    count_ += item.count_;
    sum_ += item.sum_;
    maximum_ = std::max(maximum_, item.maximum_);
    minimum_ = std::min(minimum_, item.minimum_);
}
