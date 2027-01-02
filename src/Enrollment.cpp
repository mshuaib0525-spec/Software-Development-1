#include "Enrollment.hpp"
#include "InvalidGrade.hpp"
#include "WeightError.hpp"

#include <cmath>
#include <utility>

namespace okul {
namespace {
constexpr double tolerance = 1e-9;
}

DersKaydi::DersKaydi(std::shared_ptr<const DersTanimi> ders)
    : ders_(std::move(ders)) {
    if (!ders_) {
        throw NotDefteriHatasi("Ders tanımı bulunamadı.");
    }
    ders_->validate();
}

DersKaydi& DersKaydi::operator+=(std::unique_ptr<Degerlendirme> d) {
    if (!d) {
        throw GecersizNot("Değerlendirme boş olamaz.");
    }
    const double next = weight_ + d->agirlik();
    if (complete() || next > 100.0 + tolerance) {
        throw AgirlikHatasi("Uyarı: Ağırlık toplamı %100'ü aşamaz.");
    }
    bilesenler_.push_back(std::move(d));
    weight_ = next;
    return *this;
}

double DersKaydi::ortalama() const {
    double total = 0;
    for (const auto& d : bilesenler_) {
        total += d->puan() * d->agirlik() / 100.0;
    }
    return total;
}

bool DersKaydi::complete() const {
    return std::abs(weight_ - 100.0) <= tolerance;
}

} // namespace okul
