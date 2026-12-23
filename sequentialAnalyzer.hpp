#ifndef SEQUENTIALANALYZER_HPP
#define SEQUENTIALANALYZER_HPP

#include <vector>

#include "analyzer.hpp"
#include "parser.hpp"

namespace analysis {
   class SequentialAnalyzer : public Analyzer {
        public:
            std::vector<analysis::Result> analyze(const std::vector<parser::Measurement>& data) const override;
   };
}

#endif