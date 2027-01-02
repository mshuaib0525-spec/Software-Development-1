#include "Exam.hpp"
#include "GradeBookError.hpp"
#include "Grades.hpp"
#include "Homework.hpp"
#include "Project.hpp"
#include "Reports.hpp"
#include "Storage.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {
using namespace okul;

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string text;
    if (!std::getline(std::cin, text)) {
        throw std::ios_base::failure("Giriş sona erdi.");
    }
    const auto start = text.find_first_not_of(" \t\r");
    if (start == std::string::npos) {
        return {};
    }
    return text.substr(start, text.find_last_not_of(" \t\r") - start + 1);
}

template<typename T>
T readNumber(std::string prompt) {
    for (;;) {
        // Satırın tamamını ayrıştırmak, hataları cin akışından yalıtır ve "7xyz" girdisini reddeder.
        std::istringstream line(readLine(prompt));
        T value{};
        char extra;
        if ((line >> value) && !(line >> extra)) {
            return value;
        }
        prompt = "Lütfen bir sayı girin: ";
    }
}

int menuSecimiOku() { return readNumber<int>("Seçiminiz: "); }

std::unique_ptr<Degerlendirme> readAssessment() {
    const int type = readNumber<int>("1) Sınav  2) Ödev  3) Proje: ");
    if (type < 1 || type > 3) {
        throw NotDefteriHatasi("Geçersiz değerlendirme türü.");
    }
    const auto name = readLine("Değerlendirme adı: ");
    const double weight = readNumber<double>("Ağırlık (%): ");
    if (type == 3) {
        const double report = readNumber<double>("Rapor puanı: ");
        const double talk = readNumber<double>("Sunum puanı: ");
        return std::make_unique<Proje>(name, weight, report, talk);
    }
    const double score = readNumber<double>("Ham puan: ");
    if (type == 2) {
        const int days = readNumber<int>("Gecikme günü: ");
        return std::make_unique<Odev>(name, weight, score, days);
    }
    return std::make_unique<Sinav>(name, weight, score);
}

// Türkçe harfler konsolda tek sütun kaplar, ancak UTF-8’de iki bayt yer tutabilir.
std::string column(std::string text, std::size_t width) {
    const auto characters = static_cast<std::size_t>(
        std::count_if(text.begin(), text.end(), [](unsigned char c) { return (c & 0xc0) != 0x80; }));
    text.append(characters < width ? width - characters : 1, ' ');
    return text;
}

std::string decimal(double value, bool gpa = false) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << (gpa ? value : roundedScore(value));
    auto text = out.str();
    // İkinci basamak sonucu değiştirmedikçe örnekteki tek ondalık basamağı kullan.
    if (!gpa && text.back() == '0') {
        text.pop_back();
    }
    return text;
}

std::string compact(double value) {
    std::ostringstream out;
    out << std::setprecision(12) << value;
    return out.str();
}

void warnIfIncomplete(const DersKaydi& record) {
    if (!record.complete()) {
        std::cout << "Uyarı: Ağırlık toplamı %" << compact(record.totalWeight())
                  << " (%100 olmalı).\n";
    }
}

void printCard(const NotDefteri& book, const std::string& no) {
    const auto& student = book.student(no);
    const auto& card = book.card(no);
    std::cout << "--- Karne: " << student << " ---\n";
    for (const auto& record : card.records()) {
        const auto& course = record.course();
        std::cout << course.kod << ' ' << course.ad << " (" << course.kredi << " kredi)\n";
        for (const auto& item : record.assessments()) {
            std::cout << "  " << column(item->tur(), 7) << column(item->ad(), 17)
                      << column("%" + compact(item->agirlik()), 6) << decimal(item->puan());
            if (const auto* hw = dynamic_cast<const Odev*>(item.get())) {
                std::cout << "  (ham " << compact(hw->rawScore()) << ", "
                          << hw->daysLate() << " gün gecikme)";
            }
            std::cout << '\n';
        }
        warnIfIncomplete(record);
        if (record.complete()) {
            const double average = record.ortalama();
            std::cout << "  Ortalama: " << decimal(average)
                      << "   Harf: " << harfNotu(average) << '\n';
        }
    }
    std::cout << "GANO: " << (card.hasGrades() ? decimal(card.gano(), true) : "-") << '\n';
}

void printCourse(const NotDefteri& book, const std::string& code) {
    const auto summary = courseSummary(book, code);
    if (summary.pending > 0) {
        std::cout << "Uyarı: Ağırlık toplamı %100 olmayan kayıt sayısı: " << summary.pending << '\n';
    }
    if (summary.count == 0) {
        std::cout << "Tamamlanmış not yok.\n";
        return;
    }
    std::cout << "Ortalama: " << decimal(summary.mean)
              << "   En yüksek: " << decimal(summary.highest)
              << "   En düşük: " << decimal(summary.lowest) << '\n';
}

