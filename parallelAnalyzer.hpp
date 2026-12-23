#ifndef PARALLELANALYZER_HPP
#define PARALLELANALYZER_HPP

#include <vector>
#include <stdexcept>
#include <format>
#include <cstddef>

#include "analyzer.hpp"
#include "parser.hpp"

namespace analysis {
   static constexpr std::size_t kMaxThreads = 256;
   class ParallelAnalyzer : public Analyzer {
        public:
            explicit ParallelAnalyzer(std::size_t threadCount) : threadCount_{threadCount} {
               if (threadCount == 0 ||threadCount > kMaxThreads) {
                  throw std::invalid_argument{std::format("Thread count has to be between 1..{}", kMaxThreads)};
               }
            }
            std::vector<analysis::Result> analyze(const std::vector<parser::Measurement>& data) const override;

         private:
            std::size_t threadCount_;
   };
}

#endif