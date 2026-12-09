#include <print>
#include <ranges>

auto min_instruction(auto &line) -> int {
  for (int len = 1; len <= line.size(); ++len) {
    bool valid_len{true};
    for (int pos = 0; pos < line.size() / len; ++pos) {
      char stride = '?';
      for (int c_pos{pos}; c_pos < line.size(); c_pos += len) {
        if (line[c_pos] != '?') {
          if (stride == '?')
            stride = line[c_pos];
          else if (line[c_pos] != stride) {
            valid_len = false;
            break;
          }
        }
      }
      if (!valid_len)
        break;
    }
    if (valid_len)
      return len;
  }
  return line.size();
}

static auto solve = []() {
  constexpr static char input[]{
#embed "../inputs/day04.in"
  };

  std::string line;
  for (auto r : std::views::split(input, '\n')) {
    if (r.empty())
      break;
    line.append(r.data(), r.size());
  }
  int sum = min_instruction(line);
  return sum;
}();

int main() {
  std::println("{}", solve);

  return 0;
}