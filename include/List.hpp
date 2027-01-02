#pragma once

#include "ListIterator.hpp"

#include <memory>
#include <utility>

namespace okul {

template<typename T>
class Liste {
public:
    using iterator = ListeYineleyici<T>;
    using const_iterator = ListeYineleyici<T, true>;

    Liste() = default;
    ~Liste() { clear(); }

    Liste(Liste&& other) noexcept
        : head_(std::move(other.head_)), son_(std::exchange(other.son_, nullptr)) {}

    Liste& operator=(Liste&& other) noexcept {
        if (this != &other) {
            clear();
            head_ = std::move(other.head_);
            son_ = std::exchange(other.son_, nullptr);
        }
        return *this;
    }

    T& ekleSona(T value) {
        auto node = std::make_unique<Dugum<T>>(std::move(value));
        auto* raw = node.get(); // Sahipliği taşımadan önce adresi sakla.
        if (son_) {
            son_->sonraki = std::move(node);
        } else {
            head_ = std::move(node);
        }
        son_ = raw;
        return son_->deger;
    }

    iterator begin() { return iterator(head_.get()); }
    iterator end() { return iterator(nullptr); }
    const_iterator begin() const { return const_iterator(head_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }

private:
    void clear() noexcept {
        // Uzun bir zincirin özyinelemeli yıkımını önlemek için önce her bağlantıyı ayır.
        while (head_) {
            auto current = std::move(head_);
            head_ = std::move(current->sonraki);
        }
        son_ = nullptr;
    }

    std::unique_ptr<Dugum<T>> head_;
    Dugum<T>* son_ = nullptr;
};

} // namespace okul
