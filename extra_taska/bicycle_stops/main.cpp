#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <unordered_map>
#include <utility>
#include <vector>

// Станция с велосипедами
class Station {
    int bikes; // Сколько велосипедов на данный момент
    int target; // Сколько велосипедов нужно
public:
    Station(int bikes_, int target_) : bikes(bikes_), target(target_) {
        if (bikes < 0 || target < 0) throw std::invalid_argument("Запас не может быть отрицательным");
    }

    int get_bikes() const { return bikes; }
    int get_target() const { return target; }
    // Сколько велосипедов не хватает или лишних
    int get_diff() const { return bikes - target; }

    void add_bikes(int count) {
        if (count < 0) throw std::invalid_argument("Количество не может быть отрицательным");
        bikes += count;
    }

    void remove_bikes(int count) {
        if (count < 0 || count > bikes) throw std::invalid_argument("Недопустимое количество велосипедов");
        bikes -= count;
    }

    // Передвигает сколько можно велосипедов из данной станции в целевую
    int move_bikes(Station& to) {
        int extra = get_diff();
        int needed = -to.get_diff();
        if (extra <= 0 || needed <= 0) return 0;

        int count = std::min(extra, needed);
        remove_bikes(count);
        to.add_bikes(count);
        return count;
    }
};

// Сеть дорог между станциями
class BikeNetwork {
    std::unordered_map<int, Station> stations;
    std::unordered_map<int, std::unordered_map<int, int>> roads;
    int next_id = 0; // Счетчик для выдачи номеров новым станциям
public:
    const std::unordered_map<int, Station>& get_stations() const { return stations; }
    const std::unordered_map<int, std::unordered_map<int, int>>& get_roads() const { return roads; }

    std::vector<int> get_station_ids() const {
        std::vector<int> ids;
        for (const auto& station : stations) ids.push_back(station.first);
        std::sort(ids.begin(), ids.end());
        return ids;
    }

    int get_station_bikes(int id) const { return stations.at(id).get_bikes(); }
    int get_station_diff(int id) const { return stations.at(id).get_diff(); }

    const std::unordered_map<int, int>* get_roads_from_station(int id) const {
        auto it = roads.find(id);
        if (it == roads.end()) return nullptr;
        return &it->second;
    }

    bool is_road_exists(int from, int to) const {
        const auto* neighbors = get_roads_from_station(from);
        return neighbors != nullptr && neighbors->count(to) > 0;
    }

    int get_road_length(int from, int to) const { return roads.at(from).at(to); }

    int add_station(int bikes, int target) {
        int id = next_id;
        stations.emplace(id, Station(bikes, target));
        roads[id] = {};
        next_id++;
        return id;
    }

    void add_road(int from, int to, int length) {
        if (!stations.count(from) || !stations.count(to)) throw std::out_of_range("Станция не найдена");
        if (length < 0) throw std::invalid_argument("Длина дороги не может быть отрицательной");
        roads.at(from)[to] = length;
    }

    void remove_station(int id) {
        stations.erase(id);
        roads.erase(id);
        for (auto& neighbors : roads) neighbors.second.erase(id);
    }

    void remove_road(int from, int to) {
        auto it = roads.find(from);
        if (it != roads.end()) it->second.erase(to);
    }

    int move_bikes(int from, int to) { // Подвинуть велосипеды из станции from в станцию to
        return stations.at(from).move_bikes(stations.at(to));
    }
};

 // Стратегия как двигать велосипеды
struct Strategy {
    std::vector<std::pair<int, int>> routes;
    int bikes_low = 0; // Итоговый дефицит велосипедов
};

// Менеджер управления сетью станций
class BikeManager {
    BikeNetwork network;
    bool is_calculated = false;
    Strategy strategy;
    std::vector<int> station_ids;
    std::vector<std::vector<int>> next;
public:
    void calculate() {
        is_calculated = false;
        strategy = Strategy{};
        station_ids = network.get_station_ids();
        BikeNetwork current = network;
        std::vector<std::vector<long long>> distance = make_distances();
        floyd_warshall(distance);

        int from = -1;
        int to = -1;
        while (find_nearest_pair(current, distance, from, to)) {
            int from_id = station_ids[from];
            int to_id = station_ids[to];
            current.move_bikes(from_id, to_id);
            strategy.routes.push_back({from_id, to_id});
        }

        for (int id : station_ids) {
            int diff = current.get_station_diff(id);
            if (diff < 0) strategy.bikes_low -= diff;
        }
        is_calculated = true;
    }

    std::vector<std::pair<int, int>> get_routes() const {
        check_calculated();
        return strategy.routes;
    }

    int get_bikes_low() const {
        check_calculated();
        return strategy.bikes_low;
    }

    std::vector<int> get_route(int from, int to) const {
        check_calculated();
        int n = station_ids.size();
        int start = -1;
        int end = -1;
        for (int i = 0; i < n; i++) {
            if (station_ids[i] == from) start = i;
            if (station_ids[i] == to) end = i;
        }
        if (start == -1 || end == -1 || next[start][end] == -1) return {};

        std::vector<int> route = {from};
        int current = start;
        while (current != end) {
            current = next[current][end];
            route.push_back(station_ids[current]);
        }
        return route;
    }

