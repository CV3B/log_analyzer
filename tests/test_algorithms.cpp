#include <gtest/gtest.h>
#include <vector>

#include "../algorithms.hpp"

bool is_above_30(int x) {
    return x > 30;
}

TEST(CountIfIn, CountsWithFunctionPredicate) {
    std::vector<int> ints {1, 20, 30, 50, 60};
    EXPECT_EQ(algorithms::count_if_in(ints, is_above_30), 2);
}

TEST(CountIfIn, CountsWithLambdaPredicate) {
    std::vector<int> ints {1, 20, 30, 50, 60};
    EXPECT_EQ(algorithms::count_if_in(ints, [](int x) { return x > 20; }), 3);
}

TEST(CountIfIn, EmptyCollectionGivesZero) {
    std::vector<int> ints {};
    EXPECT_EQ(algorithms::count_if_in(ints, is_above_30), 0);
}