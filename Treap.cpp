// #include "optimization.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

struct Node {
    int key;
    int priority;
    int size = 1;
    
    Node* right = nullptr;
    Node* left = nullptr;
    Node(int x) : key(x), priority(std::rand() % 1000000000), size(1), right(nullptr), left(nullptr) {};

    void update() {
        size = (left ? left->size : 0) + (right ? right->size : 0) + 1;
    }
};

Node* merge(Node* a, Node* b) {
    if (!a) {
        return b;
    }
    if (!b) {
        return a;
    }
    if (a->priority < b->priority) {   
        a->right = merge(a->right, b);
        a->update();
        return a;
    } else {
        b->left = merge(a, b->left);
        b->update();
        return b;
    }
}

std::pair<Node*, Node*> split(Node* tree, int pos) {
    if (!tree) {
        return {nullptr, nullptr};
    }
    int left_size = (tree->left ? tree->left->size : 0);
    if (left_size >= pos) {
        auto [L, R] = split(tree->left, pos);
        tree->left = R;
        tree->update(); 
        return {L, tree};
    } else {
        auto [L, R] = split(tree->right, pos - left_size - 1);
        tree->right = L;
        tree->update(); 
        return {tree, R};
    }
}

void insert(Node*& tree, int pos, int val) {
    auto [L, R] = split(tree, pos);
    Node* new_element = new Node(val);
    tree = merge(merge(L, new_element), R);
}

void erase(Node*& tree, int pos) {
    auto [L, R] = split(tree, pos - 1);
    auto [x, RR] = split(R, 1);
    tree = merge(L, RR);
    delete x;
}

void get_data(Node* tree, bool& first) {
    if (!tree) {
        return;
    }
    get_data(tree->left, first);
    if (!first) {
        std::cout << ' ';
    }
    first = false;
    std::cout << tree->key;
    get_data(tree->right, first);
}


int main() {
    std::srand(std::time(nullptr)); 
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    std::cout.tie(NULL);

    int n, m;

    std::cin >> n >> m;

    Node* root = nullptr;

    for (int i = 0; i < n; i++) {
        int x;
        std::cin >> x;
        if (!root) {
            root = new Node(x);
        } else {
            insert(root, i, x);
        }
    }

    for(int i = 0; i < m; i++) {
        std::string type;
        std::cin >> type;

        if (type == "del") {
            int x;
            std::cin >> x;
            erase(root, x);
        } else {
            int x, pos;
            std::cin >> pos >> x;
            insert(root, pos, x);
        }
    }

    int global_size = (root ? root->size : 0);
    std::cout << global_size << '\n';
    bool first = true;
    get_data(root, first);
    std::cout << '\n';

}

