import std;
import aoc;

constexpr std::string_view test_input = R"(..........
.|.F..|...
..|....-..
...L.F-..J
L...#...-.
.....-...|
..7#L..|..
|.........
..||..-.-.
..........)";

using u64 = std::uint64_t;

// Returns the grid, with the four corner '.' tiles already filled in, and the remaining '.' tiles
auto parse_input(std::istream& in) -> std::tuple<aoc::Grid, std::deque<aoc::vec2>, u64> {
    std::deque<aoc::vec2> damaged;
    const aoc::Grid orig_grid = aoc::parse_grid(in);
    aoc::Grid grid = orig_grid;
    /*
    std::println();
    grid.print();
    std::println();
    */
    u64 total_traces{0};
    for (std::ptrdiff_t r = 0; r < orig_grid.rows(); ++r) {
        const std::string_view row = orig_grid.row(r);
        for (std::size_t c = 0; c < row.size(); ++c) {
            const auto r_ = static_cast<int>(r);
            const auto c_ = static_cast<int>(c);
            if (row[c] == '.') {
                if (c == 0 && r == 0) {
                    grid[r, c] = 'F';
                } else if (c == row.size() - 1 && r == 0) {
                    grid[r, c] = '7';
                } else if (c == 0 && r == grid.rows() - 1) {
                    grid[r, c] = 'L';
                } else if (c == row.size() - 1 && r == grid.rows() - 1) {
                    grid[r, c] = 'J';
                } else {
                    damaged.push_back({.x = c_, .y = r_});
                }
            }
            if (row[c] != '#') {
                ++total_traces;
            }
        }
    }
    return {grid, damaged, total_traces};
}

