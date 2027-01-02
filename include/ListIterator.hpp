#pragma once

#include "Node.hpp"

#include <type_traits>

namespace okul {

template<typename T, bool IsConst = false>
class ListeYineleyici {
    using Node = std::conditional_t<IsConst, const Dugum<T>, Dugum<T>>;
    using Reference = std::conditional_t<IsConst, const T&, T&>;

public:
    explicit ListeYineleyici(Node* dugum) : dugum_(dugum) {}
    Reference operator*() const { return dugum_->deger; }

    ListeYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }

    bool operator!=(const ListeYineleyici& d) const {
        return dugum_ != d.dugum_;
    }

private:
    Node* dugum_; // Yalnızca gözlemci.
};

} // namespace okul
