#include "Assessment.hpp"
#include "InvalidGrade.hpp"
#include "WeightError.hpp"

#include <cmath>
#include <utility>

namespace okul {

Degerlendirme::Degerlendirme(std::string ad, double agirlik)
    : ad_(std::move(ad)), agirlik_(agirlik) {
    if (ad_.find_first_not_of(" \t\r\n\f\v") == std::string::npos) {
        throw GecersizNot("Değerlendirme adı boş olamaz.");
    }
    if (!std::isfinite(agirlik) || agirlik <= 0 || agirlik > 100) {
        throw AgirlikHatasi("Ağırlık 0'dan büyük ve en fazla 100 olmalıdır.");
    }
}

double Degerlendirme::checkedScore(double score) {
    if (!std::isfinite(score) || score < 0 || score > 100) {
        throw GecersizNot("Puan 0 ile 100 arasında olmalıdır.");
    }
    return score;
}

} // namespace okul
