import std;
import aoc;

constexpr std::string_view test_input = R"(roygbvroygbvroygbv)";

auto solve(std::istream& in, aoc::Part part) -> std::int64_t {
    constexpr std::string_view waypoints = R"(roygbv)";
    constexpr auto n = std::ssize(waypoints);
    const auto calculate_total_distance = [&waypoints](const std::span<char>& vec){
        std::int64_t distance{0};
        char start = 'r';
        for (const char& w : vec) {
            if (w == start) {
                distance += waypoints.size();
            }
            else {
                const auto start_it = std::ranges::find(waypoints, start);
                const auto it = std::ranges::find(waypoints, w);
                const auto dist = std::ranges::distance(start_it, it);
                distance += (dist + n) % n;
            }
            start = w;
        }
        return distance;
    };
    std::int64_t result{0};
    if (part == aoc::Part::One) {
        std::vector vec = std::views::istream<char>(in) | std::ranges::to<std::vector>();
        result = calculate_total_distance(vec);
    }
    else {
        std::string input = std::views::istream<char>(in) | std::ranges::to<std::string>();
        // Go from left to right so that we get the largest distance between waypoints
        // group all r -> v -> b -> g -> y -> o
        std::unordered_map<char, int> counts;
        for (const auto& ch : input) {
            counts[ch] += 1;
        }
        std::string tmp;
        for (const auto& ch : {'r', 'v', 'b', 'g', 'y', 'o'}) {
            tmp += std::string(counts[ch], ch);
        }

        //std::println("{}", tmp);
        result = calculate_total_distance(tmp);
    }
    return result;
}

auto main(int argc, char* argv[]) -> int {
    aoc::run(argc, argv, test_input, solve);
}
