#pragma once

#include "Student.hpp"

namespace okul {

class SurnameKey {
public:
    explicit SurnameKey(const Ogrenci& student);
    const std::string& number() const { return number_; }
    friend bool operator<(const SurnameKey& a, const SurnameKey& b);

private:
    std::string surname_;
    std::string name_;
    std::string number_;
};

} // namespace okul
