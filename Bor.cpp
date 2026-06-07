#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

struct BorNode {
  std::unordered_map<char, std::unique_ptr<BorNode>> next_letters;
  int cur_index;
};

BorNode &build_bor(const std::string &text) {
  static BorNode root;
  root.cur_index = -1;
  int n = text.size();

  for (int j = 0; j < n; j++) {
    BorNode *cur_node = &root;
    for (int i = j; i < n; i++) {
      std::unordered_map<char, std::unique_ptr<BorNode>> &my_map =
          cur_node->next_letters;
      char cur_symbol = text[i];
      if (my_map.find(cur_symbol) != my_map.end()) {
        cur_node = my_map[cur_symbol].get();
        continue;
      }
      auto new_node = std::make_unique<BorNode>();
      new_node->cur_index = i;
      my_map[cur_symbol] = std::move(new_node);
      cur_node = my_map[cur_symbol].get();
    }
  }
  return root;
}

bool find_word(const BorNode &root, const std::string &word) {
  const BorNode *cur_node = &root;
  int cur_index = 0;
  while (cur_index != word.size() && cur_node->next_letters.find(word[cur_index]) != cur_node->next_letters.end()) {
    cur_node = cur_node->next_letters.find(word[cur_index])->second.get();
    ++cur_index;
  }
  bool result = (cur_index == word.size()) ? true : false;
  return result;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(NULL);
  std::cout.tie(NULL);

  std::string text;
  std::cin >> text;

  text += "$";

  BorNode &root = build_bor(text);

  int m;
  std::cin >> m;

  for (int i = 0; i < m; i++) {
    std::string word;
    std::cin >> word;

    if (find_word(root, word)) {
      std::cout << "Yes\n";

    } else {
      std::cout << "No\n";
    }
  }
}
