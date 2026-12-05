import std;
import aoc;

constexpr std::string_view test_input = R"(rro??
?g
?g???
??r?????
??g?
??
yy?v?o
???v
b?g??
?y??v?or
????r?o
??
?????
?r??v?r
)";

constexpr std::string_view colours = "roygbv";

auto count_unique_colours(std::string_view sv) -> std::size_t {
    std::bitset<colours.size()> seen;
    for (char c : sv) {
        if (const auto i = colours.find(c); i != std::string_view::npos)
            seen.set(i);
    }
    return seen.count();
}

auto shortest_sequence_length(std::string_view code) -> std::size_t {
    for (auto chunk_size = std::max<std::size_t>(1, count_unique_colours(code)); chunk_size < code.size(); ++chunk_size) {
        bool chunk_found = true;
        for (std::size_t start = 0; start < chunk_size; ++start) {
            auto column = code
                | std::views::drop(start)
                | std::views::stride(chunk_size)
                | std::views::filter([](char c) { return c != '?'; });
            const auto first = column.begin();
            if (!std::ranges::all_of(column, [&](char c) { return c == *first; })) {
                chunk_found = false;
                break;
            }
        }
        if (chunk_found) return chunk_size;
    }
    return code.size();
}

auto solve(std::istream& in, aoc::Part part) -> std::int64_t {
    std::int64_t result{0};
    if (part == aoc::Part::One) {
        for (std::string line; std::getline(in, line);) {
            if (line.empty()) continue;
            result += static_cast<std::int64_t>(shortest_sequence_length(line));
        }
    } else {
        const std::string code = std::views::istream<char>(in) | std::ranges::to<std::string>();
        result = static_cast<std::int64_t>(shortest_sequence_length(code));
    }
    return result;
}

auto main(int argc, char* argv[]) -> int {
    aoc::run(argc, argv, test_input, solve);
}
