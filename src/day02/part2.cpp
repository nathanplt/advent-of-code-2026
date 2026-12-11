#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>

static const std::string COLORS = "roygbv";

static const std::unordered_map<char, std::size_t> POS_BY_COLOR = {
    {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

int color_dist(char prev, char next) {
  if (!POS_BY_COLOR.contains(prev) || !POS_BY_COLOR.contains(next))
    throw std::invalid_argument("given char is not a valid color");
  if (POS_BY_COLOR.at(prev) < POS_BY_COLOR.at(next))
    return POS_BY_COLOR.at(next) - POS_BY_COLOR.at(prev);
  return POS_BY_COLOR.size() - POS_BY_COLOR.at(prev) + POS_BY_COLOR.at(next);
}

int total_robot_distance(std::string_view program) {
  char cur_color = 'r';
  int total_dist = 0;

  for (std::size_t i = 0; i < program.size(); ++i) {
    total_dist += color_dist(cur_color, program[i]);
    cur_color = program[i];
  }

  return total_dist;
}

char opt_next_color(char cur_color,
                    const std::unordered_map<char, int> &freq_by_color) {
  if (!POS_BY_COLOR.contains(cur_color))
    throw std::invalid_argument("given char is not a valid color");
  if (freq_by_color.empty())
    throw std::invalid_argument(
        "no possible char because all colors are used up");

  int cur_candidate = POS_BY_COLOR.at(cur_color);
  while (!freq_by_color.contains(COLORS[cur_candidate])) {
    if (cur_candidate == 0) {
      cur_candidate = COLORS.size() - 1;
    } else {
      --cur_candidate;
    }
  }

  return COLORS[cur_candidate];
}

int max_robot_distance(std::string_view program) {
  std::unordered_map<char, int> freq_by_color;
  for (char c : program) {
    freq_by_color[c]++;
  }

  std::string opt_program = "";
  char cur_color = 'r';

  for (std::size_t i = 0; i < program.size(); ++i) {
    auto choice = opt_next_color(cur_color, freq_by_color);
    opt_program += choice;
    cur_color = choice;
    if (--freq_by_color[choice] == 0)
      freq_by_color.erase(choice);
  }

  return total_robot_distance(opt_program);
}

int main() {
  std::string program;
  std::getline(std::cin, program);

  std::cout << max_robot_distance(program) << '\n';
}
