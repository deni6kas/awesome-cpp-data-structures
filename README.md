# awesome-cpp-data-structures

A curated collection of custom C++ data structure implementations that demonstrate low-level container design and algorithmic thinking

## Implementations

- `BST.cpp` — standard binary search tree with insertion and lower bound traversal.
- `OrderStatisticBST.cpp` — BST augmented with subtree sizes for order-statistic selection.
- `Treap.cpp` — randomized balanced binary search tree using merge and split operations.
- `DSU.cpp` — disjoint set union with path compression and union by size.
- `Trie.cpp` — dynamic trie using `std::unordered_map` for branching.
- `Bor.cpp` — Bor/Trie structure for substring search and prefix queries.

## Features

- Modern C++20 implementation.
- Minimal STL dependency.
- Example entry points for each data structure.
- Static library target for reusable DSU logic.

## Build

```bash
cd awesome-cpp-data-structures
mkdir build
cd build
cmake ..
cmake --build .
```

## Run

After building, run one of the executables from `build`:

```bash
./BST
./OrderStatisticBST
./Treap
./Trie
./Bor
```

## Notes

This repository is intended for GitHub publication as a showcase of data structure design and C++ programming skills
