#pragma once

#include "GradeBook.hpp"

#include <filesystem>
#include <iosfwd>

namespace okul {

void writeBook(std::ostream& out, const NotDefteri& book);
NotDefteri readBook(std::istream& in);
NotDefteri loadBook(const std::filesystem::path& path);
void saveBook(const std::filesystem::path& path, const NotDefteri& book);

} // namespace okul
