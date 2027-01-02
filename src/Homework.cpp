#include "Homework.hpp"
#include "InvalidGrade.hpp"

#include <algorithm>
#include <utility>

namespace okul {

Odev::Odev(std::string ad, double agirlik, double ham, int gecikmeGun)
    : Degerlendirme(std::move(ad), agirlik),
      ham_(checkedScore(ham)), gecikmeGun_(gecikmeGun) {
    if (gecikmeGun < 0) {
        throw GecersizNot("Gecikme günü negatif olamaz.");
    }
}

double Odev::puan() const {
    return std::max(0.0, ham_ - 10.0 * gecikmeGun_);
}

std::string Odev::tur() const { return "Ödev"; }

} // namespace okul
