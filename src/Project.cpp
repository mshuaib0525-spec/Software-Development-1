#include "Project.hpp"

#include <utility>

namespace okul {

Proje::Proje(std::string ad, double agirlik, double report, double presentation)
    : Degerlendirme(std::move(ad), agirlik),
      report_(checkedScore(report)), presentation_(checkedScore(presentation)) {}

double Proje::puan() const { return 0.4 * report_ + 0.6 * presentation_; }
std::string Proje::tur() const { return "Proje"; }

} // namespace okul
