#pragma once

#include "Assessment.hpp"

namespace okul {

// Taban sınıf işaretçisi üzerinden sanal çağrıyı ve yıkımı gözlemle.
class Probe final : public Degerlendirme {
public:
    Probe(int& calls, int& destructions);
    ~Probe() override;
    double puan() const override;
    std::string tur() const override;

private:
    int& calls_;
    int& destructions_;
};

} // namespace okul
