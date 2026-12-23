#ifndef STATISTICS_HPP
#define STATISTICS_HPP

#include <stdexcept>

namespace analysis {
    class Statistics {
        public:
            void add(int value);
            long long count() const;
            long long sum() const;
            int minimum() const;
            int maximum() const;
            double mean() const;
            void merge(const Statistics& item);
    
        private:
            long long count_ = 0;
            long long sum_ = 0;
            int minimum_ = 100;
            int maximum_ = 0;
    
            void require_data() const {
                if (count_ <= 0) {
                    throw std::logic_error{"No measurements"};
                }
            }
    };
}

#endif