#include <charconv>
#include <numeric>
#include <print>
#include <regex>
#include <string>
#include <unordered_set>
#include <vector>

using std::println;

static auto solve = []() {
  std::string input{
#embed "../inputs/day05.in"
  };
  // [1->9] [*5] [/3] [2] [0->8] [*7] [bksp] [oct] [9]
  //
  static const std::regex num_re(R"(\[([^\]]+)\])");
  auto begin = std::sregex_iterator(std::begin(input), std::end(input), num_re);
  auto end = std::sregex_iterator();

  std::vector<std::function<int(int)>> func;

  for (auto it = begin; it != end; ++it) {
    std::string str = (*it)[1];
    if (str.contains("->")) {
      char a = str[0];
      char b = str[3];

      auto replace_func = [a, b](int x) -> int {
        std::string s = std::format("{}", x);
        std::replace(s.begin(), s.end(), a, b);
        int new_x{0};
        std::from_chars(s.data(), s.data() + s.size(), new_x);
        return new_x;
      };

      func.emplace_back(replace_func);
    } else if (str.contains("*")) {
      int v{0};
      std::from_chars(str.data() + 1, str.data() + str.size(), v);

      auto multiplicate_func = [v](int x) -> int {
        int new_x{x * v};
        return new_x < 10000 ? new_x : x;
      };
      func.emplace_back(multiplicate_func);
    } else if (str.contains("/")) {
      int v{0};
      std::from_chars(str.data() + 1, str.data() + str.size(), v);

      auto divisive_func = [v](int x) -> int { return x / v; };
      func.emplace_back(divisive_func);
    } else if (str.contains("bksp")) {
      auto backspace_func = [](int x) -> int { return x / 10; };
      func.emplace_back(backspace_func);
    } else if (str.contains("oct")) {
      auto oct_func = [](int x) -> int {
        std::string s = std::format("{:o}", x);
        int new_x{0};
        std::from_chars(s.data(), s.data() + s.size(), new_x);
        return new_x < 10000 ? new_x : x;
      };
      func.emplace_back(oct_func);
    } else {
      int v{0};
      std::from_chars(str.data(), str.data() + str.size(), v);

      auto append_func = [v](int x) -> int {
        int new_x{x * 10 + v};
        return new_x < 10000 ? new_x : x;
      };
      func.emplace_back(append_func);
    }
  }

  //   func.emplace_back([](int x) -> int { return x; }); // no need for part 2

  using ll = long long;
  std::unordered_set<ll> results;

  auto dfs = [&](this auto &&self, ll x) {
    if (results.contains(x) || x >= 10000)
      return;
    results.insert(x);
    for (auto &f : func) {
      self(f(x));
    }
  };

  dfs(0);

  return std::accumulate(results.begin(), results.end(), 0);
}();

int main() {
  println("{}", solve);
  return 0;
}