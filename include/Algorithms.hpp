#pragma once

#include <utility>
#include <vector>

namespace okul {

// Kararlı eklemeli sıralama. Bu uygulamadaki küçük ders listelerine uygundur.
template<class T, class Before>
void sirala(std::vector<T>& values, Before before) {
    for (std::size_t i = 1; i < values.size(); ++i) {
        T value = std::move(values[i]);
        std::size_t position = i;
        while (position > 0 && before(value, values[position - 1])) {
            values[position] = std::move(values[position - 1]);
            --position;
        }
        values[position] = std::move(value);
    }
}

template<class T, class Predicate>
std::vector<T> filtrele(const std::vector<T>& values, Predicate keep) {
    std::vector<T> result;
    for (const auto& value : values) {
        if (keep(value)) {
            result.push_back(value);
        }
    }
    return result;
}

} // namespace okul
