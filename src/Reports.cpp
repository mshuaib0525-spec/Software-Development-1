#include "Reports.hpp"
#include "Algorithms.hpp"
#include "Grades.hpp"
#include "Heap.hpp"
#include "SurnameKey.hpp"
#include "Tree.hpp"

namespace okul {

CourseSummary courseSummary(const NotDefteri& book, const std::string& code) {
    book.course(code);
    CourseSummary result;
    for (const auto& student : book.students()) {
        const auto* record = book.card(student.no()).find(code);
        if (record && record->complete()) {
            result.add(record->ortalama());
        } else if (record) {
            ++result.pending;
        }
    }
    return result;
}

Results honours(const NotDefteri& book, std::size_t limit) {
    Obek<std::pair<double, std::string>> heap;
    for (const auto& student : book.students()) {
        const auto& card = book.card(student.no());
        if (card.hasGrades()) {
            heap.push({card.gano(), student.no()});
        }
    }
    Results result;
    while (result.size() < limit && !heap.empty()) {
        result.push_back(heap.pop());
    }
    return result;
}

std::vector<std::string> alphabetical(const NotDefteri& book, const std::string& code) {
    book.course(code);
    Tree<SurnameKey> tree;
    for (const auto& student : book.students()) {
        if (book.card(student.no()).find(code)) {
            tree.insert(SurnameKey(student));
        }
    }
    std::vector<std::string> numbers;
    tree.inOrder([&](const SurnameKey& key) { numbers.push_back(key.number()); });
    return numbers;
}

Results rankedScores(const NotDefteri& book, const std::string& code) {
    book.course(code);
    Results result;
    for (const auto& student : book.students()) {
        const auto* record = book.card(student.no()).find(code);
        if (record && record->complete()) {
            result.emplace_back(record->ortalama(), student.no());
        }
    }
    sirala(result, [](const auto& a, const auto& b) { return a.first > b.first; });
    return result;
}

Results failures(const Results& scores) {
    return filtrele(scores, [](const auto& entry) { return failing(entry.first); });
}

std::vector<std::pair<std::string, std::size_t>> histogram(const Results& scores) {
    std::vector<std::pair<std::string, std::size_t>> counts;
    for (const auto* letter : {"AA", "BA", "BB", "CB", "CC", "DC", "DD", "FD", "FF"}) {
        const auto matches = filtrele(scores, [&](const auto& entry) {
            return harfNotu(entry.first) == letter;
        });
        counts.emplace_back(letter, matches.size());
    }
    return counts;
}

} // namespace okul
