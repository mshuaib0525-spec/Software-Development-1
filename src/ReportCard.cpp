#include "ReportCard.hpp"
#include "GradeBookError.hpp"
#include "Grades.hpp"

#include <algorithm>
#include <utility>

namespace okul {

DersKaydi& Karne::enroll(std::shared_ptr<const DersTanimi> course) {
    if (course && find(course->kod)) {
        throw NotDefteriHatasi("Öğrenci bu derse zaten kayıtlı.");
    }
    return records_.emplace_back(std::move(course));
}

const DersKaydi* Karne::find(const std::string& code) const {
    for (const auto& record : records_) {
        if (record.course().kod == code) {
            return &record;
        }
    }
    return nullptr;
}

DersKaydi& Karne::at(const std::string& code) {
    for (auto& record : records_) {
        if (record.course().kod == code) {
            return record;
        }
    }
    throw NotDefteriHatasi("Öğrenci bu derse kayıtlı değil.");
}

double Karne::gano() const {
    double total = 0;
    double credits = 0;
    for (const auto& record : records_) {
        if (record.complete()) {
            const int weight = record.course().kredi;
            total += gradePoints(record.ortalama()) * weight;
            credits += weight;
        }
    }
    return credits == 0 ? 0 : total / credits;
}

bool Karne::hasGrades() const {
    return std::any_of(records_.begin(), records_.end(),
                       [](const auto& record) { return record.complete(); });
}

} // namespace okul
