#pragma once

#include "GradeBookError.hpp"
#include <string>

namespace okul {

class AgirlikHatasi : public NotDefteriHatasi {
public:
    explicit AgirlikHatasi(const std::string& message);
};

} // namespace okul
