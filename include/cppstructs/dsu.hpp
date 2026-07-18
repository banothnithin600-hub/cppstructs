#pragma once
#include <vector>
#include <numeric>
#include <stdexcept>

namespace cs {

// Disjoint Set Union (Union-Find) with path compression + union by rank.
class DSU {
public:
    explicit DSU(std::size_t n) : parent_(n), rank_(n, 0), count_(n) {
        std::iota(parent_.begin(), parent_.end(), 0);
    }

    int find(int x) {
        validate(x);
        if (parent_[x] != x) {
            parent_[x] = find(parent_[x]); // path compression
        }
        return parent_[x];
    }

    // Returns true if a merge happened (they were in different sets).
    bool unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return false;

        if (rank_[ra] < rank_[rb]) std::swap(ra, rb);
        parent_[rb] = ra;
        if (rank_[ra] == rank_[rb]) rank_[ra]++;
        count_--;
        return true;
    }

    bool connected(int a, int b) { return find(a) == find(b); }

    // Number of distinct sets remaining.
    std::size_t count() const { return count_; }

    std::size_t size() const { return parent_.size(); }

private:
    void validate(int x) const {
        if (x < 0 || static_cast<std::size_t>(x) >= parent_.size()) {
            throw std::out_of_range("DSU: index out of range");
        }
    }

    std::vector<int> parent_;
    std::vector<int> rank_;
    std::size_t count_;
};

} // namespace cs
