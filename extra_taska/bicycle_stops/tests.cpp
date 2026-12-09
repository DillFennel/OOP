#include <gtest/gtest.h>

#define BIKE_TESTS
#include "main.cpp"

TEST(BikeManager, TransfersNeededBikes) {
    BikeManager manager;
    int from = manager.add_station(8, 4);
    int to = manager.add_station(1, 4);
    manager.add_road(from, to, 2);

    manager.calculate();

    auto routes = manager.get_routes();
    ASSERT_EQ(routes.size(), 1);
    EXPECT_EQ(routes[0], std::make_pair(from, to));
    EXPECT_EQ(manager.get_bikes_low(), 0);

    manager.apply_routes();
    EXPECT_EQ(manager.get_stations().at(from).get_bikes(), 5);
    EXPECT_EQ(manager.get_stations().at(to).get_bikes(), 4);
}

TEST(BikeManager, NotEnoughBikes) {
    BikeManager manager;
    int from = manager.add_station(5, 4);
    int to = manager.add_station(1, 4);
    manager.add_road(from, to, 2);

    manager.calculate();

    EXPECT_EQ(manager.get_bikes_low(), 2);
    manager.apply_routes();
    EXPECT_EQ(manager.get_stations().at(from).get_bikes(), 4);
    EXPECT_EQ(manager.get_stations().at(to).get_bikes(), 2);
}

TEST(BikeManager, ShorterRoute) {
    BikeManager manager;
    int from = manager.add_station(6, 4);
    int middle = manager.add_station(4, 4);
    int to = manager.add_station(2, 4);
    manager.add_road(from, middle, 2);
    manager.add_road(middle, to, 3);
    manager.add_road(from, to, 9);

    manager.calculate();

    std::vector<int> route = {from, middle, to};
    EXPECT_EQ(manager.get_route(from, to), route);
    EXPECT_EQ(manager.get_stations().at(from).get_bikes(), 6);
    EXPECT_EQ(manager.get_stations().at(to).get_bikes(), 2);

    manager.apply_routes();
    EXPECT_EQ(manager.get_stations().at(from).get_bikes(), 4);
    EXPECT_EQ(manager.get_stations().at(middle).get_bikes(), 4);
    EXPECT_EQ(manager.get_stations().at(to).get_bikes(), 4);
}

TEST(BikeManager, NearestFirst) {
    BikeManager manager;
    int from = manager.add_station(7, 4);
    int far = manager.add_station(2, 4);
    int near = manager.add_station(2, 4);
    manager.add_road(from, far, 5);
    manager.add_road(from, near, 1);

    manager.calculate();

    auto routes = manager.get_routes();
    ASSERT_EQ(routes.size(), 2);
    EXPECT_EQ(routes[0], std::make_pair(from, near));
    EXPECT_EQ(routes[1], std::make_pair(from, far));
    EXPECT_EQ(manager.get_bikes_low(), 1);

    manager.apply_routes();
    EXPECT_EQ(manager.get_stations().at(from).get_bikes(), 4);
    EXPECT_EQ(manager.get_stations().at(near).get_bikes(), 4);
    EXPECT_EQ(manager.get_stations().at(far).get_bikes(), 3);
}

TEST(BikeManager, NoRoad) {
    BikeManager manager;
    int from = manager.add_station(7, 4);
    int to = manager.add_station(1, 4);

    manager.calculate();

    EXPECT_TRUE(manager.get_routes().empty());
    EXPECT_TRUE(manager.get_route(from, to).empty());
    EXPECT_EQ(manager.get_bikes_low(), 3);
    manager.apply_routes();
    EXPECT_EQ(manager.get_stations().at(from).get_bikes(), 7);
    EXPECT_EQ(manager.get_stations().at(to).get_bikes(), 1);
}

TEST(BikeManager, AllBalanced) {
    BikeManager manager;
    int first = manager.add_station(4, 4);
    int second = manager.add_station(4, 4);
    manager.add_road(first, second, 2);

    manager.calculate();

    EXPECT_TRUE(manager.get_routes().empty());
    EXPECT_EQ(manager.get_bikes_low(), 0);
}

TEST(BikeManager, RemoveStation) {
    BikeManager manager;
    int from = manager.add_station(6, 4);
    int removed = manager.add_station(4, 4);
    int to = manager.add_station(2, 4);
    manager.add_road(from, removed, 1);
    manager.add_road(removed, to, 1);
    manager.add_road(to, removed, 1);
    manager.add_road(from, to, 5);

    manager.remove_station(removed);
    int added = manager.add_station(4, 4);

    EXPECT_GT(added, to);
    std::vector<int> ids = {from, to, added};
    EXPECT_EQ(manager.get_station_ids(), ids);
    EXPECT_FALSE(manager.get_roads().at(from).count(removed));
    EXPECT_FALSE(manager.get_roads().count(removed));
    EXPECT_FALSE(manager.get_roads().at(to).count(removed));

    manager.calculate();
    std::vector<int> route = {from, to};
    EXPECT_EQ(manager.get_route(from, to), route);
    manager.apply_routes();
    EXPECT_EQ(manager.get_stations().at(to).get_bikes(), 4);
}

TEST(BikeManager, NetworkChangesInvalidatePlan) {
    BikeManager manager;
    int from = manager.add_station(6, 4);
    int to = manager.add_station(2, 4);
    manager.add_road(from, to, 2);
    manager.calculate();

    int added = manager.add_station(4, 4);
    EXPECT_THROW(manager.apply_routes(), std::logic_error);
    manager.calculate();

    manager.add_road(from, to, 1);
    EXPECT_THROW(manager.get_route(from, to), std::logic_error);
    manager.calculate();

    manager.remove_road(from, to);
    EXPECT_THROW(manager.get_routes(), std::logic_error);
    manager.calculate();
    EXPECT_TRUE(manager.get_routes().empty());
    EXPECT_EQ(manager.get_bikes_low(), 2);

    manager.remove_station(added);
    EXPECT_THROW(manager.get_bikes_low(), std::logic_error);
}

TEST(BikeManager, ApplyOnce) {
    BikeManager manager;
    int from = manager.add_station(6, 4);
    int to = manager.add_station(2, 4);
    manager.add_road(from, to, 2);

    EXPECT_THROW(manager.apply_routes(), std::logic_error);
    manager.calculate();
    manager.apply_routes();
    EXPECT_THROW(manager.apply_routes(), std::logic_error);

    manager.calculate();
    EXPECT_TRUE(manager.get_routes().empty());
    EXPECT_EQ(manager.get_bikes_low(), 0);
}
