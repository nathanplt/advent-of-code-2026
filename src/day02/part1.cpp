#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>

int color_dist(char prev, char next) {
  static const std::unordered_map<char, size_t> POS_BY_COLOR = {
      {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

  if (!POS_BY_COLOR.contains(prev) || !POS_BY_COLOR.contains(next))
    throw std::invalid_argument("given char is not a valid color");
  if (POS_BY_COLOR.at(prev) < POS_BY_COLOR.at(next))
    return POS_BY_COLOR.at(next) - POS_BY_COLOR.at(prev);
  return POS_BY_COLOR.size() - POS_BY_COLOR.at(prev) + POS_BY_COLOR.at(next);
}

int total_robot_distance(std::string_view program) {
  char cur_color = 'r';
  int total_dist = 0;

  for (size_t i = 0; i < program.size(); ++i) {
    total_dist += color_dist(cur_color, program[i]);
    cur_color = program[i];
  }

  return total_dist;
}

int main() {
  std::string program;
  std::getline(std::cin, program);

  std::cout << total_robot_distance(program) << '\n';
}
