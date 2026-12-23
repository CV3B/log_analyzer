#include "parser.hpp"

#include <charconv>
#include <sstream>
#include <stdexcept>
#include <string>
#include <format>

parser::Measurement parser::parse_measurement(const std::string &line)
{
    std::istringstream input(line);
    std::string sensorIdChar;
    std::string valueChar;
    std::string extra;

    if(!(input >> sensorIdChar >> valueChar) || (input >> extra)){
        throw std::invalid_argument{"Expected two integers"};
    }

    int sensorId{};
    auto [sensorIdPtr, sensorIdEc] = std::from_chars(sensorIdChar.data(), 
        sensorIdChar.data() + sensorIdChar.size(), sensorId);

    int sensorValue{};
    auto [valuePtr, valueEc] =  std::from_chars(valueChar.data(), 
        valueChar.data() + valueChar.size(), sensorValue);

    if (sensorIdEc != std::errc{} ||
        sensorIdPtr != sensorIdChar.data() + sensorIdChar.size() ||
        valueEc != std::errc{} ||
        valuePtr != valueChar.data() + valueChar.size()) {
        throw std::invalid_argument{"Expected two integers"};
    }

    if (sensorId < 1 || sensorId > parser::kMaxSensorId) {
        throw std::out_of_range{std::format("ID must be 1..{}", parser::kMaxSensorId)};
    }

    if (sensorValue < 0 || sensorValue > 100) {
        throw std::out_of_range{"Value must be 0..100"};
    }

    return Measurement{static_cast<uint16_t>(sensorId), static_cast<uint8_t>(sensorValue)};
}