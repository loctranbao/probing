#include <algorithm>
#include <print>
#include <stdexcept>
#include <string_view>

namespace {

constexpr std::string_view traversal_order{"roygbv"};

constexpr std::size_t color_index(char color) {
  auto const index = traversal_order.find(color);
  if (index == std::string_view::npos) {
    throw std::invalid_argument("input contains an unsupported color");
  }
  return index;
}

constexpr std::size_t sort_priority(char color) {
  auto const index = color_index(color);
  return index == 0 ? traversal_order.size() : index;
}

constexpr std::size_t distance_between(char from, char to) {
  auto const from_index = color_index(from);
  auto const to_index = color_index(to);
  auto const distance =
      (to_index + traversal_order.size() - from_index) % traversal_order.size();
  return distance == 0 ? traversal_order.size() : distance;
}

auto solve() {
  char colors[]{
#embed "../inputs/day02.in"
  };

  std::ranges::sort(colors, [](char left, char right) {
    return sort_priority(left) > sort_priority(right);
  });

  std::size_t total_distance{0};
  char current_color = traversal_order.front();
  for (char color : colors) {
    total_distance += distance_between(current_color, color);
    current_color = color;
  }
  return total_distance;
}

} // namespace

int main() { std::println("{}", solve()); }
