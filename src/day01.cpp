import std;
import aoc;

constexpr std::string_view test_input = R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76)";

auto solve(std::istream& in, aoc::Part part) -> std::int64_t {
    auto vec = std::views::istream<int>(in) | std::ranges::to<std::vector>();
    std::unordered_map<int, int> freq;
    for (const auto& v : vec) {
        ++freq[v];
    }
    auto byCount = freq | std::ranges::to<std::vector<std::pair<int, int>>>();
    if (part == aoc::Part::One)
        std::ranges::sort(byCount, std::ranges::greater{}, &std::pair<int, int>::second);
    else
        std::ranges::sort(byCount, std::ranges::less{}, &std::pair<int, int>::second);
    std::int64_t result = 1;
    for (auto [val, n] : byCount | std::views::take(3)) {
        result *= val;
    }
    return result;
}

auto main(int argc, char* argv[]) -> int {
    aoc::run(argc, argv, test_input, solve);
}
