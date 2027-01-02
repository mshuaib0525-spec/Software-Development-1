#pragma once

#include "CourseSummary.hpp"
#include "GradeBook.hpp"

namespace okul {

CourseSummary courseSummary(const NotDefteri& book, const std::string& code);

using Results = std::vector<std::pair<double, std::string>>;
Results honours(const NotDefteri& book, std::size_t limit);
std::vector<std::string> alphabetical(const NotDefteri& book, const std::string& code);
Results rankedScores(const NotDefteri& book, const std::string& code);
Results failures(const Results& scores);
std::vector<std::pair<std::string, std::size_t>> histogram(const Results& scores);

} // namespace okul
