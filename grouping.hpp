#ifndef GROUPING_HPP
#define GROUPING_HPP

#include <vector>
#include <span>

#include "analyzer.hpp"

namespace analysis
{
    std::vector<analysis::Statistics> group_by_sensor(std::span<const parser::Measurement> data);
    std::vector<analysis::Result> to_results(const std::vector<analysis::Statistics>& statistics);
}

#endif
