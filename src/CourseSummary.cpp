#include "CourseSummary.hpp"

#include <algorithm>

namespace okul {

void CourseSummary::add(double value) {
    highest = count == 0 ? value : std::max(highest, value);
    lowest = count == 0 ? value : std::min(lowest, value);
    ++count;
    mean += (value - mean) / static_cast<double>(count);
}

} // namespace okul
