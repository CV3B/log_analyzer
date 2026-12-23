#include <cstddef>

#include "grouping.hpp"
#include "algorithms.hpp"

static bool has_data(const analysis::Statistics& statistic) {
    return statistic.count() > 0;
}

std::vector<analysis::Statistics> analysis::group_by_sensor(std::span<const parser::Measurement> data)
{
    std::vector<analysis::Statistics> statistics(parser::kMaxSensorId + 1);

    for (const auto& d : data) {
        statistics.at(d.sensorId).add(d.value);
    }

    return statistics;
}

std::vector<analysis::Result> analysis::to_results(const std::vector<analysis::Statistics>& statistics) {
    std::vector<analysis::Result> results{};
    results.reserve(algorithms::count_if_in(statistics, has_data));

    for (std::size_t i = 0; i < statistics.size(); i++)
    {
        if (has_data(statistics[i])) {
            results.push_back(analysis::Result{static_cast<int>(i), statistics[i]});
        }
    }              

    return results;
}