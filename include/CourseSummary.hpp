#pragma once

#include <cstddef>

namespace okul {

struct CourseSummary {
    std::size_t count = 0;
    std::size_t pending = 0;
    double mean = 0;
    double highest = 0;
    double lowest = 0;

    void add(double value);
};

} // namespace okul
