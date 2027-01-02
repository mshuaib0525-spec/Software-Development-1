#pragma once

#include "Assessment.hpp"

namespace okul {

class Odev final : public Degerlendirme {
public:
    Odev(std::string ad, double agirlik, double ham, int gecikmeGun);
    double puan() const override;
    std::string tur() const override;
    double rawScore() const { return ham_; }
    int daysLate() const { return gecikmeGun_; }

private:
    double ham_;
    int gecikmeGun_;
};

} // namespace okul
