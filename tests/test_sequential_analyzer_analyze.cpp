#include <gtest/gtest.h>
#include <vector>

#include "../sequentialAnalyzer.hpp"

TEST(SequentialAnalyzerValid, AcceptsZeroData) {
    std::vector<parser::Measurement> data{};
    analysis::SequentialAnalyzer analyzer{};

    EXPECT_EQ(analyzer.analyze(data).size(), 0);
}

TEST(SequentialAnalyzerValid, AcceptsData) {
    std::vector<parser::Measurement> data{{1, 20}, {2, 40}, {1, 80}, {2, 60}};
    analysis::SequentialAnalyzer analyzer{};
    std::vector<analysis::Result> results = analyzer.analyze(data);

    ASSERT_EQ(results.size(), 2);

    EXPECT_EQ(results[0].id, 1);
    EXPECT_EQ(results[1].id, 2);

    EXPECT_EQ(results[0].statistic.sum(), 100);
    EXPECT_EQ(results[1].statistic.sum(), 100);

    EXPECT_EQ(results[0].statistic.count(), 2);
    EXPECT_EQ(results[1].statistic.count(), 2);

    EXPECT_EQ(results[0].statistic.maximum(), 80);
    EXPECT_EQ(results[1].statistic.maximum(), 60);

    EXPECT_EQ(results[0].statistic.minimum(), 20);
    EXPECT_EQ(results[1].statistic.minimum(), 40);

    EXPECT_DOUBLE_EQ(results[0].statistic.mean(), 50);
    EXPECT_DOUBLE_EQ(results[1].statistic.mean(), 50);
}

TEST(SequentialAnalyzerValid, AcceptsMaxAndMinData) {
    std::vector<parser::Measurement> data{{999, 100}, {1, 0}, {999, 0}};
    analysis::SequentialAnalyzer analyzer{};
    std::vector<analysis::Result> results = analyzer.analyze(data);

    ASSERT_EQ(results.size(), 2);

    EXPECT_EQ(results[0].id, 1);
    EXPECT_EQ(results[1].id, 999);
}

TEST(SequentialAnalyzerValid, ReturnsRightOrder) {
    std::vector<parser::Measurement> data{{4, 100}, {1, 0}, {4, 0}, {2, 60}};
    analysis::SequentialAnalyzer analyzer{};
    std::vector<analysis::Result> results = analyzer.analyze(data);

    ASSERT_EQ(results.size(), 3);

    EXPECT_EQ(results[0].id, 1);
    EXPECT_EQ(results[1].id, 2);
    EXPECT_EQ(results[2].id, 4);
}