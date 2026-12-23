#include <fstream>
#include <string>
#include <stdexcept>
#include <format>
#include <vector>

#include "reader.hpp"

std::vector<parser::Measurement> reader::read_measurements(const std::filesystem::path &filepath)
{
    std::ifstream file(filepath);
    std::string line;
    std::vector<parser::Measurement> measurements{};
    int rowCounter = 0;

    if (!file) {
        throw std::runtime_error{std::format("Cannot open {}", filepath.string())};
    }

    while (std::getline(file, line)) {
        rowCounter++;

        if (line.find_first_not_of(" \r\t\n") == std::string::npos) {
            continue;
        }

        try {
            parser::Measurement parsed = parser::parse_measurement(line);

            if (measurements.size() >= reader::kMaxMeasurements) {
                throw std::length_error{std::format("The amount of measurements exceeds the max count of {}", reader::kMaxMeasurements)};
            }

            measurements.push_back(parsed);
        } catch (const std::invalid_argument& error) {
            throw std::invalid_argument{std::format("Line {}: {}", rowCounter, error.what())};
        } catch (const std::out_of_range& error) {
            throw std::out_of_range{std::format("Line {}: {}", rowCounter, error.what())};
        }
    }

    return measurements;
}