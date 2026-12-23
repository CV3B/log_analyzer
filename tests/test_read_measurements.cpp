#include <gtest/gtest.h>
#include <vector>
#include <stdexcept>
#include <filesystem>
#include <string>
#include <fstream>

#include "../reader.hpp"

TEST(ReaderValid, ReadsFileWithBlankLines) {
    std::vector<parser::Measurement> results = reader::read_measurements(std::filesystem::path{TEST_DATA_DIR} / "blank_lines.txt");

    ASSERT_EQ(results.size(), 5);

    EXPECT_EQ(results[0].sensorId, 1);
    EXPECT_EQ(results[0].value, 80);
    EXPECT_EQ(results[2].sensorId, 3);
    EXPECT_EQ(results[2].value, 40);
}

TEST(ReaderValid, ReturnsNothingWithEmptyFile) {
    std::vector<parser::Measurement> results = reader::read_measurements(std::filesystem::path{TEST_DATA_DIR} / "empty.txt");

    ASSERT_EQ(results.size(), 0);
}

TEST(ReaderValid, ReadsFile) {
    std::vector<parser::Measurement> results = reader::read_measurements(std::filesystem::path{TEST_DATA_DIR} / "example.txt");

    ASSERT_EQ(results.size(), 4);

    EXPECT_EQ(results[0].sensorId, 1);
    EXPECT_EQ(results[0].value, 20);
    EXPECT_EQ(results[3].sensorId, 2);
    EXPECT_EQ(results[3].value, 60);
}

TEST(ReaderFormat, RejectsFileWithExtraText) {
    try {
        reader::read_measurements(std::filesystem::path{TEST_DATA_DIR} / "extra_text.txt");
        FAIL() << "Expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_NE(std::string(error.what()).find("Line 2"), std::string::npos);
    }
}

TEST(ReaderRange, RejectsFileWithId0) {
    EXPECT_THROW(reader::read_measurements(std::filesystem::path{TEST_DATA_DIR} / "id_0.txt"), std::out_of_range);
}

TEST(ReaderRange, RejectsFileWithValue101) {
    EXPECT_THROW(reader::read_measurements(std::filesystem::path{TEST_DATA_DIR} / "value_101.txt"), std::out_of_range);
}

TEST(ReaderValid, AcceptsMinAndMax) {
    std::vector<parser::Measurement> results = reader::read_measurements(std::filesystem::path{TEST_DATA_DIR} / "min_max.txt");

    ASSERT_EQ(results.size(), 2);

    EXPECT_EQ(results[0].sensorId, 1);
    EXPECT_EQ(results[0].value, 0);
    EXPECT_EQ(results[1].sensorId, 1);
    EXPECT_EQ(results[1].value, 100);
}

TEST(ReaderFormat, RejectsFileWithoutNumber) {
    EXPECT_THROW(reader::read_measurements(std::filesystem::path{TEST_DATA_DIR} / "not_a_number.txt"), std::invalid_argument);
}

TEST(ReaderFormat, RejectsFileWithTooLargeNumber) {
    EXPECT_THROW(reader::read_measurements(std::filesystem::path{TEST_DATA_DIR} / "too_large_number.txt"), std::invalid_argument);
}

TEST(ReaderFile, RejectsFileThatDoesNotExist) {
    EXPECT_THROW(reader::read_measurements(std::filesystem::path{TEST_DATA_DIR} / "this_file_does_not_exist.txt"), std::runtime_error);
}

TEST(ReaderLimit, RejectFileSizeLargerThanMaxMeasurements) {
    std::filesystem::path path = std::filesystem::temp_directory_path() / "test_read_max_measurement_test.txt";
    std::ofstream file(path);

    ASSERT_TRUE(file);

    for (std::size_t i = 0; i <= reader::kMaxMeasurements; i++)
    {
        file << "1 80\n";
    }

    file.close();
    
    EXPECT_THROW(reader::read_measurements(path), std::length_error);

    std::filesystem::remove(path);
}