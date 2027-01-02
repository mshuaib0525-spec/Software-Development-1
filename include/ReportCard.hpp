#pragma once

#include "Enrollment.hpp"

#include <deque>

namespace okul {

class Karne {
public:
    DersKaydi& enroll(std::shared_ptr<const DersTanimi> course);
    const DersKaydi* find(const std::string& code) const;
    DersKaydi& at(const std::string& code);
    const auto& records() const { return records_; }
    double gano() const;
    bool hasGrades() const;

private:
    // Sona ekleme, mevcut ders kayıtlarına ait referansların geçerliliğini korur.
    std::deque<DersKaydi> records_;
};

} // namespace okul
