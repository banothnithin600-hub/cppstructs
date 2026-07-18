#include <gtest/gtest.h>
#include <cppstructs/trie.hpp>

TEST(Trie, InsertAndSearch) {
    cs::Trie t;
    t.insert("apple");
    EXPECT_TRUE(t.search("apple"));
    EXPECT_FALSE(t.search("app"));
}

TEST(Trie, StartsWith) {
    cs::Trie t;
    t.insert("apple");
    EXPECT_TRUE(t.starts_with("app"));
    EXPECT_TRUE(t.starts_with("apple"));
    EXPECT_FALSE(t.starts_with("appz"));
}

TEST(Trie, RemoveWord) {
    cs::Trie t;
    t.insert("apple");
    t.insert("app");
    EXPECT_TRUE(t.remove("apple"));
    EXPECT_FALSE(t.search("apple"));
    EXPECT_TRUE(t.search("app")); // sibling word survives
}

TEST(Trie, SearchNonExistent) {
    cs::Trie t;
    t.insert("apple");
    EXPECT_FALSE(t.search("banana"));
    EXPECT_FALSE(t.starts_with("ban"));
}
