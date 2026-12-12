import std;
import aoc;

using u64 = std::uint64_t;
using std::operator""sv;
constexpr std::string_view test_input = R"(###################
#@#...#@....#@....#
#.#.#.#.###.#.#####
#...#.#.#.#.#.#...#
#.#####.#.#.#.#.#.#
#....S#...#S#...#S#
###################

#########################
#@..#.#@....#@..#.#@....#
#.###.#.#####.#.#.#####.#
#.....#.#...#.#.#.#.#...#
#####.#.#.###.###.#.#.###
#....S#....S#....S#....S#
#########################

#########################
#@..#...#@....#.#@......#
#.#.#.#.#.#####.#.#.#####
#.#...#.#.#.....#.#.....#
#.#######.#.###.#.#####.#
#...#...#.#...#.#.#...#.#
#.#.#.###.###.#.#.###.#.#
#.#....S#.....#S#...#..S#
#########################)";

auto parse_input(std::istream& in) -> std::vector<std::vector<std::string>> {
    std::string grid_text(std::istreambuf_iterator<char>{in}, {});
    const auto blocks =
        grid_text | std::views::split("\n\n"sv) | std::views::transform([](auto&& block) {
            return block | std::views::split('\n') |
                   std::views::filter([](auto&& line) { return !std::ranges::empty(line); }) |
                   std::views::transform([](auto&& line) { return std::string_view(line.begin(), line.end()); }) |
                   std::ranges::to<std::vector<std::string_view>>();
        }) |
        std::ranges::to<std::vector<std::vector<std::string>>>();
    return blocks;
}

auto parse_grid_block(const std::vector<std::string>& block)
    -> std::tuple<std::vector<aoc::vec2>, std::unordered_set<aoc::vec2>, std::unordered_set<aoc::vec2>> {
    const auto rows = std::size(block);
    const auto cols = std::size(block.front());
    std::vector<aoc::vec2> starts;
    std::unordered_set<aoc::vec2> shelters;
    std::unordered_set<aoc::vec2> obstacles;
    for (std::size_t r = 0; r < rows; ++r) {
        for (std::size_t c = 0; c < cols; ++c) {
            const char t = block[r][c];
            switch (t) {
            case '@':
                starts.push_back({.x = static_cast<int>(c), .y = static_cast<int>(r)});
                break;
            case 'S':
                shelters.insert({.x = static_cast<int>(c), .y = static_cast<int>(r)});
                break;
            case '#':
                obstacles.insert({.x = static_cast<int>(c), .y = static_cast<int>(r)});
                break;
            }
        }
    }
    return {starts, shelters, obstacles};
}

const auto shortest_distance_to_shelter =
    [](aoc::vec2 curr, const std::ptrdiff_t num_rows, const std::ptrdiff_t num_cols,
       const std::unordered_set<aoc::vec2>& obstacles, std::unordered_set<aoc::vec2>& shelters) -> u64 {
    u64 distance = 0;
    std::queue<std::pair<aoc::vec2, u64>> to_visit;
    std::unordered_set<aoc::vec2> visited;
    to_visit.push({curr, distance});
    distance += 1;
    if (shelters.contains(curr)) {
        return distance;
    }
    while (!to_visit.empty()) {
        const auto& f = to_visit.front();
        curr = f.first;
        distance = f.second;
        to_visit.pop();
        visited.insert(curr);
        const aoc::vec2 top = {curr.x, curr.y - 1};
        const aoc::vec2 down = {curr.x, curr.y + 1};
        const aoc::vec2 left = {curr.x - 1, curr.y};
        const aoc::vec2 right = {curr.x + 1, curr.y};
        if (shelters.contains(curr)) {
            shelters.erase(curr);
            return distance;
        }
        for (const auto& next : std::array{top, down, left, right}) {
            if (next.y < 0 || next.y >= num_rows || next.x < 0 || next.x >= num_cols || obstacles.contains(next) ||
                visited.contains(next))
                continue;
            to_visit.push({next, distance + 1});
            visited.insert(next);
        }
    }
    return distance;
};

auto solve(std::istream& in, [[maybe_unused]] aoc::Part part) -> std::uint64_t {
    u64 total_distance = 1;
    for (const auto& grid_block : parse_input(in)) {
        // std::println("{}", parse_grid_block(grid_block));
        u64 block_distance = 0;
        const auto nr = std::ssize(grid_block);
        const auto nc = std::ssize(grid_block.front());
        auto [starts, shelters, obstacles] = parse_grid_block(grid_block);
        for (const auto& start : starts) {
            const u64 sd = shortest_distance_to_shelter(start, nr, nc, obstacles, shelters);
            block_distance += sd;
        }
        total_distance *= block_distance;
    }
    return total_distance;
}

auto main(int argc, char* argv[]) -> int { aoc::run(argc, argv, test_input, solve); }
