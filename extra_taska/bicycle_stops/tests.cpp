#include <gtest/gtest.h>

#define BIKE_TESTS
#include "main.cpp"

TEST(BikeManager, TransfersNeededBikes) {
    std::vector<Station> stations = {{10, 8, 4}, {10, 1, 4}};
    std::vector<std::vector<long long>> roads = {
        {0, 2},
        {2, 0}
    };
    BikeNetwork network(stations, roads);
    BikeManager manager(network);

    Plan plan = manager.calculate();

    ASSERT_EQ(plan.transfers.size(), 1);
    EXPECT_EQ(plan.transfers[0].bikes, 3);
    EXPECT_EQ(plan.transfers[0].distance, 2);
    std::vector<int> route = {0, 1};
    EXPECT_EQ(plan.transfers[0].route, route);
    EXPECT_EQ(plan.deficit, 0);
}

TEST(BikeManager, NotEnoughBikes) {
    std::vector<Station> stations = {{10, 5, 4}, {10, 1, 4}};
    std::vector<std::vector<long long>> roads = {
        {0, 2},
        {2, 0}
    };
    BikeNetwork network(stations, roads);
    BikeManager manager(network);

    Plan plan = manager.calculate();

    ASSERT_EQ(plan.transfers.size(), 1);
    EXPECT_EQ(plan.transfers[0].bikes, 1);
    EXPECT_EQ(plan.deficit, 2);
}

TEST(BikeManager, ShorterRoute) {
    std::vector<Station> stations = {{10, 6, 4}, {10, 4, 4}, {10, 2, 4}};
    std::vector<std::vector<long long>> roads = {
        {0, 2, 9},
        {2, 0, 3},
        {9, 3, 0}
    };
    BikeNetwork network(stations, roads);
    BikeManager manager(network);

    Plan plan = manager.calculate();

    ASSERT_EQ(plan.transfers.size(), 1);
    std::vector<int> route = {0, 1, 2};
    EXPECT_EQ(plan.transfers[0].route, route);
    EXPECT_EQ(plan.transfers[0].distance, 5);
    EXPECT_EQ(plan.transfers[0].bikes, 2);
    EXPECT_EQ(plan.deficit, 0);
}

TEST(BikeManager, NearestFirst) {
    std::vector<Station> stations = {{10, 7, 4}, {10, 2, 4}, {10, 2, 4}};
    std::vector<std::vector<long long>> roads = {
        {0, 5, 1},
        {5, 0, -1},
        {1, -1, 0}
    };
    BikeNetwork network(stations, roads);
    BikeManager manager(network);

    Plan plan = manager.calculate();

    ASSERT_EQ(plan.transfers.size(), 2);
    std::vector<int> first_route = {0, 2};
    std::vector<int> second_route = {0, 1};
    EXPECT_EQ(plan.transfers[0].route, first_route);
    EXPECT_EQ(plan.transfers[0].bikes, 2);
    EXPECT_EQ(plan.transfers[1].route, second_route);
    EXPECT_EQ(plan.transfers[1].bikes, 1);
    EXPECT_EQ(plan.deficit, 1);
}

TEST(BikeManager, NoRoad) {
    std::vector<Station> stations = {{10, 7, 4}, {10, 1, 4}};
    std::vector<std::vector<long long>> roads = {
        {0, -1},
        {-1, 0}
    };
    BikeNetwork network(stations, roads);
    BikeManager manager(network);

    Plan plan = manager.calculate();

    EXPECT_TRUE(plan.transfers.empty());
    EXPECT_EQ(plan.deficit, 3);
}

TEST(BikeManager, AllBalanced) {
    std::vector<Station> stations = {{10, 4, 4}, {10, 4, 4}};
    std::vector<std::vector<long long>> roads = {
        {0, 2},
        {2, 0}
    };
    BikeNetwork network(stations, roads);
    BikeManager manager(network);

    Plan plan = manager.calculate();

    EXPECT_TRUE(plan.transfers.empty());
    EXPECT_EQ(plan.deficit, 0);
}
