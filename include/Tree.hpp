#pragma once

#include <limits>
#include <utility>
#include <vector>

namespace okul {

// Vektör yeniden bellek ayırdığında indisler geçerliliğini korur. Gezinme ve yıkım özyinelemesizdir.
template<typename T>
class Tree {
    static constexpr std::size_t none = std::numeric_limits<std::size_t>::max();

    struct Branch {
        T value;
        std::size_t left = none;
        std::size_t right = none;
    };

public:
    void insert(T value) {
        std::size_t current = root_;
        std::size_t parent = none;
        bool left = false;
        while (current != none) {
            parent = current;
            left = value < nodes_[current].value;
            current = left ? nodes_[current].left : nodes_[current].right;
        }

        const std::size_t added = nodes_.size();
        nodes_.push_back(Branch{std::move(value)});
        if (parent == none) {
            root_ = added;
        } else if (left) {
            nodes_[parent].left = added;
        } else {
            nodes_[parent].right = added;
        }
    }

    template<class Visit>
    void inOrder(Visit visit) const {
        std::vector<std::size_t> path;
        std::size_t current = root_;
        while (current != none || !path.empty()) {
            while (current != none) {
                path.push_back(current);
                current = nodes_[current].left;
            }
            current = path.back();
            path.pop_back();
            visit(nodes_[current].value);
            current = nodes_[current].right;
        }
    }

private:
    std::vector<Branch> nodes_;
    std::size_t root_ = none;
};

} // namespace okul
