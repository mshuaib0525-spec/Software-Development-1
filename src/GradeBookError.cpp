#include "GradeBookError.hpp"

namespace okul {

NotDefteriHatasi::NotDefteriHatasi(const std::string& message)
    : std::runtime_error(message) {}

} // namespace okul
