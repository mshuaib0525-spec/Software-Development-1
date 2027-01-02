#pragma once

#include "List.hpp"
#include "ReportCard.hpp"
#include "Student.hpp"

#include <unordered_map>
#include <utility>
#include <vector>

namespace okul {

class NotDefteri {
public:
    void ogrenciEkle(Ogrenci student);
    std::shared_ptr<const DersTanimi> dersEkle(std::string code, std::string name, int credits);
    DersKaydi& derseKaydet(const std::string& no, std::shared_ptr<const DersTanimi> course);
    void ornekVeriEkle();

    const Ogrenci& student(const std::string& no) const;
    std::shared_ptr<const DersTanimi> course(const std::string& code) const;
    const Karne& card(const std::string& no) const;
    DersKaydi& record(const std::string& no, const std::string& code);
    const Liste<Ogrenci>& students() const { return ogrenciler_; }
    const auto& courses() const { return courses_; }

private:
    Karne& editableCard(const std::string& no);
    bool hasCourse(const std::string& code) const;

    Liste<Ogrenci> ogrenciler_;
    std::vector<std::shared_ptr<const DersTanimi>> courses_;
    // Listeye yalnızca sondan düğüm eklendiği için öğrenci adresleri değişmez.
    using Entry = std::pair<const Ogrenci*, Karne>;
    std::unordered_map<std::string, Entry> index_;
};

} // namespace okul
