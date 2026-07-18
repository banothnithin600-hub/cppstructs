#pragma once
#include <string>
#include <memory>
#include <array>
#include <vector>

namespace cs {

// Trie over lowercase 'a'-'z'. Extend ALPHABET_SIZE / index() for other charsets.
class Trie {
public:
    Trie() : root_(std::make_unique<Node>()) {}

    void insert(const std::string& word) {
        Node* cur = root_.get();
        for (char c : word) {
            int i = index(c);
            if (!cur->children[i]) cur->children[i] = std::make_unique<Node>();
            cur = cur->children[i].get();
        }
        cur->is_end = true;
    }

    bool search(const std::string& word) const {
        Node* node = find_node(word);
        return node != nullptr && node->is_end;
    }

    bool starts_with(const std::string& prefix) const {
        return find_node(prefix) != nullptr;
    }

    bool remove(const std::string& word) {
        return remove_impl(root_.get(), word, 0);
    }

private:
    static constexpr int ALPHABET_SIZE = 26;

    struct Node {
        std::array<std::unique_ptr<Node>, ALPHABET_SIZE> children{};
        bool is_end = false;

        bool has_children() const {
            for (auto& c : children) if (c) return true;
            return false;
        }
    };

    static int index(char c) { return c - 'a'; }

    Node* find_node(const std::string& s) const {
        Node* cur = root_.get();
        for (char c : s) {
            int i = index(c);
            if (!cur->children[i]) return nullptr;
            cur = cur->children[i].get();
        }
        return cur;
    }

    // Recursively deletes dangling nodes on the way back up.
    bool remove_impl(Node* node, const std::string& word, std::size_t depth) {
        if (!node) return false;

        if (depth == word.size()) {
            if (!node->is_end) return false;
            node->is_end = false;
            return !node->has_children();
        }

        int i = index(word[depth]);
        Node* child = node->children[i].get();
        bool should_prune = remove_impl(child, word, depth + 1);

        if (should_prune) {
            node->children[i].reset();
            return !node->is_end && !node->has_children();
        }
        return false;
    }

    std::unique_ptr<Node> root_;
};

} // namespace cs
