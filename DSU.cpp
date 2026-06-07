#include <iostream>
#include <vector>

std::vector<int> parent;
std::vector<int> size;

void MakeSet(int x) {
    parent[x] = x;
    size[x] = 1;
}

int Find(int x) {
    if (parent[x] == x) {
        return x;
    }
    return parent[x] = Find(parent[x]);
}

void Unite(int x, int y) {
    x = Find(x);
    y = Find(y);
    if (x != y) {
        if (size[x] > size[y]) {
            std::swap(x, y);
        }
        parent[x] = y;
        size[y] += size[x];        
    }
}