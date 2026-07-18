#include <gtest/gtest.h>
#include <cppstructs/min_heap.hpp>

TEST(MinHeap, PushPopOrdersAscending) {
    cs::MinHeap<int> h;
    h.push(5);
    h.push(1);
    h.push(3);
    EXPECT_EQ(h.pop(), 1);
    EXPECT_EQ(h.pop(), 3);
    EXPECT_EQ(h.pop(), 5);
}

TEST(MinHeap, InitializerListConstructor) {
    cs::MinHeap<int> h{9, 3, 7, 1};
    EXPECT_EQ(h.peek(), 1);
    EXPECT_EQ(h.size(), 4u);
}

TEST(MinHeap, PopEmptyThrows) {
    cs::MinHeap<int> h;
    EXPECT_THROW(h.pop(), std::out_of_range);
}

TEST(MinHeap, EmptyReportsCorrectly) {
    cs::MinHeap<int> h;
    EXPECT_TRUE(h.empty());
    h.push(1);
    EXPECT_FALSE(h.empty());
}
