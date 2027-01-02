#pragma once

#include "Assessment.hpp"

namespace okul {

class Sinav final : public Degerlendirme {
public:
    Sinav(std::string ad, double agirlik, double ham);
    double puan() const override;
    std::string tur() const override;

private:
    double ham_;
};

} // namespace okul
