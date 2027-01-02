#include "Algorithms.hpp"
#include "Enrollment.hpp"
#include "Exam.hpp"
#include "Grades.hpp"
#include "Heap.hpp"
#include "Homework.hpp"
#include "InvalidGrade.hpp"
#include "List.hpp"
#include "MissingStudent.hpp"
#include "Probe.hpp"
#include "Project.hpp"
#include "ReportCard.hpp"
#include "Reports.hpp"
#include "Storage.hpp"
#include "Student.hpp"
#include "SurnameKey.hpp"
#include "Tree.hpp"
#include "WeightError.hpp"

#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

namespace {

using namespace okul;

// Release dâhil tüm derleme kiplerinde kontrolleri etkin tut.
template<class A, class B>
void check(const char* id, const A& actual, const B& expected) {
    std::cout << id << " | " << expected << " | " << actual << '\n';
    if (actual != expected) {
        throw std::runtime_error(std::string("Failed check ") + id);
    }
}

template<class Error, class Action>
bool raises(Action action) {
    try {
        action();
    } catch (const Error&) {
        return true;
    }
    return false;
}

void testStudents() {
    const Ogrenci leading("012345678", "Ada", "Ak");
    check("U01", leading.gecerliMi() && leading.no() == "012345678"
          && leading.ad() == "Ada" && leading.soyad() == "Ak", true);
    const Ogrenci bad("12", "", "Yılmaz");
    check("U02", bad.gecerliMi() || !bad.soyad().empty(), false);
    check("U03", Ogrenci("1234a6789", "Ada", "Ak").gecerliMi(), false);
    check("U04", Ogrenci("1234567890", "Ada", "Ak").gecerliMi(), false);
    check("U05", Ogrenci("123456789", " \t", "Ak").gecerliMi(), false);

    const Ogrenci ayse("202612345", "Ayşe", "Yılmaz");
    std::ostringstream out;
    out << ayse;
    check("U06", out.str(), "Ayşe Yılmaz (202612345)");
    const Ogrenci same("202612345", "Ali", "Can");
    check("U07", ayse == same && (ayse <=> same) == 0, true);
    check("U08", leading < ayse && ayse > leading && leading != ayse, true);
}

static_assert(std::is_abstract_v<Degerlendirme>);
static_assert(!std::is_copy_constructible_v<DersKaydi>);
static_assert(std::is_nothrow_move_constructible_v<DersKaydi>);
static_assert(std::has_virtual_destructor_v<Degerlendirme>);

void testScores() {
    const Sinav exam("Ara Sınav", 40, 78);
    const Degerlendirme& base = exam;
    check("U09", base.puan() == 78 && base.tur() == "Sınav"
          && base.agirlik() == 40 && base.ad() == "Ara Sınav", true);
    check("U10", raises<GecersizNot>([] { Sinav("X", 50, -1); })
          && raises<GecersizNot>([] { Sinav("X", 50, 101); })
          && raises<GecersizNot>([] { Sinav("X", 50, std::numeric_limits<double>::quiet_NaN()); }), true);
    check("U11", Sinav("A", 100, 100).puan() - Sinav("B", 100, 0).puan(), 100);
    const Odev hw("Lab", 20, 90, 1);
    check("U12", hw.puan(), 80);
    check("U13", Odev("Lab", 20, 9, 2).puan(), 0);
    check("U14", raises<GecersizNot>([] { Odev("Lab", 20, 9, -1); }), true);
    check("U15", Proje("P", 40, 85, 90).puan(), 88);
    check("U16", raises<GecersizNot>([] { Proje("P", 40, 105, 10); })
          && raises<GecersizNot>([] { Proje("P", 40, 10, -1); }), true);
}

auto course(const std::string& code, int credits) {
    return std::make_shared<const DersTanimi>(DersTanimi{code, "Course", credits});
}

void testEnrollment() {
    auto shared = course("BILB2001", 5);
    DersKaydi record(shared);
    record += std::make_unique<Sinav>("Ara Sınav", 40, 78);
    record += std::make_unique<Odev>("Lab Ödevleri", 20, 90, 1);
    record += std::make_unique<Proje>("Dönem Projesi", 40, 85, 90);
    // 31.2 + 16.0 + 35.2 = 82.4
    check("U17", std::abs(record.ortalama() - 82.4) < 1e-10 && record.complete(), true);

    int calls = 0;
    int destructions = 0;
    {
        DersKaydi scoped(shared);
        scoped += std::make_unique<Probe>(calls, destructions);
        scoped += std::make_unique<Probe>(calls, destructions);
        check("U19", scoped.ortalama() == 70 && calls == 2, true);
    }
    check("U18", destructions, 2);
    check("U20", record.course().kod == "BILB2001" && record.course().kredi == 5, true);
    check("U21", raises<NotDefteriHatasi>([] { DersKaydi bad(course("A", 0)); })
          && raises<NotDefteriHatasi>([] { DersKaydi bad(nullptr); }), true);
    DersKaydi other(shared);
    check("U22", &record.course() == &other.course() && other.assessments().empty(), true);
    auto item = std::make_unique<Sinav>("X", 40, 50);
    auto& added = (other += std::move(item));
    check("U23", &added == &other && !item && other.assessments().size() == 1
          && raises<GecersizNot>([&] { other += nullptr; }), true);
    check("U24", raises<AgirlikHatasi>([] { Sinav("X", 0, 10); })
          && raises<AgirlikHatasi>([] { Sinav("X", 101, 10); })
          && raises<AgirlikHatasi>([&] { other += std::make_unique<Sinav>("Y", 61, 10); }), true);
    check("U25", !other.complete() && other.totalWeight() == 40 && other.ortalama() == 20, true);
    other += std::make_unique<Sinav>("Y", 33.3, 80);
    other += std::make_unique<Sinav>("Z", 26.7, 80);
    check("U26", other.complete(), true);
}

void testGrades() {
    std::string letters;
    std::string below;
    for (int cutoff : {90, 85, 80, 75, 70, 65, 60, 50}) {
        letters += harfNotu(cutoff);
        below += harfNotu(cutoff - 0.01);
    }
    check("U27", letters, "AABABBCBCCDCDDFD");
    check("U28", below, "BABBCBCCDCDDFDFF");
    check("U29", harfNotu(89.99999999) + harfNotu(89.994), "AABA");
    check("U30", harfNotu(82.4) + harfNotu(49.9) + harfNotu(0) + harfNotu(100), "BBFFFFAA");
    Karne card;
    check("U31", !card.hasGrades() && card.gano() == 0, true);
    auto& first = card.enroll(course("A", 5));
    first += std::make_unique<Sinav>("Score", 100, 82.4);
    check("U32", card.gano(), 3.0);
    auto& second = card.enroll(course("B", 3));
    second += std::make_unique<Sinav>("Score", 100, 95);
    check("U33", card.gano(), 3.375); // (5 * 3 + 3 * 4) / 8
    card.enroll(course("C", 6)) += std::make_unique<Sinav>("Half", 50, 35);
    check("U34", card.gano() == 3.375 && &first == card.find("A"), true);
}

std::string numbers(const Liste<Ogrenci>& ogrenciler) {
    std::string result;
    for (const auto& o : ogrenciler) {
        result += o.no();
    }
    return result;
}

void testList() {
    static_assert(!std::is_copy_constructible_v<Liste<int>>);
    static_assert(std::is_same_v<decltype(*std::declval<const Liste<int>&>().begin()), const int&>);
    Liste<Ogrenci> students;
    check("U35", numbers(students).empty() && !(students.begin() != students.end()), true);
    students.ekleSona(Ogrenci("202612345", "Ayşe", "Yılmaz"));
    check("U36", numbers(students), "202612345");
    students.ekleSona(Ogrenci("012345678", "Ada", "Ak"));
    check("U37", numbers(students), "202612345012345678");

    Liste<int> a;
    a.ekleSona(4);
    *a.begin() = 7;
    Liste<int> b(std::move(a));
    a.ekleSona(2);
    Liste<int> c;
    c.ekleSona(3);
    c = std::move(b);
    b.ekleSona(9);
    c.ekleSona(8);
    check("U38", *a.begin() == 2 && *b.begin() == 9 && *c.begin() == 7
          && *++c.begin() == 8, true);

    Liste<int> large;
    for (int i = 0; i < 100000; ++i) {
        large.ekleSona(i);
    }
    long long sum = 0;
    for (int n : large) {
        sum += n;
    }
    check("U39", sum, 4999950000LL);
}

void testBook() {
    NotDefteri book;
    book.ogrenciEkle(Ogrenci("012345678", "Ada", "Ak"));
    check("U40", raises<NotDefteriHatasi>([&] { book.ogrenciEkle(Ogrenci("12", "", "")); })
          && raises<NotDefteriHatasi>([&] { book.ogrenciEkle(Ogrenci("012345678", "B", "C")); })
          && numbers(book.students()) == "012345678", true);
    auto item = book.dersEkle("A", "Test", 1);
    book.derseKaydet("012345678", item);
    check("U41", raises<NotDefteriHatasi>([&] { book.derseKaydet("012345678", item); })
          && raises<NotDefteriHatasi>([&] { book.dersEkle("A", "Other", 2); })
          && raises<NotDefteriHatasi>([&] { book.derseKaydet("012345678", course("A", 1)); }), true);
    const auto pending = courseSummary(book, "A");
    check("U42", pending.count == 0 && pending.pending == 1, true);
    book.ornekVeriEkle();
    const auto summary = courseSummary(book, "BILB2001");
    check("U43", summary.count == 3 && summary.highest == 94 && summary.lowest == 48
          && std::abs(summary.mean - 74.8) < 1e-10, true);
    check("U44", book.card("202612345").gano() == 3 && book.card("202612346").gano() == 3.25
          && &book.record("202612345", "BILB2001").course()
             == &book.record("202612346", "BILB2001").course(), true);
    check("U45", raises<NotDefteriHatasi>([&] { book.ornekVeriEkle(); })
          && book.courses().size() == 3 && book.card("202612345").records().size() == 1, true);
}

void testExtras() {
    NotDefteri book;
    book.ornekVeriEkle();
    const auto best = honours(book, 2);
    check("U46", best.size() == 2 && best[0].second == "202612346" && best[1].first == 3.0, true);
    Obek<int> heap;
    for (int i : {1, 9, 5, 7, 4, 9}) {
        heap.push(i);
    }
    std::string order;
    while (!heap.empty()) {
        order += std::to_string(heap.pop());
    }
    check("U47", order == "997541" && honours(book, 0).empty() && honours(book, 10).size() == 3
          && raises<std::out_of_range>([&] { heap.pop(); }), true);

    const auto roster = alphabetical(book, "BILB2001");
    check("U48", roster == std::vector<std::string>{"202612346", "202612347", "202612345"}, true);
    const SurnameKey a(Ogrenci("100000001", "Ada", "Can"));
    const SurnameKey b(Ogrenci("100000002", "Ada", "çelik"));
    const SurnameKey c(Ogrenci("100000003", "Ada", "ÇELİK"));
    const SurnameKey d(Ogrenci("100000004", "Ada", "Deniz"));
    check("U49", a < b && b < c && c < d, true);

    const auto* original = &book.student("202612345");
    for (int n = 100000000; n < 100001000; ++n) {
        book.ogrenciEkle(Ogrenci(std::to_string(n), "A", "B"));
    }
    check("U50", &book.student("202612345") == original
          && raises<OgrenciBulunamadi>([&] { book.student("000000000"); }), true);
    const auto scores = rankedScores(book, "BILB2001");
    check("U51", scores.size() == 3 && scores.front().first == 94 && scores.back().first == 48
          && failures(scores).size() == 1 && failing(59.99) && !failing(60), true);
    const auto hist = histogram(scores);
    check("U52", hist.size() == 9 && hist[0].second == 1 && hist[2].second == 1
          && hist[7].second == 0 && hist[8].second == 1, true);
}

void testStorage() {
    NotDefteri book;
    book.ornekVeriEkle();
    book.ogrenciEkle(Ogrenci("001234567", "A \"B\"", "C\\D"));
    book.derseKaydet("001234567", book.course("MATH1001"));
    std::ostringstream saved;
    writeBook(saved, book);
    std::istringstream input(saved.str());
    auto restored = readBook(input);
    std::ostringstream copy;
    writeBook(copy, restored);
    check("U53", saved.str() == copy.str() && restored.card("202612345").gano() == 3.0
          && restored.record("001234567", "MATH1001").assessments().empty()
          && &restored.record("202612345", "BILB2001").course()
             == &restored.record("202612346", "BILB2001").course(), true);
    const auto& items = restored.record("202612345", "BILB2001").assessments();
    const auto& hw = dynamic_cast<const Odev&>(*items.at(1));
    const auto& project = dynamic_cast<const Proje&>(*items.at(2));
    check("U54", hw.rawScore() == 90 && hw.daysLate() == 1 && project.report() == 85
          && project.presentation() == 90 && items.at(0)->tur() == "Sınav", true);

    bool rejected = true;
    for (const auto* text : {"", "NOTDEFTERI 1\n", "NOTDEFTERI 1\nEND\nextra\n",
                             "NOTDEFTERI 1\nCOURSE \"A\" \"B\" 2 xyz\nEND\n",
                             "NOTDEFTERI 1\nSTUDENT 12 \"A\" \"B\"\nEND\n",
                             "NOTDEFTERI 1\nCOURSE \"A\" \"B\" -1\nEND\n",
                             "NOTDEFTERI 1\nSTUDENT 012345678 \"A\"\"B\"\nEND\n",
                             "NOTDEFTERI 1\nCOURSE \"A\" \"Course\" 4\n"
                             "STUDENT 012345678 \"Ada\" \"Ak\"\nENROLL 012345678 \"A\"\n"
                             "Sınav 012345678 \"A\" \"Test\" 100.0.5\nEND\n"}) {
        std::istringstream bad(text);
        rejected = rejected && raises<NotDefteriHatasi>([&] { readBook(bad); });
    }
    check("U55", rejected, true);
}

void testBoundaries() {
    std::vector<double> points;
    for (double score : {90., 85., 80., 75., 70., 65., 60., 50., 0.}) {
        points.push_back(gradePoints(score));
    }
    check("U56", points == std::vector<double>{4, 3.5, 3, 2.5, 2, 1.5, 1, 0.5, 0}, true);
    check("U57", raises<AgirlikHatasi>([] { Sinav("X", -2, 10); })
          && raises<AgirlikHatasi>([] { Sinav("X", std::numeric_limits<double>::infinity(), 1); })
          && raises<GecersizNot>([] { Odev("", 10, 20, 0); })
          && raises<NotDefteriHatasi>([] { course("a b", 1)->validate(); }), true);
    Results ties{{75, "B"}, {75, "A"}, {90, "C"}, {0, "D"}};
    sirala(ties, [](const auto& a, const auto& b) { return a.first > b.first; });
    check("U58", ties[0].second == "C" && ties[1].second == "B" && ties[2].second == "A"
          && failures(ties).front().second == "D", true);
    NotDefteri empty;
    auto single = empty.dersEkle("A", "Course", 2);
    check("U59", rankedScores(empty, "A").empty() && alphabetical(empty, "A").empty()
          && honours(empty, 5).empty() && courseSummary(empty, "A").count == 0, true);
    empty.ogrenciEkle(Ogrenci("123456789", "Ada", "Ak"));
    empty.derseKaydet("123456789", single) += std::make_unique<Sinav>("Exam", 100, 0);
    const auto one = courseSummary(empty, "A");
    check("U60", one.count == 1 && one.highest == 0 && one.lowest == 0 && one.mean == 0
          && empty.card("123456789").hasGrades() && honours(empty, 2).size() == 1, true);
}

} // namespace

int main() {
    try {
        testStudents();
        testScores();
        testEnrollment();
        testGrades();
        testList();
        testBook();
        testExtras();
        testStorage();
        testBoundaries();
        std::cout << "Tüm testler geçti\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
