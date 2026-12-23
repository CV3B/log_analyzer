#include <gtest/gtest.h>
#include "../parser.hpp"
#include <stdexcept>

TEST(ParserValid, GivesCorrectIdAndValue) {
    parser::Measurement parsed = parser::parse_measurement("1 80");
    EXPECT_EQ(parsed.sensorId, 1);
    EXPECT_EQ(parsed.value, 80);
}

TEST(ParserValid, AcceptsEndsWithWhitespace) {
    parser::Measurement parsed = parser::parse_measurement("1 80 ");
    EXPECT_EQ(parsed.sensorId, 1);
    EXPECT_EQ(parsed.value, 80);
}

TEST(ParserValid, AcceptsStartsWithWhitespace) {
    parser::Measurement parsed = parser::parse_measurement(" 1 80");
    EXPECT_EQ(parsed.sensorId, 1);
    EXPECT_EQ(parsed.value, 80);
}

TEST(ParserValid, AcceptsLineEnding) {
    parser::Measurement parsed = parser::parse_measurement("1 80\r");
    EXPECT_EQ(parsed.sensorId, 1);
    EXPECT_EQ(parsed.value, 80);
}

TEST(ParserValid, AcceptsTab) {
    parser::Measurement parsed = parser::parse_measurement("1 \t80");
    EXPECT_EQ(parsed.sensorId, 1);
    EXPECT_EQ(parsed.value, 80);
}

TEST(ParserValid, AcceptsMaxIdNumber) {
    parser::Measurement parsed = parser::parse_measurement("999 80");
    EXPECT_EQ(parsed.sensorId, 999);
    EXPECT_EQ(parsed.value, 80);
}

TEST(ParserValid, AcceptsMaxValueNumber) {
    parser::Measurement parsed = parser::parse_measurement("1 100");
    EXPECT_EQ(parsed.sensorId, 1);
    EXPECT_EQ(parsed.value, 100);
}


TEST(ParserValid, AcceptsMinValueNumber) {
    parser::Measurement parsed = parser::parse_measurement("1 0");
    EXPECT_EQ(parsed.sensorId, 1);
    EXPECT_EQ(parsed.value, 0);
}