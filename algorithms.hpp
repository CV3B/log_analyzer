#ifndef ALGORITHMS_HPP
#define ALGORITHMS_HPP

#include <algorithm>
#include <cstddef>
#include <iterator>

namespace algorithms { 
    template <typename Collection, typename Predicate>
    std::size_t count_if_in(const Collection& collection, Predicate predicate) {
        return static_cast<std::size_t>(std::count_if(std::begin(collection), std::end(collection), predicate));
    }
}

#endif
