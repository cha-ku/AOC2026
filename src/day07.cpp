import std;
import aoc;

constexpr std::string_view test_input = R"(A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B)";

struct From {
    std::string from_point;
    aoc::vec2 distance;
};

struct Between {
    std::string point_a;
    std::string point_b;
};

using PosType = std::variant<From, Between, aoc::vec2>;

constexpr std::string shovel = "SHOVEL";
constexpr std::string x = "X";
const auto to_coords = [](const std::string_view coords) -> aoc::vec2 {
    const auto comma = coords.find(',');
    const int x = std::stoi(std::string(coords.substr(0, comma)));
    const int y = std::stoi(std::string(coords.substr(comma + 1)));
    return {.x = x, .y = y};
};

static std::unordered_map<std::string, std::string> equals;
static std::map<std::pair<std::string, std::string>, std::vector<std::string>> between_pairs;
auto parse_input(std::istream& in, aoc::Part part) -> std::unordered_map<std::string, std::vector<PosType>> {
    std::unordered_map<std::string, std::vector<PosType>> parsed;
    for (std::string line; std::getline(in, line);) {
        if (line.empty()) continue;
        const auto words = line | std::views::split(' ') | std::ranges::to<std::vector<std::string>>();
        const auto& name = words[0];
        if (words[2] == "at") {
            parsed[name].push_back(to_coords(words[3]));
        } else if (words[2] == "between") {
            parsed[name].push_back(Between{.point_a = words[3], .point_b = words[5]});
            if (part == aoc::Part::Two) {
                between_pairs[std::make_pair(words[3], words[5])].push_back(name);
                between_pairs[std::make_pair(words[5], words[3])].push_back(name);
            }
        } else {
            const auto coords = to_coords(words[2]);
            parsed[name].push_back(From{.from_point = words[4], .distance = coords});
            if (part == aoc::Part::Two) {
                parsed[words[4]].push_back(From{.from_point = name, .distance = -1 * to_coords(words[2])});
                if (coords == aoc::vec2{0, 0}) {
                    equals[words[4]] = name;
                    equals[name] = words[4];
                }
            }
        }
    }
    if (part == aoc::Part::Two) {
        for (const auto& [k, v] : equals) {
            if (!parsed.contains(k)) {
                parsed[k] = parsed[v];
            } else {
                parsed[k].append_range(parsed[v]);
            }
        }
    }
    return parsed;
};

const auto handle_duplicates = [](std::unordered_map<std::string, aoc::vec2>& computed,
                                  const std::string& computed_point) -> void {
    for (const auto& [_, duplicates] : between_pairs) {
        if (auto it = std::ranges::find(duplicates, computed_point); it != duplicates.end()) {
            for (const auto& d : duplicates) {
                computed[d] = computed[computed_point];
            }
        }
    }
};

auto solve(std::istream& in, aoc::Part part) -> aoc::vec2 {
    const std::unordered_map<std::string, std::vector<PosType>>& parsed = parse_input(in, part);
    std::queue<std::string> to_visit;
    if (part == aoc::Part::One)
        to_visit.push(shovel);
    else
        to_visit.push(x);
    std::unordered_map<std::string, aoc::vec2> computed;

    while (!to_visit.empty()) {
        const auto p = to_visit.front();
        to_visit.pop();
        if (computed.contains(p)) continue;
        if (!parsed.contains(p)) {}
        for (const auto& pos_type : parsed.at(p)) {
            if (const From* f = std::get_if<From>(&pos_type)) {
                if (computed.contains(f->from_point)) {
                    const auto coords = computed.at(f->from_point);
                    computed[p] = {aoc::vec2{.x = coords.x + f->distance.x, .y = coords.y + f->distance.y}};
                    handle_duplicates(computed, p);
                    break;
                }
                to_visit.push(p);
                to_visit.push(f->from_point);
            } else if (const Between* b = std::get_if<Between>(&pos_type)) {
                if (computed.contains(b->point_a) && computed.contains(b->point_b)) {
                    const auto coords_a = computed.at(b->point_a);
                    const auto coords_b = computed.at(b->point_b);
                    computed[p] = {aoc::vec2{.x = (coords_a.x + coords_b.x) / 2, .y = (coords_a.y + coords_b.y) / 2}};
                    handle_duplicates(computed, p);
                    break;
                }
                to_visit.push(p);
                to_visit.push(b->point_a);
                to_visit.push(b->point_b);
            } else {
                computed[p] = std::get<aoc::vec2>(pos_type);
                handle_duplicates(computed, p);
            }
        }
    }
    return part == aoc::Part::One ? computed.at(shovel) : computed.at(x);
}

auto main(int argc, char* argv[]) -> int { aoc::run(argc, argv, test_input, solve); }
