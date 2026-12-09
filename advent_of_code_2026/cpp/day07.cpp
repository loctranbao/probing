#include <algorithm>
#include <charconv>
#include <complex>
#include <functional>
#include <print>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

using std::complex;
using std::function;
using std::println;
using std::string;
using std::string_view;
using std::unordered_map;
using std::vector;

static auto solve = []() {
  static constexpr char input[] = {
#embed "../inputs/day07.in"
      // #embed "../inputs/day07_sample.in"
  };
  constexpr string_view input_view(input, sizeof(input));

  unordered_map<string, function<complex<int>()>> func_map;

  for (auto line : std::views::split(input_view, '\n')) {
    if (line.empty())
      break;
    auto words =
        line | std::views::split(' ') | std::ranges::to<vector<string>>();
    
    if (words.size() == 4) {
      auto iter =
          words[3] | std::views::split(',') | std::views::transform([](auto r) {
            int value{0};
            std::from_chars(r.data(), r.data() + r.size(), value);
            return value;
          });

      int coordinates[2];
      for (auto && [i, x] : std::views::enumerate(iter)) {
        coordinates[i] = x;
      }
          // | std::ranges::to<vector<int>>();
      func_map[words[0]] = [a = coordinates[0], b = coordinates[1]]() {
        auto r = complex{a, b};
        return r;
      };

    } else if (words.size() == 5) {
      string related_node_1{words[4]};

      auto iter =
          words[2] | std::views::split(',') | std::views::transform([](auto r) {
            int value{0};
            int start = r[0] == '+' ? 1 : 0;
            std::from_chars(r.data() + start, r.data() + r.size(), value);
            return value;
          });

      int coordinates[2];
      for (auto && [i, x] : std::views::enumerate(iter)) {
        coordinates[i] = x;
      }

      func_map[words[0]] = [&func_map, other = related_node_1, a = coordinates[0], b = coordinates[1]]() {
        auto x = func_map[other]();
        auto r = x + complex{a, b};
        return r;
      };

    } else if (words.size() == 6) {
      func_map[words[0]] = [&func_map, a = words[3], b = words[5]]() {
        auto x = func_map[a]();
        auto y = func_map[b]();
        auto r = (x + y) / 2;
        return r;
      };
    } else {
      std::runtime_error("ill-formed data");
    }
  }
  return func_map["SHOVEL"]();
}();

int main() {
  println("{},{}", solve.real(), solve.imag());
  return 0;
}