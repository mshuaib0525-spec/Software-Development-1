#pragma once

#include "GradeBookError.hpp"
#include <string>

namespace okul {

class OgrenciBulunamadi : public NotDefteriHatasi {
public:
    explicit OgrenciBulunamadi(const std::string& message);
};

} // namespace okul
