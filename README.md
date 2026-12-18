# Binary Search Tree

[![CI](https://github.com/gadatiaamaan/Binary-Search-Tree/actions/workflows/ci.yml/badge.svg)](https://github.com/gadatiaamaan/Binary-Search-Tree/actions/workflows/ci.yml)

A self-balancing binary search tree (an AVL tree) in C++17, with a small program to explore it. It finds the k-th smallest value without visiting the whole tree, and has no dependencies.

**The short version:** the [Overview](docs/OVERVIEW.md) covers what it does and how it's built, in two minutes.

```
> add 4 2 6 1 3 5 7
> show
    ┌── 7
┌── 6
│   └── 5
4
│   ┌── 3
└── 2
    └── 1

In order: 1 2 3 4 5 6 7
Numbers: 7, levels: 3

> kth 3
Number 3 from the smallest is 3
```

The tree is drawn on its side: the root is on the left, and larger values are above smaller ones.

## Run it

You need `make` and a C++17 compiler.

```sh
make run        # build and start the program
make test       # run the tests
make sanitize   # run the tests with memory and undefined behavior checks
make leakcheck  # run the tests under Valgrind (Linux)
```

Enter `sample` to load a tree, or `help` to see every command.

## Use the tree

`SearchTree.h` is all you need. It works with any type that has the `<` operator.

```cpp
#include "SearchTree.h"

SearchTree<int> tree({41, 6, 20, 17});

tree.insert(45);
tree.remove(6);
tree.contains(20);      // true
tree.kthSmallest(1);    // 17
tree.countSmaller(41);  // 2
```

## How fast it is

| Operation | Steps |
| --- | --- |
| Add, remove, or find a value | O(log n) |
| Find the k-th smallest value | O(log n) |
| Count the values smaller than another | O(log n) |
| Build from sorted values | O(n) |
| Build from unsorted values | O(n log n) |
| List every value in order | O(n) |

## Design

- **Balancing:** a plain search tree turns into a slow list if values arrive in order. After each change, this one rotates any node whose two sides differ in height by more than one.
- **K-th smallest:** every node stores how many values are below it. Comparing k with that count shows which side to go to, so the search goes straight down.
- **Memory:** nodes are owned by `std::unique_ptr`, so they're deleted automatically.
- **Recursion is safe here:** balancing limits the depth. A tree of a million values has at most 28 levels.

## Files

| File | Contents |
| --- | --- |
| `SearchTree.h` | The tree |
| `main.cpp` | The program for exploring it |
| `tests/test_search_tree.cpp` | The tests |
