#include "Course.hpp"
#include "GradeBookError.hpp"

namespace okul {

void DersTanimi::validate() const {
    if (kod.empty() || kod.find_first_of(" \t\r\n\f\v") != std::string::npos
        || ad.find_first_not_of(" \t\r\n\f\v") == std::string::npos || kredi <= 0) {
        throw NotDefteriHatasi("Ders kodu, ders adı ve pozitif kredi gereklidir.");
    }
}

} // namespace okul