void handleChoice(NotDefteri& book, int choice) {
    switch (choice) {
    case 1: {
        const auto no = readLine("Öğrenci no: ");
        const auto name = readLine("Ad: ");
        const auto surname = readLine("Soyad: ");
        book.ogrenciEkle(Ogrenci(no, name, surname));
        break;
    }
    case 2: {
        const auto code = readLine("Ders kodu: ");
        const auto name = readLine("Ders adı: ");
        book.dersEkle(code, name, readNumber<int>("Kredi: "));
        break;
    }
    case 3: {
        const auto no = readLine("Öğrenci no: ");
        const auto code = readLine("Ders kodu: ");
        book.derseKaydet(no, book.course(code));
        break;
    }
    case 4: {
        const auto no = readLine("Öğrenci no: ");
        const auto code = readLine("Ders kodu: ");
        auto& record = book.record(no, code);
        record += readAssessment();
        warnIfIncomplete(record);
        break;
    }
    case 5:
        printCard(book, readLine("Öğrenci no: "));
        break;
    case 6:
        printCourse(book, readLine("Ders kodu: "));
        break;
    case 7:
        book.ornekVeriEkle();
        break;
    default:
        std::cout << "Geçersiz seçim.\n";
    }
}

void printResults(const NotDefteri& book, const Results& entries, bool gpa = false) {
    for (const auto& [score, number] : entries) {
        std::cout << book.student(number) << "  " << decimal(score, gpa) << '\n';
    }
    if (entries.empty()) {
        std::cout << "Kayıt yok.\n";
    }
}

void extraChoice(const NotDefteri& book, int choice) {
    switch (choice) {
    case 8: {
        const auto& ogrenciler = book.students();
        for (const auto& o : ogrenciler) {
            std::cout << o << '\n';
        }
        break;
    }
    case 9: {
        const int limit = readNumber<int>("N: ");
        if (limit < 0) {
            throw NotDefteriHatasi("N negatif olamaz.");
        }
        printResults(book, honours(book, static_cast<std::size_t>(limit)), true);
        break;
    }
    case 10:
        for (const auto& number : alphabetical(book, readLine("Ders kodu: "))) {
            std::cout << book.student(number) << '\n';
        }
        break;
    case 11: {
        const auto code = readLine("Ders kodu: ");
        const auto scores = rankedScores(book, code);
        printCourse(book, code);
        std::cout << "Sıralı liste\n";
        printResults(book, scores);
        std::cout << "Kalanlar\n";
        printResults(book, failures(scores));
        std::cout << "Harf notu histogramı\n";
        for (const auto& [letter, count] : histogram(scores)) {
            std::cout << letter << ": " << count << '\n';
        }
        break;
    }
    default:
        std::cout << "Geçersiz seçim.\n";
    }
}

bool run(NotDefteri& book, bool extras) {
    std::cout << "====== NotDefteri ======\n\n"
              << "1) Öğrenci ekle        2) Ders tanımla       3) Derse kaydet\n"
              << "4) Not gir             5) Karne göster       6) Ders raporu\n"
              << "7) Örnek veri yükle                          0) Çıkış\n";
    if (extras) {
        std::cout << "8) Öğrenciler   9) Onur listesi   10) Alfabetik sınıf   11) Not dağılımı\n";
    }
    for (;;) {
        try {
            const int choice = menuSecimiOku();
            if (choice == 0) {
                return true;
            }
            if (extras && choice >= 8) {
                extraChoice(book, choice);
            } else {
                handleChoice(book, choice);
            }
        } catch (const NotDefteriHatasi& error) {
            std::cout << error.what() << '\n';
        } catch (const std::ios_base::failure&) {
            if (std::cin.eof()) {
                return false;
            }
            throw;
        }
    }
}

} // namespace

int main(int argc, char* argv[]) {
    try {
        bool extras = false;
        std::filesystem::path file;
        for (int i = 1; i < argc; ++i) {
            const std::string option = argv[i];
            if (option == "--extras") {
                extras = true;
            } else if (option == "--file" && file.empty() && i + 1 < argc
                       && argv[i + 1][0] != '\0' && argv[i + 1][0] != '-') {
                file = argv[++i];
            } else {
                std::cerr << "Kullanım: uygulama [--extras] [--file DOSYA]\n";
                return 1;
            }
        }
        auto book = file.empty() ? NotDefteri{} : loadBook(file);
        if (run(book, extras) && !file.empty()) {
            saveBook(file, book);
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
