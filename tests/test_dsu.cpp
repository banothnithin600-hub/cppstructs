#include <gtest/gtest.h>
#include <cppstructs/dsu.hpp>

TEST(DSU, StartsDisjoint) {
    cs::DSU dsu(5);
    EXPECT_EQ(dsu.count(), 5u);
    EXPECT_FALSE(dsu.connected(0, 1));
}

TEST(DSU, UniteMergesSets) {
    cs::DSU dsu(5);
    EXPECT_TRUE(dsu.unite(0, 1));
    EXPECT_TRUE(dsu.connected(0, 1));
    EXPECT_EQ(dsu.count(), 4u);
}

TEST(DSU, UniteAlreadyConnectedReturnsFalse) {
    cs::DSU dsu(3);
    dsu.unite(0, 1);
    EXPECT_FALSE(dsu.unite(0, 1));
    EXPECT_EQ(dsu.count(), 2u);
}

TEST(DSU, TransitiveConnectivity) {
    cs::DSU dsu(4);
    dsu.unite(0, 1);
    dsu.unite(1, 2);
    EXPECT_TRUE(dsu.connected(0, 2));
    EXPECT_FALSE(dsu.connected(0, 3));
}

TEST(DSU, OutOfRangeThrows) {
    cs::DSU dsu(3);
    EXPECT_THROW(dsu.find(5), std::out_of_range);
}
