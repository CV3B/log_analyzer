#include <gtest/gtest.h>
#include <stdexcept>

#include "../parallelAnalyzer.hpp"
#include "../sequentialAnalyzer.hpp"

void expect_same_as_sequential(const std::vector<parser::Measurement>& data, std::size_t threads) {
    auto expected = analysis::SequentialAnalyzer{}.analyze(data);
    auto actual   = analysis::ParallelAnalyzer{threads}.analyze(data);

    ASSERT_EQ(expected.size(), actual.size());

    for (std::size_t i = 0; i < expected.size(); ++i) {
        EXPECT_EQ(expected[i].id, actual[i].id);
        EXPECT_EQ(expected[i].statistic.count(),   actual[i].statistic.count());
        EXPECT_EQ(expected[i].statistic.sum(),     actual[i].statistic.sum());
        EXPECT_EQ(expected[i].statistic.minimum(), actual[i].statistic.minimum());
        EXPECT_EQ(expected[i].statistic.maximum(), actual[i].statistic.maximum());
    }
}

TEST(ParallelAnalyzerValid, AcceptsZeroData) {
    std::vector<parser::Measurement> data{};
    expect_same_as_sequential(data, 4);
}

TEST(ParallelAnalyzerValid, AcceptsOneData) {
    std::vector<parser::Measurement> data{{1, 20}};
    expect_same_as_sequential(data, 4);
}

TEST(ParallelAnalyzerValid, Accepts100Data) {
    std::vector<parser::Measurement> data;
    for (size_t i = 0; i < 100; i++)
    {
        auto sensorId = i % 7 + 1;
        auto value = (i * 37 + sensorId * 11) % 101;
        data.push_back({static_cast<std::uint16_t>(sensorId), static_cast<std::uint8_t>(value)});
    }
    
    expect_same_as_sequential(data, 4);
}

TEST(ParallelAnalyzerValid, AcceptsUnevenData) {
    std::vector<parser::Measurement> data{{1, 20}, {2, 40}, {1, 80}, {2, 60}, {3, 40}, {1, 20}, {2, 40}, {1, 80}, {2, 60}, {3, 40}};
    expect_same_as_sequential(data, 3);
}

TEST(ParallelAnalyzerValid, AcceptsMoreThreadsThanData) {
    std::vector<parser::Measurement> data{{1, 20}, {2, 40}, {1, 80}, {2, 60}};
    expect_same_as_sequential(data, 6);
}

TEST(ParallelAnalyzerInvalid, RejectsThreadCountZero) {
    EXPECT_THROW(analysis::ParallelAnalyzer(0), std::invalid_argument);
}

TEST(ParallelAnalyzerInvalid, RejectsThreadCountOverMax) {
    EXPECT_THROW(analysis::ParallelAnalyzer(analysis::kMaxThreads + 1), std::invalid_argument);
}

TEST(ParallelAnalyzerValid, AcceptsThreadCountMax) {
    std::vector<parser::Measurement> data{{1, 20}, {2, 40}, {1, 80}, {2, 60}};
    expect_same_as_sequential(data, analysis::kMaxThreads);
}