    void apply_routes() {
        check_calculated();
        for (const auto& route : strategy.routes) {
            network.move_bikes(route.first, route.second);
        }
        is_calculated = false;
    }

    const std::unordered_map<int, Station>& get_stations() const { return network.get_stations(); }
    const std::unordered_map<int, std::unordered_map<int, int>>& get_roads() const { return network.get_roads(); }
    std::vector<int> get_station_ids() const { return network.get_station_ids(); }

    int add_station(int bikes, int target) {
        is_calculated = false;
        return network.add_station(bikes, target);
    }

    void add_road(int from, int to, int length) {
        is_calculated = false;
        network.add_road(from, to, length);
    }

    void remove_station(int id) {
        is_calculated = false;
        network.remove_station(id);
    }

    void remove_road(int from, int to) {
        is_calculated = false;
        network.remove_road(from, to);
    }

private:
    void check_calculated() const {
        if (!is_calculated) throw std::logic_error("Сначала вызовите calculate()");
    }

    // Алгоритм Флойда-Уоршелла для нахождения кратчайших маршрутов между всеми станциями
    // Выбран вместо Дейкстры, так какалгоритм Дейкстры расчитывает для одной вершины, а данный - сразу до всех
    void floyd_warshall(std::vector<std::vector<long long>>& distance) {
        int n = distance.size(); // Количество станций
        /*
        Заполняем матрицу next, где next[i][j] - следующая станция на пути из i в j
        */
        next.assign(n, std::vector<int>(n, -1)); // матрица n на n

        // Это дистанции кратчайших путей из i в j
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (distance[i][j] != -1) next[i][j] = j;
            }
        }

        for (int k = 0; k < n; k++) { // k - промежуточная станция
            for (int i = 0; i < n; i++) { // i - станция откуда
                for (int j = 0; j < n; j++) { // j - станция куда
                    if (distance[i][k] == -1 || distance[k][j] == -1) continue;
                    long long through = distance[i][k] + distance[k][j]; // Путь из i в j через промежуточную k
                    if (distance[i][j] == -1 || through < distance[i][j]) {
                        distance[i][j] = through;
                        next[i][j] = next[i][k];
                    }
                }
            }
        }
    }

    std::vector<std::vector<long long>> make_distances() const {
        int n = station_ids.size();
        std::vector<std::vector<long long>> distance(n, std::vector<long long>(n, -1));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (network.is_road_exists(station_ids[i], station_ids[j])) {
                    distance[i][j] = network.get_road_length(station_ids[i], station_ids[j]);
                }
            }
            distance[i][i] = 0;
        }
        return distance;
    }

    bool find_nearest_pair(const BikeNetwork& current,
                           const std::vector<std::vector<long long>>& distance,
                           int& from, int& to) const {
        from = -1;
        to = -1;
        int n = station_ids.size();
        for (int i = 0; i < n; i++) {
            if (current.get_station_diff(station_ids[i]) <= 0) continue;
            for (int j = 0; j < n; j++) {
                if (current.get_station_diff(station_ids[j]) >= 0 || distance[i][j] == -1) continue;
                if (from == -1 || distance[i][j] < distance[from][to]) {
                    from = i;
                    to = j;
                }
            }
        }
        return from != -1;
    }

};

void print_current_network(const BikeManager& manager) {
    for (int id : manager.get_station_ids()) {
        const Station& station = manager.get_stations().at(id);
        std::cout << "Станция " << id << ": велосипедов " << station.get_bikes()
                  << ", цель " << station.get_target();
        int diff = station.get_diff();
        if (diff > 0) std::cout << ", лишних " << diff;
        if (diff < 0) std::cout << ", не хватает " << -diff;
        std::cout << '\n';
    }
}

void print_transfer_plan(const BikeManager& manager) {
    auto preview = manager.get_stations();
    for (const auto& transfer : manager.get_routes()) {
        int count = preview.at(transfer.first).move_bikes(preview.at(transfer.second));
        std::vector<int> route = manager.get_route(transfer.first, transfer.second);
        std::cout << "Велосипедов: " << count << ", маршрут: ";
        for (size_t i = 0; i < route.size(); i++) {
            if (i > 0) std::cout << " -> ";
            std::cout << route[i];
        }
        std::cout << '\n';
    }
}

#ifndef BIKE_TESTS
int main() {
    BikeManager manager;
    int first = manager.add_station(0, 4);
    int second = manager.add_station(8, 4);

    manager.add_road(first, second, 2);
    manager.add_road(second, first, 3);

    std::cout << "До перевозок\n";
    print_current_network(manager);

    manager.calculate();
    print_transfer_plan(manager);

    std::cout << "Общий оставшийся дефицит: " << manager.get_bikes_low() << '\n';
    manager.apply_routes();
    std::cout << "После перевозок\n";
    print_current_network(manager);
}
#endif