auto solve(std::istream& in, [[maybe_unused]] aoc::Part part) -> std::uint64_t {
    auto [grid, damaged, total_traces] = parse_input(in);

    enum class Direction : std::size_t { Left = 0, Right, Top, Down };
    std::size_t failures = 0;
    // '-' is placed if left is '-' || 'F' || 'L' (Left) and right is '-' || '7' || 'J' (Right)
    // '|' is placed if top is '|' || 'F' || '7' (Top) and down is '|' || 'L' || 'J' (Down)
    //
    // 'F' is placed if right is '-' || '7' || 'J' (Right) and down is '|' || 'L' || 'J' (Down)
    // '7' is placed if left is '-' || 'F' || 'L' (Left) and down is '|' || 'L' || 'J' (Down)
    // 'L' is placed if top is '|' || 'F' || '7' (Top) and right is '-' || 'J' || '7' (Right)
    // 'J' is placed if top is '|' || 'F' || '7' (Top) and left is '-' || 'F' || 'L' (Left)
    const auto suitable_neighbour = [&](const aoc::vec2& nbr, Direction dir) -> bool {
        if (!grid.contains(nbr.y, nbr.x)) return false;
        const char t = grid[nbr.y, nbr.x];
        switch (dir) {
        case Direction::Left:
            return t == '-' || t == 'F' || t == 'L';
        case Direction::Right:
            return t == '-' || t == 'J' || t == '7';
        case Direction::Top:
            return t == '|' || t == '7' || t == 'F';
        case Direction::Down:
            return t == '|' || t == 'L' || t == 'J';
        }
        return false;
    };

    // A position if it's neighbour in the same direction has the right shape or the position is '.'
    const auto suitable = [&](const aoc::vec2& nbr, Direction dir) -> bool {
        return suitable_neighbour(nbr, dir) || (grid.contains(nbr.y, nbr.x) && grid[nbr.y, nbr.x] == '.');
    };
    while (!damaged.empty() && failures < damaged.size()) {
        auto d = damaged.front();
        damaged.pop_front();

        const aoc::vec2 left = {d.x - 1, d.y};
        const aoc::vec2 right = {d.x + 1, d.y};
        const aoc::vec2 top = {d.x, d.y - 1};
        const aoc::vec2 down = {d.x, d.y + 1};
        bool grid_modified = false;
        if (suitable_neighbour(left, Direction::Left) && suitable_neighbour(right, Direction::Right)) {
            grid[d.y, d.x] = '-';
            grid_modified = true;
        } else if (suitable_neighbour(top, Direction::Top) && suitable_neighbour(down, Direction::Down)) {
            grid[d.y, d.x] = '|';
            grid_modified = true;
        } else if (suitable_neighbour(right, Direction::Right) && suitable_neighbour(down, Direction::Down)) {
            grid[d.y, d.x] = 'F';
            grid_modified = true;
        } else if (suitable_neighbour(left, Direction::Left) && suitable_neighbour(down, Direction::Down)) {
            grid[d.y, d.x] = '7';
            grid_modified = true;
        } else if (suitable_neighbour(right, Direction::Right) && suitable_neighbour(top, Direction::Top)) {
            grid[d.y, d.x] = 'L';
            grid_modified = true;
        } else if (suitable_neighbour(left, Direction::Left) && suitable_neighbour(top, Direction::Top)) {
            grid[d.y, d.x] = 'J';
            grid_modified = true;
        }

        const bool suitable_l = suitable(left, Direction::Left);
        const bool suitable_r = suitable(right, Direction::Right);
        const bool suitable_t = suitable(top, Direction::Top);
        const bool suitable_d = suitable(down, Direction::Down);
        if (!grid_modified) {
            if (suitable_t && suitable_d && !suitable_l && !suitable_r) {
                grid[d.y, d.x] = '|';
                grid_modified = true;
            } else if (suitable_l && suitable_r && !suitable_t && !suitable_d) {
                grid[d.y, d.x] = '-';
                grid_modified = true;
            } else if (suitable_r && suitable_d && !suitable_l && !suitable_t) {
                grid[d.y, d.x] = 'F';
                grid_modified = true;
            } else if (suitable_l && suitable_d && !suitable_r && !suitable_t) {
                grid[d.y, d.x] = '7';
                grid_modified = true;
            } else if (suitable_r && suitable_t && !suitable_l && !suitable_d) {
                grid[d.y, d.x] = 'L';
                grid_modified = true;
            } else if (suitable_l && suitable_t && !suitable_r && !suitable_d) {
                grid[d.y, d.x] = 'J';
                grid_modified = true;
            }
        }

        if (grid_modified) {
            failures = 0;
        } else {
            failures++;
            damaged.push_back(d);
        }
    }
    /*
    std::println();
    grid.print();
    std::println();
    */
    const auto calculate_time_to_print = [](aoc::Grid grid) -> u64 {
        const std::unordered_map<char, u64> time_to_print{
            {'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13},
        };
        const auto row_size = static_cast<std::size_t>(grid.rows());
        const auto col_size = static_cast<std::size_t>(grid.row(0).size());
        u64 result{0};
        for (std::size_t r = 0; r < row_size; ++r) {
            for (std::size_t c = 0; c < col_size; ++c) {
                const auto t = grid[r, c];
                if (time_to_print.contains(t)) result += (1 + r + 1000 * c) * time_to_print.at(t);
            }
        }
        return result;
    };
    if (part == aoc::Part::One) return calculate_time_to_print(grid);
    /*
      F7F-.....7
      |||F..|L..
      ..||FJL-..
      ...LJF-..J
      L..7#L..-7
      F..JF-.F7|
      |F7#L..|||
      |||F...JLJ
      ||||..---7
      LJLJL----J
      to
      F7F-7F7F-7
      |||FJ||L7|
      ||||FJL-J|
      |LJLJF---J
      L--7#L---7
      F--JF-7F7|
      |F7#L7||||
      |||F7|LJLJ
      |||||L---7
      LJLJL----J
    */

    // Find what characters are possible,
    //      place character in grid at pos
    //      repeat for next trace in damaged
    // if run into a loop, go back to the next possible character

    // A shape is possible if both of its directions are suitable, and neither of the
    // other two neighbours points into `pos` (suitable_neighbour), since it would be left hanging
    const auto possible_shapes = [&](const aoc::vec2& pos) -> std::vector<char> {
        const aoc::vec2 left = {pos.x - 1, pos.y};
        const aoc::vec2 right = {pos.x + 1, pos.y};
        const aoc::vec2 top = {pos.x, pos.y - 1};
        const aoc::vec2 down = {pos.x, pos.y + 1};
        const bool suitable_l = suitable(left, Direction::Left);
        const bool suitable_r = suitable(right, Direction::Right);
        const bool suitable_t = suitable(top, Direction::Top);
        const bool suitable_d = suitable(down, Direction::Down);
        const bool in_l = suitable_neighbour(left, Direction::Left);
        const bool in_r = suitable_neighbour(right, Direction::Right);
        const bool in_t = suitable_neighbour(top, Direction::Top);
        const bool in_d = suitable_neighbour(down, Direction::Down);

        std::vector<char> possible;
        if (suitable_t && suitable_d && !in_l && !in_r) possible.push_back('|');
        if (suitable_l && suitable_r && !in_t && !in_d) possible.push_back('-');
        if (suitable_r && suitable_d && !in_l && !in_t) possible.push_back('F');
        if (suitable_l && suitable_d && !in_r && !in_t) possible.push_back('7');
        if (suitable_r && suitable_t && !in_l && !in_d) possible.push_back('L');
        if (suitable_l && suitable_t && !in_r && !in_d) possible.push_back('J');
        return possible;
    };

    // The two positions a shape at `p` connects to
    const auto connections = [](char shape, const aoc::vec2& p) -> std::array<aoc::vec2, 2> {
        const aoc::vec2 left = {p.x - 1, p.y};
        const aoc::vec2 right = {p.x + 1, p.y};
        const aoc::vec2 top = {p.x, p.y - 1};
        const aoc::vec2 down = {p.x, p.y + 1};
        switch (shape) {
        case '|':
            return {top, down};
        case '-':
            return {left, right};
        case 'F':
            return {right, down};
        case '7':
            return {left, down};
        case 'L':
            return {right, top};
        default:  // 'J'
            return {left, top};
        }
    };

    // Follows the traces from `start`. Returns the loop's length if they lead back to `start`,
    // or 0 if they run into a '.' (or anything else) first.
    const auto loop_length = [&](const aoc::vec2& start) -> std::size_t {
        aoc::vec2 prev = start;
        aoc::vec2 cur = connections(grid[start.y, start.x], start)[0];
        std::size_t length = 1;
        while (cur != start) {
            if (!grid.contains(cur.y, cur.x) || length > total_traces) return 0;
            const char t = grid[cur.y, cur.x];
            if (t == '.' || t == '#') return 0;
            const auto [a, b] = connections(t, cur);
            const aoc::vec2 next = a == prev ? b : a;
            prev = cur;
            cur = next;
            ++length;
        }
        return length;
    };

    // Damaged positions part 1 couldn't deduce, and the ones given a shape so far
    const std::vector<aoc::vec2> to_fill(damaged.begin(), damaged.end());
    std::unordered_set<aoc::vec2> placed;

    // Tries each possible shape at the next damaged position and recurses.
    // Closing a loop that doesn't cover every trace means a wrong choice, so undo it and try the next shape.
    const auto fill = [&](this const auto& self) -> bool {
        const auto it = std::ranges::find_if(to_fill, [&](const aoc::vec2& p) { return !placed.contains(p); });
        if (it == to_fill.end()) return false;
        const aoc::vec2 pos = *it;
        for (const char shape : possible_shapes(pos)) {
            grid[pos.y, pos.x] = shape;
            placed.insert(pos);
            const std::size_t length = loop_length(pos);
            if (length == total_traces) return true;
            if (length == 0 && self()) return true;
            placed.erase(pos);
            grid[pos.y, pos.x] = '.';
        }
        return false;
    };

    if (!fill()) {
        std::println(std::cerr, "no single loop found");
        return 0;
    }
    return calculate_time_to_print(grid);
}

auto main(int argc, char* argv[]) -> int { aoc::run(argc, argv, test_input, solve); }
