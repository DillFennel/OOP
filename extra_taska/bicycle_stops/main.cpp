#include <algorithm>
#include <iostream>
#include <vector>

class Station {
    int capacity;
    int bikes;
    int target;
public:
    Station(int capacity_, int bikes_, int target_) : capacity(capacity_), bikes(bikes_), target(target_) {} 
    int get_capacity() const { return capacity; }
    int get_bikes() const { return bikes; }
    int get_target() const { return target; }
    int get_diff() const { return bikes - target; }
    void add_bikes(int plus_bikes) { bikes += plus_bikes; }
};  

class BikeNetwork {
    std::vector<Station> stations;
    std::vector<std::vector<long long>> roads;
public:
    BikeNetwork(const std::vector<Station>& stations_, const std::vector<std::vector<long long>>& roads_)
        : stations(stations_), roads(roads_) {}

    const std::vector<Station>& get_stations() const { return stations; }
    const std::vector<std::vector<long long>>& get_roads() const { return roads; }
    void add_station(const Station& station) { stations.push_back(station); }
    void add_road(const std::vector<long long>& road) { roads.push_back(road); }
};

struct Transfer {
    int bikes;
    std::vector<int> route;
    long long distance;
};

struct Plan {
    std::vector<Transfer> transfers;
    int deficit = 0;
};

class BikeManager {
    std::vector<Station> stations;
    std::vector<std::vector<long long>> roads;
public:
    BikeManager(const std::vector<Station>& stations_, const std::vector<std::vector<long long>>& roads_)
        : stations(stations_), roads(roads_) {}

    Plan calculate() const {
        Plan plan;
        std::vector<Station> current_stations = stations;
        std::vector<std::vector<long long>> distance = roads;
        int n = stations.size();
        std::vector<std::vector<int>> next(n, std::vector<int>(n, -1));

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (distance[i][j] != -1) next[i][j] = j;
            }
        }

        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (distance[i][k] == -1 || distance[k][j] == -1) continue;
                    long long through = distance[i][k] + distance[k][j];
                    if (distance[i][j] == -1 || through < distance[i][j]) {
                        distance[i][j] = through;
                        next[i][j] = next[i][k];
                    }
                }
            }
        }

        while (true) {
            int from = -1;
            int to = -1;
            for (int i = 0; i < n; i++) {
                if (current_stations[i].get_diff() <= 0) continue;
                for (int j = 0; j < n; j++) {
                    if (current_stations[j].get_diff() >= 0 || distance[i][j] == -1) continue;
                    if (from == -1 || distance[i][j] < distance[from][to]) {
                        from = i;
                        to = j;
                    }
                }
            }
            if (from == -1) break;

            int count = std::min(current_stations[from].get_diff(), -current_stations[to].get_diff());
            current_stations[from].add_bikes(-count);
            current_stations[to].add_bikes(count);

            Transfer transfer;
            transfer.bikes = count;
            transfer.distance = distance[from][to];
            transfer.route.push_back(from);
            int current = from;
            while (current != to) {
                current = next[current][to];
                transfer.route.push_back(current);
            }
            plan.transfers.push_back(transfer);
        }

        for (Station station : current_stations) {
            if (station.get_diff() < 0) plan.deficit -= station.get_diff();
        }
        return plan;
    }
};

int main() {
    std::vector<Station> stations = {
        {10, 8, 4},
        {8, 1, 4},
        {8, 2, 5},
        {6, 5, 4}
    };

    std::vector<std::vector<long long>> roads = {
        {0, 2, 5, -1},
        {2, 0, 1, -1},
        {5, 1, 0, 1},
        {-1, -1, 1, 0}
    };

    BikeNetwork network(stations, roads);
    BikeManager manager(network.get_stations(), network.get_roads());
    Plan plan = manager.calculate();

    int n = stations.size();
    std::cout << "До перевозок\n";
    for (int i = 0; i < n; i++) {
        std::cout << "Станция " << i << ": велосипедов " << stations[i].get_bikes()
                  << " из " << stations[i].get_capacity()
                  << ", цель " << stations[i].get_target();
        int diff = stations[i].get_diff();
        if (diff > 0) std::cout << ", лишних " << diff;
        if (diff < 0) std::cout << ", не хватает " << -diff;
        std::cout << '\n';
    }

    std::cout << "\nПлан перевозок\n";
    for (Transfer transfer : plan.transfers) {
        std::cout << "Велосипедов: " << transfer.bikes << ", маршрут: ";
        for (size_t i = 0; i < transfer.route.size(); i++) {
            if (i > 0) std::cout << " -> ";
            std::cout << transfer.route[i];
        }
        std::cout << ", расстояние: " << transfer.distance << " км\n";
    }

    std::cout << "Общий оставшийся дефицит: " << plan.deficit << '\n';
}
