#ifndef ANALYZER_HPP
#define ANALYZER_HPP

#include <vector>

#include "statistics.hpp"
#include "parser.hpp"

namespace analysis { 
    struct Result
    {
        int id;
        analysis::Statistics statistic;
    };

   class Analyzer {
        public:
            virtual ~Analyzer() = default;

            virtual std::vector<analysis::Result> analyze(const std::vector<parser::Measurement>& data) const = 0;
   };
}

#endif
