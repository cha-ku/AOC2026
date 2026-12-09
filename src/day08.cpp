import std;
import aoc;

constexpr std::string_view test_input = R"(Seed: abcde
Password start: 60
Password length: 8)";

auto solve(std::istream& in, [[maybe_unused]] aoc::Part part) -> std::string {
    std::string line(std::istreambuf_iterator<char>{in}, {});
    auto values = line | std::views::split('\n') | std::views::filter([](auto&& s) { return !std::ranges::empty(s); }) |
                  std::views::transform([](auto&& s) {
                      auto sv = std::string_view(s.begin(), s.end());
                      return sv.substr(sv.find(':') + 2);
                  }) |
                  std::ranges::to<std::vector<std::string>>();
    const auto& seed = std::string(values[0]);
    const auto& start_val = std::stoi(values[1]);
    const std::uint64_t& pass_start = part == aoc::Part::One ? start_val : start_val + 100000000000000;
    const auto& pass_len = std::stoi(values[2]);
    // std::println("{} {} {}", seed, pass_start, pass_len);

    if (part == aoc::Part::One) {
        std::string generated = seed;
        int step{1};
        while (std::size(generated) < static_cast<std::size_t>(pass_start + pass_len)) {
            // std::println("{}", generated.size());
            auto tmp = generated.substr(step - 1, step);
            std::reverse(tmp.begin(), tmp.end());
            generated += tmp;
            // std::println("{} : {}", step, generated);
            ++step;
        }

        return generated.substr(pass_start - 1, pass_len);
    }

    const std::uint64_t sz{seed.size()};
    // Num of characters appended after round k, appended(k) = k * (k + 1)/2
    // the relative start position of the password rs = pass_start + pass_len - sz
    // rs = k * (k + 1)/2
    // k^2 + k - 2 * rs = 0
    // k = (-1 + sqrt(1 + 8 * rs))/2
    const auto get_step = [&sz](const auto& pos) -> std::uint64_t {
        auto k = static_cast<std::uint64_t>(std::ceil(-1 + (std::sqrt(1 + 8 * (pos - sz))) / 2));
        // correct any floating-point rounding at exact block boundaries - thanks claude
        while (sz + k * (k + 1) / 2 < pos) ++k;
        while (k > 1 && sz + (k - 1) * k / 2 >= pos) --k;
        return k;
    };
    // most number of steps to get the full password, i.e. the last character of the password
    // std::println("step {}", get_step(pass_start + pass_len));
    const auto get_char_at = [&sz, &get_step, &seed](std::uint64_t pos) -> char {
        while (pos > sz) {
            const auto step = get_step(pos);
            // each step adds a block of `step` elements
            // if num_prev is the number of all elements in previous step, i.e. when step = step-1
            const auto num_prev = (step * (step - 1) / 2) + sz;
            //
            // each new block - starts at position `step`, has length `step` [step..2*step-1] and   is reversed and is
            // written to num_prev+1,num_prev+2...num_prev+step,
            //
            // pos of ith block is pos = num_prev + i -> i = pos - num_prev
            // but since the block is reversed, ith position is 2*step-i
            pos = 2 * step - (pos - num_prev);
        }
        return seed.at(pos - 1);
    };
    // full len before step k is L = seed.size() + k * (k-1)/2
    // the offset of a position p in a newly appended block is t
    // p - t = L -> t = p - L
    // p -> pass_start to pass_start + pass_len
    std::string result;
    for (auto idx = pass_start; idx < (pass_start + pass_len); ++idx) {
        result += get_char_at(idx);
    }

    return result;
}

auto main(int argc, char* argv[]) -> int { aoc::run(argc, argv, test_input, solve); }
