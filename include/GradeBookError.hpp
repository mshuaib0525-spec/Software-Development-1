#pragma once

#include <stdexcept>
#include <string>

namespace okul {

class NotDefteriHatasi : public std::runtime_error {
public:
    explicit NotDefteriHatasi(const std::string& message);
};

} // namespace okul
