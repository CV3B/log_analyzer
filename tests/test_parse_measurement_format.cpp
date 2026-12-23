#include <gtest/gtest.h>
#include "../parser.hpp"
#include <stdexcept>

TEST(ParserFormat, RejectsExtraText) {
    EXPECT_THROW(parser::parse_measurement("1 80 extra"), std::invalid_argument);
}

TEST(ParserFormat, RejectsIdText) {
    EXPECT_THROW(parser::parse_measurement("id 80"), std::invalid_argument);
}

TEST(ParserFormat, RejectsValueText) {
    EXPECT_THROW(parser::parse_measurement("1 value"), std::invalid_argument);
}

TEST(ParserFormat, RejectsValueTextWithNumberIn) {
    EXPECT_THROW(parser::parse_measurement("1 2value"), std::invalid_argument);
}

TEST(ParserFormat, RejectsIdTextWithNumberIn) {
    EXPECT_THROW(parser::parse_measurement("1id 2"), std::invalid_argument);
}

TEST(ParserFormat, RejectsValueTooLarge) {
    EXPECT_THROW(parser::parse_measurement("1 999999999999999999"), std::invalid_argument);
}

TEST(ParserFormat, RejectsDoubleValue) {
    EXPECT_THROW(parser::parse_measurement("1 2.5"), std::invalid_argument);
}

TEST(ParserFormat, RejectsSymbolInValue) {
    EXPECT_THROW(parser::parse_measurement("1 +80"), std::invalid_argument);
}