#include "GradeBook.hpp"
#include "Exam.hpp"
#include "Homework.hpp"
#include "MissingStudent.hpp"
#include "Project.hpp"

#include <algorithm>

namespace okul {

void NotDefteri::ogrenciEkle(Ogrenci student) {
    if (!student.gecerliMi()) {
        throw NotDefteriHatasi("Öğrenci numarası 9 rakam olmalı ve ad boş olmamalıdır.");
    }
    auto [entry, inserted] = index_.try_emplace(student.no());
    if (!inserted) {
        throw NotDefteriHatasi("Öğrenci numarası zaten kayıtlı.");
    }
    try {
        entry->second.first = &ogrenciler_.ekleSona(std::move(student));
    } catch (...) {
        index_.erase(entry); // Bellek ayrılamazsa dizin ile kayıtları tutarlı tut.
        throw;
    }
}

const Ogrenci& NotDefteri::student(const std::string& no) const {
    const auto it = index_.find(no);
    if (it == index_.end()) {
        throw OgrenciBulunamadi("Öğrenci bulunamadı: " + no);
    }
    return *it->second.first;
}

const Karne& NotDefteri::card(const std::string& no) const {
    return index_.at(student(no).no()).second;
}

Karne& NotDefteri::editableCard(const std::string& no) {
    return index_.at(student(no).no()).second;
}

bool NotDefteri::hasCourse(const std::string& code) const {
    return std::any_of(courses_.begin(), courses_.end(),
                       [&](const auto& item) { return item->kod == code; });
}

std::shared_ptr<const DersTanimi> NotDefteri::course(const std::string& code) const {
    for (const auto& item : courses_) {
        if (item->kod == code) {
            return item;
        }
    }
    throw NotDefteriHatasi("Ders bulunamadı: " + code);
}

std::shared_ptr<const DersTanimi> NotDefteri::dersEkle(std::string code, std::string name,
                                                      int credits) {
    if (hasCourse(code)) {
        throw NotDefteriHatasi("Ders kodu zaten kayıtlı.");
    }
    auto item = std::make_shared<const DersTanimi>(
        DersTanimi{std::move(code), std::move(name), credits});
    item->validate();
    courses_.push_back(item);
    return item;
}

DersKaydi& NotDefteri::derseKaydet(const std::string& no,
                                  std::shared_ptr<const DersTanimi> item) {
    if (!item || course(item->kod) != item) {
        throw NotDefteriHatasi("Ders tanımı bu not defterine ait değil.");
    }
    return editableCard(no).enroll(std::move(item));
}

DersKaydi& NotDefteri::record(const std::string& no, const std::string& code) {
    return editableCard(no).at(code);
}

void NotDefteri::ornekVeriEkle() {
    // Kullanıcının kayıtlarında değişiklik yapmadan önce anahtar çakışmalarını reddet.
    if (hasCourse("BILB2001") || hasCourse("MATH1001")
        || index_.contains("202612345") || index_.contains("202612346")
        || index_.contains("202612347")) {
        throw NotDefteriHatasi("Örnek veriyle çakışan kayıtlar var.");
    }

    auto yg = dersEkle("BILB2001", "Yazılım Geliştirme I", 5);
    auto math = dersEkle("MATH1001", "Matematik I", 3);
    ogrenciEkle(Ogrenci("202612345", "Ayşe", "Yılmaz"));
    ogrenciEkle(Ogrenci("202612346", "Ali", "Aksoy"));
    ogrenciEkle(Ogrenci("202612347", "Elif", "Çelik"));

    DersKaydi& k = derseKaydet("202612345", yg);
    k += std::make_unique<Sinav>("Ara Sınav", 40, 78);
    k += std::make_unique<Odev>("Lab Ödevleri", 20, 90, 1);
    k += std::make_unique<Proje>("Dönem Projesi", 40, 85, 90);
    derseKaydet("202612346", yg) += std::make_unique<Sinav>("Final", 100, 94);
    derseKaydet("202612346", math) += std::make_unique<Sinav>("Final", 100, 74);
    derseKaydet("202612347", yg) += std::make_unique<Sinav>("Final", 100, 48);
}

} // namespace okul
