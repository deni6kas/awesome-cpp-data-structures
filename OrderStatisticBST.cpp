// #include "optimization.h"
#include <iostream>
#include <algorithm>
#include <vector>

struct Node {
    int key;
    int size = 1;
    Node* left = nullptr;
    Node* right = nullptr;
    Node() = default;
    Node(int x) : key(x), size(1) {};

    void update() {
        int left_size = (left ? left->size : 0);
        int right_size = (right ? right->size : 0);
        size = left_size + right_size + 1;
    }
};

void insert(Node* cur_node, Node* new_node) {
    if (cur_node->key < new_node->key) {
        if (cur_node->right) {
            insert(cur_node->right, new_node);
        } else {
            cur_node->right = new_node;
        }
    } else if (cur_node->key > new_node->key) {
        if (cur_node->left) {
            insert(cur_node->left, new_node);
        } else {
            cur_node->left = new_node;
        }
    }
    cur_node->update();
}

int get_k(Node *cur_node, int cur_k) {
    int left_size = (cur_node->left ? cur_node->left->size : 0);
    // int right_size = (cur_node->right ? cur_node->right->size : 0);
    if (left_size == cur_k) {
        return cur_node->key;
    } else if (left_size > cur_k) {
        return get_k(cur_node->left, cur_k);
    } else {
        return get_k(cur_node->right, cur_k - left_size - 1);
    }
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    std::cout.tie(NULL);

    Node root;
    std::vector<Node> nodes;
    nodes.reserve(300000);
    bool first_insert = true;

    char type;
    int x;

    while (std::cin >> type >> x) {
        if (type == '+') {
            if (first_insert){
                root.key = x;
                first_insert = false;
                continue;
            }        
            nodes.push_back({x});
            insert(&root, &nodes.back());
        } else {
            int res = get_k(&root, x - 1);
            std::cout << res << '\n';
        }
    }


    // std::cout << root.key << ' ' << root.size << '\n';
    // for (auto node : nodes) {
    //     std::cout << node.key << ' ' << node.size << '\n';
    // }
}