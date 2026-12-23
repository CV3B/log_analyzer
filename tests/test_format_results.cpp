#include <gtest/gtest.h>
#include <vector>

#include "../presentation.hpp"
#include "../sequentialAnalyzer.hpp"

TEST(FormatResults, AcceptsEmptyResults) {
    EXPECT_EQ(presentation::format_results(std::vector<analysis::Result>{}), "No measurements\n");
}

TEST(FormatResults, AcceptsTwoResults) {
    std::vector<parser::Measurement> data{{1, 20}, {2, 40}, {1, 80}, {2, 60}};
    analysis::SequentialAnalyzer analyzer{};
    std::vector<analysis::Result> results = analyzer.analyze(data);

    EXPECT_EQ(presentation::format_results(results), 
        "sensor 1: count=2 min=20 max=80 mean=50.00\n"
        "sensor 2: count=2 min=40 max=60 mean=50.00\n");
}

TEST(FormatResults, ReturnsCorrectDecimals) {
    std::vector<parser::Measurement> data{{1, 2}, {1, 1}};
    analysis::SequentialAnalyzer analyzer{};
    std::vector<analysis::Result> results = analyzer.analyze(data);

    EXPECT_EQ(presentation::format_results(results), "sensor 1: count=2 min=1 max=2 mean=1.50\n");
}