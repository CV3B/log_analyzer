#include <format>
#include <vector>

#include "presentation.hpp"

std::string presentation::format_results(const std::vector<analysis::Result>& results)
{
    if (results.empty()) {
        return "No measurements\n";
    }

    std::string formattedResults{};

    for (const auto& result : results) {

        formattedResults += std::format("sensor {}: count={} min={} max={} mean={:.2f}", 
        result.id, 
        result.statistic.count(), 
        result.statistic.minimum(), 
        result.statistic.maximum(),
        result.statistic.mean());

        formattedResults += "\n";
    }

    return formattedResults;
}