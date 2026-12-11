#include <iostream>
#include <queue>
#include <span>
#include <unordered_map>
#include <vector>

std::vector<int> get_k_most_freq(std::span<int> lst, size_t k) {
  std::unordered_map<int, int> freq_by_value;
  for (int x : lst) {
    freq_by_value[x]++;
  }

  std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>,
                      std::greater<std::pair<int, int>>>
      topk; // (freq, value)
  for (auto [x, freq] : freq_by_value) {
    topk.push({freq, x});
    if (topk.size() > k)
      topk.pop();
  }

  std::vector<int> topk_lst;
  while (!topk.empty()) {
    topk_lst.push_back(topk.top().second);
    topk.pop();
  }

  return topk_lst;
}

int main() {
  std::vector<int> ids;

  int id;
  while (std::cin >> id) {
    ids.push_back(id);
  }

  auto top3_ids = get_k_most_freq(ids, 3);
  std::cout << top3_ids[0] * top3_ids[1] * top3_ids[2] << '\n';
}
