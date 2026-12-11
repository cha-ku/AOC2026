// Shared helpers for Advent of Code solutions: `import aoc;`
export module aoc;

import std;

export namespace aoc {

enum class Part { One, Two };

struct vec2 {
    int x{};
    int y{};

    auto operator<=>(const vec2&) const = default;

    auto operator+=(vec2 o) -> vec2& {
        x += o.x;
        y += o.y;
        return *this;
    }
    auto operator-=(vec2 o) -> vec2& {
        x -= o.x;
        y -= o.y;
        return *this;
    }
    auto operator*=(int k) -> vec2& {
        x *= k;
        y *= k;
        return *this;
    }

    friend auto operator+(vec2 a, vec2 b) -> vec2 { return a += b; }
    friend auto operator-(vec2 a, vec2 b) -> vec2 { return a -= b; }
    friend auto operator-(vec2 a) -> vec2 { return {-a.x, -a.y}; }
    friend auto operator*(vec2 a, int k) -> vec2 { return a *= k; }
    friend auto operator*(int k, vec2 a) -> vec2 { return a *= k; }
};

// Parses `<1|2> [input-file]`, feeds the test input or the file to `solve`,
// and prints the result. The time `solve` took goes to stderr, so the answer
// on stdout stays on its own. Returns the process exit code.
//
//   ./build/dayNN 1                 part 1 on test_input
//   ./build/dayNN 2 inputs/x.txt    part 2 on a file
template <typename Solve>
    requires std::invocable<Solve&, std::istream&, Part>
auto run(int argc, char* argv[], std::string_view test_input, Solve solve) -> int {
    auto usage = [&] {
        std::println(std::cerr, "usage: {} <1|2> [input-file]", argv[0]);
        return 1;
    };
    if (argc < 2 || argc > 3) return usage();

    std::string_view arg{argv[1]};
    if (arg != "1" && arg != "2") return usage();
    Part part = arg == "2" ? Part::Two : Part::One;

    auto timed_solve = [&](std::istream& in) {
        const auto start = std::chrono::steady_clock::now();
        const auto result = solve(in, part);
        const std::chrono::duration<double, std::milli> elapsed = std::chrono::steady_clock::now() - start;
        std::println("{}", result);
        std::println(std::cerr, "solve took {:.3f} ms", elapsed.count());
    };

    if (argc == 2) {
        std::istringstream in{std::string{test_input}};
        timed_solve(in);
    } else {
        std::ifstream file{argv[2]};
        if (!file) {
            std::println(std::cerr, "cannot open {}", argv[2]);
            return 1;
        }
        timed_solve(file);
    }
    return 0;
}

// A rectangular grid of characters, e.g.
//
//   #.###
//   .##.#
//
// Indices are signed so neighbour arithmetic like `r - 1` can go negative;
// check with `contains(r, c)` before indexing.
class Grid {
public:
    Grid() = default;
    explicit Grid(std::vector<std::string> lines) : lines_{std::move(lines)} {
        for (const auto& line : lines_) {
            if (std::ssize(line) != cols()) {
                throw std::invalid_argument("grid rows have different lengths");
            }
        }
    }

    [[nodiscard]] auto rows() const -> std::ptrdiff_t { return std::ssize(lines_); }
    [[nodiscard]] auto cols() const -> std::ptrdiff_t { return lines_.empty() ? 0 : std::ssize(lines_.front()); }

    [[nodiscard]] auto contains(std::ptrdiff_t r, std::ptrdiff_t c) const -> bool {
        return 0 <= r && r < rows() && 0 <= c && c < cols();
    }

    // grid[r, c]: unchecked, like std::vector::operator[].
    // `this auto&& self` makes one function serve both const and non-const
    // grids: it returns `const char&` for a const grid and `char&` otherwise.
    auto&& operator[](this auto&& self, std::ptrdiff_t r, std::ptrdiff_t c) {
        return self.lines_[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)];
    }

    // grid.at(r, c): throws std::out_of_range when (r, c) is outside the grid
    auto&& at(this auto&& self, std::ptrdiff_t r, std::ptrdiff_t c) {
        if (!self.contains(r, c)) throw std::out_of_range("grid index out of range");
        return self[r, c];
    }

    // One whole row, e.g. for `std::ranges::count(grid.row(r), '#')`
    [[nodiscard]] auto row(std::ptrdiff_t r) const -> std::string_view { return lines_[static_cast<std::size_t>(r)]; }

    // Prints the grid one row per line, e.g. `grid.print()` or `grid.print(std::cerr)`
    void print(std::ostream& out = std::cout) const {
        for (const auto& line : lines_) std::println(out, "{}", line);
    }

private:
    std::vector<std::string> lines_;
};

// Reads lines into a Grid, stopping at the first blank line or end of input.
// Leading blank lines are skipped, and a trailing '\r' (Windows line ending)
// is removed from each line.
auto parse_grid(std::istream& in) -> Grid {
    std::vector<std::string> lines;
    for (std::string line; std::getline(in, line);) {
        if (line.empty()) {
            break;
        }
        lines.push_back(std::move(line));
    }
    return Grid{std::move(lines)};
}

}  // namespace aoc

// vec2 hash
template <>
struct std::hash<aoc::vec2> {
    auto operator()(aoc::vec2 v) const noexcept -> std::size_t {
        return std::hash<std::uint64_t>{}((std::uint64_t{static_cast<std::uint32_t>(v.x)} << 32) |
                                          static_cast<std::uint32_t>(v.y));
    }
};

// Lets std::format / std::println print a vec2 as "(x, y)".
template <>
struct std::formatter<aoc::vec2> {
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    template <typename FormatContext>
    auto format(aoc::vec2 v, FormatContext& ctx) const {
        return std::format_to(ctx.out(), "({}, {})", v.x, v.y);
    }
};
