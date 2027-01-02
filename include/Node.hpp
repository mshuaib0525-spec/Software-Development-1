#pragma once

#include <memory>
#include <utility>

namespace okul {

template<typename T>
struct Dugum {
    explicit Dugum(T value) : deger(std::move(value)) {}

    T deger;
    std::unique_ptr<Dugum<T>> sonraki;
};

} // namespace okul
