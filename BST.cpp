// #include "optimization.h"
#include <iostream>
#include <vector>
#include <algorithm>

struct Node {
    int key;
    Node *left = nullptr;
    Node *right = nullptr;
    Node() = default;
    Node(int x) : key(x) {};
};

void insert(Node *cur_node, Node *new_node) {
    if (cur_node->key > new_node->key) {
        if (cur_node->left) {
            insert(cur_node->left, new_node);
        } else {
            cur_node->left = new_node;
        }
    } else if (cur_node->key < new_node->key) {
        if (cur_node->right) {
            insert(cur_node->right, new_node);
        } else {
            cur_node->right = new_node;
        }
    }
}

int lowerbound(Node *cur_node, int x, int min_val) {
    if (cur_node->key > x) {
        if (cur_node->key < min_val) {
            min_val = cur_node->key;
        }
        if (cur_node->left) {
            return lowerbound(cur_node->left, x, min_val);
        } else {
            return min_val;
        }
    } else if (cur_node->key <= x) {
        if (cur_node->right) {
            return lowerbound(cur_node->right, x, min_val);
        } else {
            return min_val;
        }
    }
    return min_val;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    std::cout.tie(NULL);

    Node root;
    std::vector<Node> nodes;
    nodes.reserve(300000);
    char type;
    int x;
    bool first_insert = true;

    while (std::cin >> type >> x) {
        if (type == '+') {
            if (first_insert) {
                root.key = x;
                first_insert = false;
                continue;
            }
            nodes.push_back({x});
            insert(&root, &nodes.back());
        } else {
            if (first_insert) {
                std::cout << 0 << '\n';
                continue;
            }
            int res = lowerbound(&root, x, 1e9);
            if (res == 1e9) {
                res = 0;
            }
            std::cout << res << '\n';
        }
    }
}