#ifndef READER_HPP
#define READER_HPP

#include <vector>
#include <filesystem>
#include <cstddef>

#include "parser.hpp"

namespace reader {
    static constexpr std::size_t kMaxMeasurements = 5000000;

    std::vector<parser::Measurement> read_measurements(const std::filesystem::path& filepath);
}

#endif