import std;
import aoc;

constexpr std::string_view test_input = R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3)";

// Node id -> ids of its neighbours (edges go both ways)
using Graph = std::unordered_map<std::string, std::vector<std::string>>;
using pos_t = std::pair<int, int>;

auto add_edge(Graph& graph, const std::string& from, const std::string& to) -> void { graph[from].push_back(to); }

auto parse_input(std::istream& in) -> Graph {
    Graph parsed;
    for (std::string line; std::getline(in, line);) {
        if (line.empty()) continue;
        auto connections = line | std::views::split('-');
        const auto from = connections | std::views::take(1) | std::views::join | std::ranges::to<std::string>();
        auto to = *std::next(connections.begin()) | std::views::split(',') |
                  std::views::transform([](auto&& p) { return std::ranges::to<std::string>(p); }) |
                  std::ranges::to<std::vector>();
        std::for_each(to.begin(), to.end(), [&parsed, &from](const auto& t) {
            add_edge(parsed, from, t);
            add_edge(parsed, t, from);
        });
    }
    return parsed;
}

auto distance_from(const Graph& graph, const std::string& from) -> std::unordered_map<std::string, int> {
    std::unordered_map<std::string, int> dist{{from, 0}};
    std::queue<std::string> to_visit;
    to_visit.push(from);
    while (!to_visit.empty()) {
        const auto node = to_visit.front();
        to_visit.pop();
        for (const auto& next : graph.at(node)) {
            // we already saw `next`
            if (dist.contains(next)) continue;
            dist[next] = dist[node] + 1;
            to_visit.push(next);
        }
    }
    return dist;
}

auto solve(std::istream& in, aoc::Part part) -> std::string {
    const auto connections = parse_input(in);

    std::vector<std::string> corners;
    for (const auto& [key, val] : connections) {
        if (corners.size() == 4) break;
        if (val.size() == 2) corners.push_back(key);
    }
    const auto& c1 = corners.front();
    const auto& from_c1 = distance_from(connections, c1);
    std::vector<std::pair<std::string, int>> corner_distances;
    for (const auto& c : corners | std::views::drop(1)) {
        corner_distances.emplace_back(std::make_pair(c, from_c1.at(c)));
    }
    std::ranges::sort(corner_distances, [](const std::pair<std::string, int>& p, const std::pair<std::string, int>& q) {
        return p.second < q.second;
    });
    // std::println("c1 {}", c1);
    // for (const auto& [c, d] : corner_distances) {
    //     std::println("corner {} distance {}", c, d);
    // }
    const auto& c2 = corner_distances[0].first;
    const auto& from_c2 = distance_from(connections, c2);
    const auto& c3 = corner_distances[1].first;
    const auto& from_c3 = distance_from(connections, c3);
    if (part == aoc::Part::One) {
        for (const auto& [k, v] : connections) {
            if (k == c1 || k == c2 || k == c3) continue;
            const auto d1 = from_c1.at(k);
            if (d1 == from_c2.at(k) && d1 == from_c3.at(k)) {
                return k;
            }
        }
    }
    const std::unordered_map<std::string, pos_t> coords{{"1", {47, 30}}, {"2", {29, 59}}, {"3", {56, 35}}};

    // getting very late so got claude to write part 2
    // Position on our own grid: c1 at (0, 0), c2 along the x axis at (W, 0).
    // d1 = x + y and d2 = (W - x) + y, so x = (d1 - d2 + W) / 2 and y = d1 - x.
    const int W = from_c1.at(c2);
    const auto grid_pos = [&](const std::string& id) -> pos_t {
        const int d1 = from_c1.at(id);
        const int d2 = from_c2.at(id);
        const int x = (d1 - d2 + W) / 2;
        return {x, d1 - x};
    };
    const auto p1 = grid_pos("1");

    // Try the 8 rotations/flips. For each, the shift that puts "1" on its known
    // position fixes where the grid sits; "2" and "3" must then line up as well.
    for (const bool swap : {false, true}) {
        for (const int sx : {1, -1}) {
            for (const int sy : {1, -1}) {
                const auto orient = [&](pos_t p) -> pos_t {
                    auto [x, y] = p;
                    if (swap) std::swap(x, y);
                    return {sx * x, sy * y};
                };
                const auto [ox, oy] = orient(p1);
                const pos_t shift{coords.at("1").first - ox, coords.at("1").second - oy};
                const auto place = [&](pos_t p) -> pos_t {
                    const auto [x, y] = orient(p);
                    return {x + shift.first, y + shift.second};
                };
                if (place(grid_pos("2")) == coords.at("2") && place(grid_pos("3")) == coords.at("3")) {
                    const auto [x, y] = place(grid_pos("2026"));
                    return std::format("{},{}", x, y);
                }
            }
        }
    }

    return "";
}

auto main(int argc, char* argv[]) -> int { aoc::run(argc, argv, test_input, solve); }
