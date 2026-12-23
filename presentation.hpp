#ifndef PRESENTATION_HPP
#define PRESENTATION_HPP

#include <string>
#include <vector>

#include "analyzer.hpp"

namespace presentation {
    std::string format_results(const std::vector<analysis::Result>& results);
}

#endif
