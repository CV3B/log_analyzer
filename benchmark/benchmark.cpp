#include <vector>
#include <iostream>
#include <chrono>
#include <cstdlib>
#include <algorithm>

#include "../analyzer.hpp"
#include "../reader.hpp"
#include "../sequentialAnalyzer.hpp"
#include "../parallelAnalyzer.hpp"

constexpr std::size_t kTurns = 5;

template<class Operation>
double time_ms(Operation operation, std::vector<analysis::Result>& output) {
    const auto start = std::chrono::steady_clock::now();
    output = operation();
    const auto elapsed = std::chrono::steady_clock::now() - start;
    return std::chrono::duration<double, std::milli>{elapsed}.count();
}

double median(std::vector<double> times) {
    std::sort(times.begin(), times.end());
    return times.size() % 2 == 0 
        ? (times.at((times.size() / 2) - 1) + times.at(times.size() / 2)) / 2 
        : times.at(times.size() / 2);
}

std::vector<double> measure_analyzer_runs(const analysis::Analyzer& analyzer, const std::vector<parser::Measurement>& measurements, std::vector<analysis::Result>& output) {
    std::vector<double> times {};

    for (size_t i = 0; i < kTurns; i++)
    {
        times.push_back(time_ms([&] { return analyzer.analyze(measurements); }, output));
    }

    return times;
}

bool same_results(const std::vector<analysis::Result>& inputA, const std::vector<analysis::Result>& inputB) {
    if (inputA.size() != inputB.size()) {
        return false;
    }

    for (size_t i = 0; i < inputA.size(); i++)
    {
        if (inputA[i].id != inputB[i].id 
            || inputA[i].statistic.count() != inputB[i].statistic.count()
            || inputA[i].statistic.maximum() != inputB[i].statistic.maximum()
            || inputA[i].statistic.minimum() != inputB[i].statistic.minimum()
            || inputA[i].statistic.mean() != inputB[i].statistic.mean()
            || inputA[i].statistic.sum() != inputB[i].statistic.sum()) {
                return false;
            }
    }

    return true;    
}

int main(int argc, char* argv[]) {
    try {
        if (argc != 2) {
            std::cerr << "Wrong usage!" << "\n" << "benchmark <file>" << "\n";
            return EXIT_FAILURE;
        }
    
        auto measurements = reader::read_measurements(argv[1]);
        std::vector<analysis::Result> sequentialOutput{};
        analysis::SequentialAnalyzer sequentialAnalyzer{};
        auto sequentialAnalyzerTimes = measure_analyzer_runs(sequentialAnalyzer, measurements, sequentialOutput);

        auto sequentialTimesMedian = median(sequentialAnalyzerTimes);

        std::cout << "Sequential operations median time: " << sequentialTimesMedian << " ms" << "\n" 
            << "Maximum time: " << *std::max_element(sequentialAnalyzerTimes.begin(), sequentialAnalyzerTimes.end()) << " ms" << "\n"
            << "Minimum time: " << *std::min_element(sequentialAnalyzerTimes.begin(), sequentialAnalyzerTimes.end()) << " ms" << "\n"
            << "Amount of rows handled: " << measurements.size() << "\n";

        std::vector<std::size_t> threads {1, 2, 4, 8};
        for (const auto& threadCount : threads) {
            analysis::ParallelAnalyzer parallelAnalyzer{threadCount};
            std::vector<analysis::Result> parallelOutput{};
            
            auto parallelAnalyzerTimes = measure_analyzer_runs(parallelAnalyzer, measurements, parallelOutput);
            if (!same_results(sequentialOutput, parallelOutput)) {
                std::cerr << "Sequential output does not equal the parallel output" << "\n";
                return EXIT_FAILURE;
            }

            auto parallelTimesMedian = median(parallelAnalyzerTimes);
            std::cout << "Parallel operation with " << threadCount << " threads, median time: " << parallelTimesMedian << " ms" << "\n" 
                << "Maximum time: " << *std::max_element(parallelAnalyzerTimes.begin(), parallelAnalyzerTimes.end()) << " ms" << "\n"
                << "Minimum time: " << *std::min_element(parallelAnalyzerTimes.begin(), parallelAnalyzerTimes.end()) << " ms" << "\n"
                << "Amount of rows handled: " << measurements.size() << "\n";
        }
    } catch(const std::exception& error) {
        std::cerr << error.what() << "\n";
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}