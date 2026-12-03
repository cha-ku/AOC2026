import std;
import aoc;

using i32 = std::int32_t;

constexpr std::string_view test_input = R"(#######
#######
#######
#######
#######
#######
#######)";

struct Tree {
    i32 row;
    i32 col;

    auto operator<=>(const Tree&) const = default;
};

i32 distance(const Tree& t1, const Tree& t2) {
    if (t1.row == t2.row) {
        return t1.col > t2.col ? t1.col - t2.col : t2.col - t1.col;
    }
    return t1.row > t2.row ? t1.row - t2.row : t2.row - t1.row;
}

auto solve(std::istream& in, aoc::Part part) -> std::int64_t {
    aoc::Grid grid = aoc::parse_grid(in);
    std::int64_t result{0};
    std::set<Tree> trees;
    std::vector<std::vector<Tree>> trees_by_row(static_cast<std::size_t>(grid.rows()));
    for (i32 r = 0; r < grid.rows(); ++r) {
        for (i32 c = 0; c < grid.cols(); ++c) {
            if (grid[r, c] == '#') {
                trees_by_row[r].emplace_back(r, c);
                trees.emplace(r, c);
            }
        }
    }

    for (const auto& row_trees : trees_by_row) {
        for (auto left = row_trees.begin(); left != row_trees.end(); ++left) {
            for (auto right = std::next(left); right != row_trees.end(); ++right) {
                const i32 k = distance(*left, *right);
                if (trees.contains({left->row + k, left->col}) && trees.contains({right->row + k, right->col})) {
                    ++result;
                }
            }
        }
    }
    if (part == aoc::Part::One) {
        return result;
    }
    // part 2
    std::int64_t rotated{0};
    for (const Tree& a: trees) {
        for (const Tree& b: trees) {
            if (a == b) continue;
            // AB = A->B, i.e. b-a
            const auto dr = b.row - a.row;
            const auto dc = b.col - a.col;
            // already counted those above
            if (dr == 0 || dc == 0) continue;
            // Rotate AB by 90 degrees: (dr, dc) -> (-dc, dr).
            // Adding that to both ends of AB gives the other two corners.
            //
            //   . D . .      A->B = ( dr,  dc) = (+1, +2)
            //   . . . C      A->D = (-dc,  dr) = (-2, +1)
            //   A . . .      C = B + (-dc, dr)
            //   . . B .      D = A + (-dc, dr)
            const Tree c{.row  = b.row - dc, .col = b.col + dr};
            const Tree d{.row  = a.row - dc, .col = a.col + dr};
            if (trees.contains(c) && trees.contains(d)) {
                rotated++;
            }
        }
    }
    result += rotated/4;
    return result;
}

auto main(int argc, char* argv[]) -> int {
    aoc::run(argc, argv, test_input, solve);
}
