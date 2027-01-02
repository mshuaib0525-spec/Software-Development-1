#pragma once

#include "Assessment.hpp"

namespace okul {

class Proje final : public Degerlendirme {
public:
    Proje(std::string ad, double agirlik, double report, double presentation);
    double puan() const override;
    std::string tur() const override;
    double report() const { return report_; }
    double presentation() const { return presentation_; }

private:
    double report_;
    double presentation_;
};

} // namespace okul
