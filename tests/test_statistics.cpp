#include <gtest/gtest.h>
#include <stdexcept>

#include "../statistics.hpp"

TEST(StatisticsEmpty, AcceptsCountAndSumIsZero) {
    analysis::Statistics statistics;

    EXPECT_EQ(statistics.count(), 0);
    EXPECT_EQ(statistics.sum(), 0);
}

TEST(StatisticsEmpty, MinimumThrowsWhenEmpty) {
    analysis::Statistics statistics;

    EXPECT_THROW(statistics.minimum(), std::logic_error);
}

TEST(StatisticsEmpty, MaximumThrowsWhenEmpty) {
    analysis::Statistics statistics;

    EXPECT_THROW(statistics.maximum(), std::logic_error);
}

TEST(StatisticsEmpty, MeanThrowsWhenEmpty) {
    analysis::Statistics statistics;

    EXPECT_THROW(statistics.mean(), std::logic_error);
}


TEST(StatisticsValid, AcceptsOneAddedValue) {
    analysis::Statistics statistics;
    statistics.add(80);

    EXPECT_EQ(statistics.count(), 1);
    EXPECT_EQ(statistics.minimum(), 80);
    EXPECT_EQ(statistics.maximum(), 80);
}

TEST(StatisticsValid, AcceptsThreeAddedValues) {
    analysis::Statistics statistics;
    statistics.add(80);
    statistics.add(20);
    statistics.add(50);


    EXPECT_EQ(statistics.count(), 3);
    EXPECT_EQ(statistics.minimum(), 20);
    EXPECT_EQ(statistics.maximum(), 80);
    EXPECT_EQ(statistics.sum(), (80 + 20 + 50));
}

TEST(StatisticsValid, Accepts100And0) {
    analysis::Statistics statistics;
    statistics.add(0);
    statistics.add(100);


    EXPECT_EQ(statistics.minimum(), 0);
    EXPECT_EQ(statistics.maximum(), 100);
}

TEST(StatisticsValid, MeanReturnsDouble) {
    analysis::Statistics statistics;
    statistics.add(1);
    statistics.add(2);

    EXPECT_DOUBLE_EQ(statistics.mean(), 1.5);
}

TEST(StatisticsRange, RejectsValue101AndMinus1) {
    analysis::Statistics statistics;
    
    EXPECT_THROW(statistics.add(-1), std::out_of_range);
    EXPECT_THROW(statistics.add(101), std::out_of_range);    
}

TEST(StatisticsRange, ObjectIsTheSameAfterThrow) {
    analysis::Statistics statistics;
    statistics.add(1);
    statistics.add(80);
    
    ASSERT_THROW(statistics.add(-1), std::out_of_range);

    EXPECT_EQ(statistics.sum(), 80 + 1);
    EXPECT_EQ(statistics.minimum(), 1);
    EXPECT_EQ(statistics.maximum(), 80);
    EXPECT_EQ(statistics.count(), 2);
}

TEST(StatisticsMerge, DataPlusEmpty) {
    analysis::Statistics statistics;
    statistics.add(1);
    statistics.add(80);

    analysis::Statistics statisticsItemEmpty;
    statistics.merge(statisticsItemEmpty);

    EXPECT_EQ(statistics.sum(), 80 + 1);
    EXPECT_EQ(statistics.minimum(), 1);
    EXPECT_EQ(statistics.maximum(), 80);
    EXPECT_EQ(statistics.count(), 2);
    EXPECT_DOUBLE_EQ(statistics.mean(), 40.5);
}

TEST(StatisticsMerge, EmptyPlusData) {
    analysis::Statistics statisticsEmpty;

    analysis::Statistics statisticsItem;
    statisticsItem.add(1);
    statisticsItem.add(80);

    statisticsEmpty.merge(statisticsItem);

    EXPECT_EQ(statisticsEmpty.sum(), 80 + 1);
    EXPECT_EQ(statisticsEmpty.minimum(), 1);
    EXPECT_EQ(statisticsEmpty.maximum(), 80);
    EXPECT_EQ(statisticsEmpty.count(), 2);
    EXPECT_DOUBLE_EQ(statisticsEmpty.mean(), 40.5);
}

TEST(StatisticsMerge, EmptyPlusEmpty) {
    analysis::Statistics statisticsEmpty;

    analysis::Statistics statisticsItemEmpty;
    statisticsEmpty.merge(statisticsItemEmpty);

    EXPECT_EQ(statisticsEmpty.sum(), 0);
    EXPECT_THROW(statisticsEmpty.minimum(), std::logic_error);
    EXPECT_THROW(statisticsEmpty.maximum(), std::logic_error);
    EXPECT_EQ(statisticsEmpty.count(), 0);
}

TEST(StatisticsMerge, DataPlusData) {
    analysis::Statistics statistics;
    statistics.add(20);
    statistics.add(40);
    
    analysis::Statistics statisticsItem;
    statisticsItem.add(80);
    statisticsItem.add(60);

    statistics.merge(statisticsItem);

    EXPECT_EQ(statistics.sum(), 80 + 20 + 40 + 60);
    EXPECT_EQ(statistics.minimum(), 20);
    EXPECT_EQ(statistics.maximum(), 80);
    EXPECT_EQ(statistics.count(), 4);
    EXPECT_DOUBLE_EQ(statistics.mean(), 50);
}

