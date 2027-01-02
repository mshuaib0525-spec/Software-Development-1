#pragma once

#include "GradeBookError.hpp"
#include <string>

namespace okul {

class GecersizNot : public NotDefteriHatasi {
public:
    explicit GecersizNot(const std::string& message);
};

} // namespace okul
