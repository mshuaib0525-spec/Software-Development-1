#pragma once

#include <stdexcept>
#include <utility>
#include <vector>

namespace okul {

template<typename T>
class Obek {
public:
    bool empty() const { return values_.empty(); }

    void push(T value) {
        values_.push_back(std::move(value));
        std::size_t child = values_.size() - 1;
        while (child > 0) {
            const auto parent = (child - 1) / 2;
            if (!(values_[parent] < values_[child])) {
                break;
            }
            std::swap(values_[parent], values_[child]);
            child = parent;
        }
    }

    T pop() {
        if (empty()) {
            throw std::out_of_range("Empty heap");
        }
        std::swap(values_.front(), values_.back());
        T top = std::move(values_.back());
        values_.pop_back();

        std::size_t parent = 0;
        while (parent < values_.size() / 2) {
            auto child = 2 * parent + 1;
            if (child + 1 < values_.size() && values_[child] < values_[child + 1]) {
                ++child;
            }
            if (!(values_[parent] < values_[child])) {
                break;
            }
            std::swap(values_[parent], values_[child]);
            parent = child;
        }
        return top;
    }

private:
    std::vector<T> values_;
};

} // namespace okul
