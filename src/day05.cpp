import std;
import aoc;

constexpr std::string_view test_input = R"([9] [*9] [/2] [1->9] [oct] [bksp])";

struct Number { std::int64_t value; };
struct Multiply { std::int64_t by; };
struct Divide { std::int64_t by; };
struct Replace { std::int64_t from; std::int64_t to; };
struct Octal {};
struct Backspace {};

using Op = std::variant<Number, Multiply, Divide, Replace, Octal, Backspace>;

auto to_int(std::string_view s) -> std::int64_t {
    std::int64_t value{};
    const auto [end, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
    if (ec != std::errc{} || end != s.data() + s.size()) {
        throw std::invalid_argument(std::format("not a number: '{}'", s));
    }
    return value;
}

auto parse_op(std::string_view token) -> Op {
    if (token.empty()) throw std::invalid_argument("empty token []");
    if (token.front() == '*') return Multiply{.by = to_int(token.substr(1))};
    if (token.front() == '/') return Divide{.by = to_int(token.substr(1))};
    if (const auto arrow = token.find("->"); arrow != std::string_view::npos) {
        return Replace{.from = to_int(token.substr(0, arrow)), .to = to_int(token.substr(arrow + 2))};
    }
    if (std::ranges::all_of(token, [](char c) { return std::isdigit(static_cast<unsigned char>(c)); })) {
        return Number{.value = to_int(token)};
    }
    if (const auto oct = token.find("oct"); oct != std::string_view::npos) {
        return Octal{};
    }
    if (const auto bksp = token.find("bksp"); bksp != std::string_view::npos) {
        return Backspace{};
    }
    return {};
}

auto parse_ops(std::istream& in) -> std::vector<Op> {
    const std::string text(std::istreambuf_iterator<char>{in}, {});
    std::vector<Op> ops;
    for (std::size_t pos = text.find('['); pos != std::string::npos; pos = text.find('[', pos)) {
        const auto close = text.find(']', pos);
        if (close == std::string::npos) throw std::invalid_argument("unclosed '['");
        const auto op = parse_op(std::string_view{text}.substr(pos + 1, close - pos - 1));
        ops.push_back(op);
        pos = close + 1;
    }
    return ops;
}

template <class... Ts>
struct overloaded : Ts... {       // inherit from every lambda type
    using Ts::operator()...;      // bring all their operator()s into one scope
};

const auto replace_digit = [](const std::int64_t number, const std::int64_t from, const std::int64_t to) -> std::int64_t
{
    auto str_num = std::to_string(number);
    const char from_ = from + '0';
    const char to_ = to + '0';
    std::replace(str_num.begin(), str_num.end(), from_, to_);
    return std::stoll(str_num);
};

const auto to_octal = [](std::int64_t num) -> std::int64_t {
    std::int64_t result{0};
    std::int64_t mult{1};
    while (num > 0) {
        result += mult * (num % 8);
        num /= 8;
        mult *= 10;
    }
    return result;
};

// <Number, Multiply, Divide, Replace, Octal, Backspace>;
auto compute(std::int64_t result, Op op) -> std::int64_t {
    return std::visit(overloaded{
            [=](const Number& n) { return result * 10 + n.value ; },
            [=](const Multiply& m) { return result * m.by; },
            [=](const Divide& d) { return result / d.by; },
            [=](const Replace& d) { return replace_digit(result, d.from, d.to); },
            [=](const Octal&) { return to_octal(result); },
            [=](const Backspace&) { return result / 10; },
            }, op);
}

auto solve(std::istream& in, aoc::Part part) -> std::int64_t {
    const auto buttons = parse_ops(in);
    std::unordered_set<std::int64_t> seen{0};
    std::vector<std::int64_t> current_seen{0};
    static constexpr std::int64_t max_screen_limit = 9999;
    const std::size_t num_presses = part == aoc::Part::One ? 3 : std::numeric_limits<std::size_t>::max();
    for (std::size_t press = 0; press < num_presses && !current_seen.empty(); ++press) {
        std::vector<std::int64_t> next_round;
        for (const auto curr : current_seen) {
            for (const auto& button: buttons) {
                const auto screen = compute(curr, button);
                if (part == aoc::Part::Two && screen > max_screen_limit)
                    continue;
                if (!seen.contains(screen)) {
                    seen.insert(screen);
                    next_round.push_back(screen);
                }
            }
        }
        current_seen = std::move(next_round);
    }
    return std::ranges::fold_left(seen, std::int64_t{0}, std::plus{});
}

auto main(int argc, char* argv[]) -> int {
    aoc::run(argc, argv, test_input, solve);
}
