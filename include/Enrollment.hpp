#pragma once

#include "Assessment.hpp"
#include "Course.hpp"

#include <memory>
#include <vector>

namespace okul {

class DersKaydi {
public:
    explicit DersKaydi(std::shared_ptr<const DersTanimi> ders);
    DersKaydi(DersKaydi&&) noexcept = default;
    DersKaydi& operator=(DersKaydi&&) noexcept = default;
    DersKaydi& operator+=(std::unique_ptr<Degerlendirme> d);
    double ortalama() const;

    const DersTanimi& course() const { return *ders_; }
    const auto& assessments() const { return bilesenler_; }
    double totalWeight() const { return weight_; }
    bool complete() const;

private:
    std::shared_ptr<const DersTanimi> ders_;
    std::vector<std::unique_ptr<Degerlendirme>> bilesenler_;
    double weight_ = 0;
};

} // namespace okul
