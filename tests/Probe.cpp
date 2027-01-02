#include "Probe.hpp"

namespace okul {

Probe::Probe(int& calls, int& destructions)
    : Degerlendirme("Probe", 50), calls_(calls), destructions_(destructions) {}

Probe::~Probe() { ++destructions_; }

double Probe::puan() const {
    ++calls_;
    return 70;
}

std::string Probe::tur() const { return "Probe"; }

} // namespace okul
