// Shared helpers for Advent of Code solutions: `import aoc;`
export module aoc;

import std;

export namespace aoc {

enum class Part { One, Two };

// Parses `<1|2> [input-file]`, feeds the test input or the file to `solve`,
// and prints the result. Returns the process exit code.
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

    if (argc == 2) {
        std::istringstream in{std::string{test_input}};
        std::println("{}", solve(in, part));
    } else {
        std::ifstream file{argv[2]};
        if (!file) {
            std::println(std::cerr, "cannot open {}", argv[2]);
            return 1;
        }
        std::println("{}", solve(file, part));
    }
    return 0;
}

}  // namespace aoc
