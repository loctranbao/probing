#include <cassert>
#include <cstddef>
#include <cstring>
#include <print>
#include <ranges>
#include <string>
#include <vector>

namespace {} // namespace

auto solve = [] {
  static char data[]{
#embed "../inputs/day03.in"
  };

  std::vector<std::string> map;
  for (auto r : std::views::split(data, '\n')) {
    if (r.empty())
      break;
    map.emplace_back(r.begin(), r.end());
  }

  size_t N = map.size();
  int count{0};

  for (auto i = 0; i < N; ++i) {
    for (auto j = 0; j < N; ++j) {
      if (map[i][j] == '#') {
        for (auto nj = j + 1; nj < N; ++nj) {
          for (auto ni = i; ni < N; ++ni) {
            if (map[ni][nj] == '#') {
              auto dx = ni - i;
              auto dy = nj - j;
              if (i + dy >= N || j - dx < 0 || ni + dy >= N || nj - dx < 0)
                continue;
              if (map[i + dy][j - dx] == '#' && map[ni + dy][nj - dx] == '#') {
                ++count;
              }
            }
          }
        }
      }
    }
  }

  return count;
}();

int main() {

  std::println("{}", solve);

  return 0;
}