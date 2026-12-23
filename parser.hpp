#ifndef PARSER_HPP
#define PARSER_HPP

#include <string>
#include <cstdint>

namespace parser {
    struct Measurement
    {
        uint16_t sensorId;
        uint8_t value;
    };

    static constexpr int kMaxSensorId = 999;

    Measurement parse_measurement(const std::string& line);
    
}

#endif
