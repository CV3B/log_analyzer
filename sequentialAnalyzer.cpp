#include <vector>
#include <cstddef>

#include "analyzer.hpp"
#include "grouping.hpp"
#include "sequentialAnalyzer.hpp"

std::vector<analysis::Result> analysis::SequentialAnalyzer::analyze(const std::vector<parser::Measurement> &data) const
{
    return analysis::to_results(analysis::group_by_sensor(data));
}
