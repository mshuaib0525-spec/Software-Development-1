#include "Storage.hpp"
#include "Exam.hpp"
#include "GradeBookError.hpp"
#include "Homework.hpp"
#include "Project.hpp"

#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <utility>

namespace okul {
namespace {
namespace fs = std::filesystem;

std::string field(const std::string& text) {
    if (text.find_first_of("\r\n") != std::string::npos) {
        throw NotDefteriHatasi("Metin alanı birden fazla satır içeremez.");
    }
    std::ostringstream out;
    out << std::quoted(text);
    return out.str();
}

void writeItem(std::ostream& out, const std::string& no, const std::string& code,
               const Degerlendirme& item) {
    // Yalnızca son puanlardan alt tür yeniden oluşturulamayacağı için ham girdileri sakla.
    out << item.tur() << ' ' << no << ' ' << field(code) << ' '
        << field(item.ad()) << ' ' << item.agirlik() << ' ';
    if (const auto* hw = dynamic_cast<const Odev*>(&item)) {
        out << hw->rawScore() << ' ' << hw->daysLate();
    } else if (const auto* project = dynamic_cast<const Proje*>(&item)) {
        out << project->report() << ' ' << project->presentation();
    } else if (dynamic_cast<const Sinav*>(&item)) {
        out << item.puan();
    } else {
        throw NotDefteriHatasi("Bilinmeyen değerlendirme türü.");
    }
    out << '\n';
}

// Aksi hâlde biçimlendirilmiş okuma, "100.0.5" girdisini iki geçerli sayıya ayırabilir.
void checkSeparator(std::istream& line) {
    const int next = line.peek();
    if (next != std::char_traits<char>::eof() && next != ' ' && next != '\t') {
        throw NotDefteriHatasi("Alan ayırıcı eksik.");
    }
}

template<class T>
T readValue(std::istream& line) {
    T value{};
    if (!(line >> value)) {
        throw NotDefteriHatasi("Eksik veya geçersiz alan.");
    }
    checkSeparator(line);
    return value;
}

std::string readField(std::istream& line) {
    line >> std::ws;
    std::string value;
    if (line.peek() != '"' || !(line >> std::quoted(value))) {
        throw NotDefteriHatasi("Geçersiz metin alanı.");
    }
    checkSeparator(line);
    return value;
}

void readRow(std::istream& line, NotDefteri& book) {
    const auto tag = readValue<std::string>(line);
    if (tag == "COURSE") {
        const auto code = readField(line);
        const auto name = readField(line);
        book.dersEkle(code, name, readValue<int>(line));
        return;
    }

    const auto no = readValue<std::string>(line);
    if (tag == "STUDENT") {
        const auto name = readField(line);
        const auto surname = readField(line);
        book.ogrenciEkle(Ogrenci(no, name, surname));
        return;
    }
    const auto code = readField(line);
    if (tag == "ENROLL") {
        book.derseKaydet(no, book.course(code));
        return;
    }

    auto& record = book.record(no, code);
    const auto name = readField(line);
    const double weight = readValue<double>(line);
    const double score = readValue<double>(line);
    if (tag == "Sınav") {
        record += std::make_unique<Sinav>(name, weight, score);
    } else if (tag == "Ödev") {
        record += std::make_unique<Odev>(name, weight, score, readValue<int>(line));
    } else if (tag == "Proje") {
        record += std::make_unique<Proje>(name, weight, score, readValue<double>(line));
    } else {
        throw NotDefteriHatasi("Bilinmeyen satır türü.");
    }
}

bool nextLine(std::istream& in, std::string& text) {
    if (!std::getline(in, text)) {
        return false;
    }
    if (!text.empty() && text.back() == '\r') {
        text.pop_back();
    }
    return true;
}

} // namespace

void writeBook(std::ostream& out, const NotDefteri& book) {
    out << "NOTDEFTERI 1\n" << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (const auto& course : book.courses()) {
        out << "COURSE " << field(course->kod) << ' ' << field(course->ad)
            << ' ' << course->kredi << '\n';
    }
    for (const auto& student : book.students()) {
        const auto& no = student.no();
        out << "STUDENT " << no << ' ' << field(student.ad()) << ' ' << field(student.soyad()) << '\n';
        for (const auto& record : book.card(no).records()) {
            const auto& code = record.course().kod;
            out << "ENROLL " << no << ' ' << field(code) << '\n';
            for (const auto& item : record.assessments()) {
                writeItem(out, no, code, *item);
            }
        }
    }
    out << "END\n";
    if (!out) {
        throw NotDefteriHatasi("Dosya yazılamadı.");
    }
}

NotDefteri readBook(std::istream& in) {
    NotDefteri book;
    std::string row;
    if (!nextLine(in, row) || row != "NOTDEFTERI 1") {
        throw NotDefteriHatasi("Geçersiz dosya başlığı.");
    }
    std::size_t number = 1;
    while (nextLine(in, row)) {
        ++number;
        if (row == "END") {
            if (nextLine(in, row) || !in.eof() || in.bad()) {
                throw NotDefteriHatasi("Dosya sonu geçersiz.");
            }
            return book;
        }
        std::istringstream line(row);
        try {
            readRow(line, book);
            std::string extra;
            if (line >> extra) {
                throw NotDefteriHatasi("Fazladan alan.");
            }
        } catch (const NotDefteriHatasi& error) {
            throw NotDefteriHatasi("Satır " + std::to_string(number) + ": " + error.what());
        }
    }
    throw NotDefteriHatasi("Dosya sonu eksik.");
}

NotDefteri loadBook(const fs::path& path) {
    if (!fs::exists(path)) {
        return {};
    }
    std::ifstream in(path);
    if (!in) {
        throw NotDefteriHatasi("Dosya açılamadı.");
    }
    return readBook(in);
}

void saveBook(const fs::path& path, const NotDefteri& book) {
    // Asıl dosyayı asla kesme. Aynı sürücüde ayrı bir geçici dizin ayır.
    auto staging = path;
    staging += ".tmp";
    const auto temp = staging / "data";
    if (!fs::create_directory(staging)) {
        throw NotDefteriHatasi("Geçici klasör zaten var.");
    }
    std::error_code ignored;
    try {
        std::ofstream out(temp);
        writeBook(out, book);
        out.close();
        if (!out) {
            throw NotDefteriHatasi("Dosya kapatılamadı.");
        }
        fs::rename(temp, path);
    } catch (...) {
        fs::remove(temp, ignored);
        fs::remove(staging, ignored);
        throw;
    }
    fs::remove(staging, ignored);
}

} // namespace okul
