#include <iostream>
#include <vector>
#include <memory>
#include <cstdlib>
#include <cstring>
#include <charconv>
#include <format>

#include "reader.hpp"
#include "sequentialAnalyzer.hpp"
#include "parallelAnalyzer.hpp"
#include "presentation.hpp"

int main(int argc, char* argv[]) {
    try {    
        std::unique_ptr<analysis::Analyzer> analyzer;
        
        if (argc == 3 && strcmp(argv[2], "sequential") == 0) {
            analyzer = std::make_unique<analysis::SequentialAnalyzer>();
        }
        else if(argc == 4 && strcmp(argv[2], "parallel") == 0) {
            std::size_t threadCount{};
            const char* end = argv[3] + std::strlen(argv[3]);
            auto [threadCountPtr, threadCountEc] = std::from_chars(argv[3], end, threadCount);

            if (threadCountEc != std::errc() || threadCountPtr != end || threadCount == 0 ||threadCount > analysis::kMaxThreads) {
                std::cerr << std::format("The thread count must be a number between 1..{}", analysis::kMaxThreads) << "\n";
                return EXIT_FAILURE;
            }

            analyzer = std::make_unique<analysis::ParallelAnalyzer>(threadCount);
        }
        else {
            std::cerr << "Wrong usage!" << "\n" << "log_analyzer <file> sequential | parallel <N>" << "\n";
            return EXIT_FAILURE;
        }
        
        std::vector<parser::Measurement> measurements = reader::read_measurements(argv[1]);
        std::vector<analysis::Result> analyzedMeasurements = analyzer->analyze(measurements);
        std::string formattedResults = presentation::format_results(analyzedMeasurements);

        std::cout << formattedResults;
    } catch(const std::exception& error) {
        std::cerr << error.what() << "\n";
        return EXIT_FAILURE;
    }
    

    return EXIT_SUCCESS;
}