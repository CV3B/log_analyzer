#include <gtest/gtest.h>
#include "../parser.hpp"
#include <stdexcept>

TEST(ParserRange, RejectsValueAbove100) {
    EXPECT_THROW(parser::parse_measurement("1 101"), std::out_of_range);
}

TEST(ParserRange, RejectsIdAbove999) {
    EXPECT_THROW(parser::parse_measurement("1000 80"), std::out_of_range);
}

TEST(ParserRange, RejectsValueUnder0) {
    EXPECT_THROW(parser::parse_measurement("1 -1"), std::out_of_range);
}

TEST(ParserRange, RejectsIdUnder1) {
    EXPECT_THROW(parser::parse_measurement("0 80"), std::out_of_range);
}

TEST(ParserRange, RejectsValue300) {
    EXPECT_THROW(parser::parse_measurement("1 300"), std::out_of_range);
}