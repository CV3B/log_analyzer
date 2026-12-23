#include <future>
#include <stdexcept>
#include <span>
#include <algorithm>

#include "parallelAnalyzer.hpp"
#include "grouping.hpp"
#include "statistics.hpp"

std::vector<analysis::Result> analysis::ParallelAnalyzer::analyze(const std::vector<parser::Measurement> &data) const
{
    std::size_t threadWorkers = std::min(data.size(), threadCount_);

    std::vector<std::future<std::vector<analysis::Statistics>>> tasks;
    for (std::size_t i = 0; i < threadWorkers; i++)
    {
        auto start = i * data.size() / threadWorkers;
        auto end = (i + 1) * data.size() / threadWorkers;
        auto slice = std::span(data).subspan(start, end - start);
        tasks.push_back(std::async(std::launch::async, group_by_sensor, slice));
    }

    std::vector<analysis::Statistics> statistics(parser::kMaxSensorId + 1);
    for (auto& task : tasks) {
        auto taskResult = task.get();
        for (size_t i = 0; i < statistics.size(); i++)
        {
            statistics[i].merge(taskResult[i]);
        }
    }
    

    return to_results(statistics);
}