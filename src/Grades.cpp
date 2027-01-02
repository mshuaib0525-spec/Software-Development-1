#include "Grades.hpp"
#include "InvalidGrade.hpp"

#include <array>
#include <cmath>

namespace okul {

double roundedScore(double score) {
    return std::round(score * 100) / 100;
}

namespace {

// Sekiz eşiğin hiçbiri karşılanmazsa son kayıt kullanılır.
constexpr std::array cutoffs{90, 85, 80, 75, 70, 65, 60, 50};
constexpr std::array letters{"AA", "BA", "BB", "CB", "CC", "DC", "DD", "FD", "FF"};
constexpr std::array points{4.0, 3.5, 3.0, 2.5, 2.0, 1.5, 1.0, 0.5, 0.0};

std::size_t gradeIndex(double average) {
    const double rounded = roundedScore(average);
    if (!std::isfinite(rounded) || rounded < 0 || rounded > 100) {
        throw GecersizNot("Ortalama 0 ile 100 arasında olmalıdır.");
    }
    for (std::size_t i = 0; i < cutoffs.size(); ++i) {
        if (rounded >= cutoffs[i]) {
            return i;
        }
    }
    return cutoffs.size();
}

} // namespace

std::string harfNotu(double ortalama) { return letters[gradeIndex(ortalama)]; }
double gradePoints(double average) { return points[gradeIndex(average)]; }
bool failing(double average) { return gradePoints(average) < 1.0; }

} // namespace okul
