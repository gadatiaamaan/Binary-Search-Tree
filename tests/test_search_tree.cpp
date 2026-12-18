#include "../SearchTree.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <numeric>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

int failures = 0;

void check(bool passed, const std::string& name) {
    std::cout << (passed ? "pass  " : "FAIL  ") << name << "\n";
    failures += passed ? 0 : 1;
}

// The most levels that an AVL tree of this size can have
bool isBalanced(const SearchTree<int>& tree) {
    return tree.height() <= 1.4405 * std::log2(static_cast<double>(tree.size()) + 2) - 0.3277 + 1e-9;
}

// Compares everything that the tree reports with std::set
bool matches(const SearchTree<int>& tree, const std::set<int>& expected) {
    if (tree.size() != expected.size() || !isBalanced(tree) ||
        tree.values() != std::vector<int>(expected.begin(), expected.end())) {
        return false;
    }
    std::size_t k = 0;
    for (const int value : expected) {
        if (!tree.contains(value) || tree.countSmaller(value) != k || tree.kthSmallest(++k) != value) {
            return false;
        }
    }
    return true;
}

void testBasics() {
    SearchTree<int> tree;
    check(tree.size() == 0 && tree.height() == 0 && tree.values().empty() && !tree.contains(1), "starts empty");
    check(tree.insert(5) && tree.insert(3) && tree.insert(8), "adds values");
    check(!tree.insert(5) && tree.size() == 3, "ignores a value that is already there");
    check(tree.contains(3) && !tree.contains(4), "finds values");
    check(tree.remove(3) && !tree.contains(3) && !tree.remove(3), "removes values");
    check(tree.remove(5) && tree.remove(8) && tree.size() == 0, "can be emptied");
}

void testKthSmallest() {
    const SearchTree<int> tree({6, 17, 20, 41, 45, 52, 57, 65, 71, 76, 79, 87, 92, 95, 99});
    check(tree.kthSmallest(1) == 6 && tree.kthSmallest(3) == 20 && tree.kthSmallest(15) == 99, "finds the k-th smallest");
    check(SearchTree<int>({-5, -1, 20}).kthSmallest(2) == -1, "can return -1");
    check(tree.countSmaller(20) == 2 && tree.countSmaller(21) == 3 && tree.countSmaller(0) == 0, "counts smaller values");
    bool rejected = true;
    for (const std::size_t k : {std::size_t{0}, std::size_t{16}}) {
        try {
            tree.kthSmallest(k);
            rejected = false;
        } catch (const std::out_of_range&) {
        }
    }
    check(rejected, "rejects a position outside the tree");
}

void testBuilding() {
    check(SearchTree<int>({3, 1, 2, 3, 1}).values() == std::vector<int>({1, 2, 3}), "builds from unsorted values with repeats");
    std::vector<int> values(1023);
    std::iota(values.begin(), values.end(), 0);
    check(SearchTree<int>(values).height() == 10, "builds a tree with as few levels as possible");
}

void testBalance() {
    bool balanced = true;
    const int count = 100000;
    SearchTree<int> up;
    SearchTree<int> down;
    for (int i = 0; i < count; ++i) {
        up.insert(i);
        down.insert(-i);
    }
    balanced = isBalanced(up) && isBalanced(down);
    check(balanced, "stays balanced when values arrive in order");
    for (int i = 0; i < count - 100; ++i) {
        up.remove(i);
    }
    check(up.size() == 100 && isBalanced(up), "stays balanced when values are removed in order");
}

// Every order of adding 7 values, then removing them, reaches each kind of rotation
void testEveryOrder() {
    std::vector<int> order = {1, 2, 3, 4, 5, 6, 7};
    bool passed = true;
    do {
        SearchTree<int> tree;
        std::set<int> expected;
        for (const int value : order) {
            tree.insert(value);
            expected.insert(value);
            passed = passed && matches(tree, expected);
        }
        for (const int value : order) {
            tree.remove(value);
            expected.erase(value);
            passed = passed && matches(tree, expected);
        }
    } while (passed && std::next_permutation(order.begin(), order.end()));
    check(passed, "agrees with std::set for every order of 7 values");
}

void testRandomChanges() {
    std::mt19937 random(42);
    SearchTree<int> tree;
    std::set<int> expected;
    bool passed = true;
    for (int i = 0; i < 20000 && passed; ++i) {
        const int value = static_cast<int>(random() % 400);
        // Mostly adds, then mostly removes, so that the tree grows and shrinks
        if (random() % 10 < (i / 2000 % 2 == 0 ? 7u : 3u)) {
            passed = tree.insert(value) == expected.insert(value).second;
        } else {
            passed = tree.remove(value) == (expected.erase(value) == 1);
        }
        passed = passed && matches(tree, expected);
    }
    check(passed, "agrees with std::set after each of 20,000 random changes");
}

void testCopying() {
    SearchTree<std::string> tree({"pear", "apple", "fig"});
    SearchTree<std::string> copy = tree;
    copy.remove("fig");
    check(tree.contains("fig") && !copy.contains("fig"), "a copy is independent, and text works too");
    const SearchTree<std::string> moved = std::move(copy);
    copy = tree;
    check(moved.size() == 2 && copy.size() == 3, "a moved tree can be used again");
    tree.remove(tree.kthSmallest(2));
    check(tree.values() == std::vector<std::string>({"apple", "pear"}), "can remove a value using a reference to it");
}

void testPrinting() {
    std::ostringstream out;
    SearchTree<int>({1, 2, 3, 4, 5, 6, 7}).print(out);
    check(out.str() ==
              "    ┌── 7\n"
              "┌── 6\n"
              "│   └── 5\n"
              "4\n"
              "│   ┌── 3\n"
              "└── 2\n"
              "    └── 1\n",
          "draws the tree");
}

}  // namespace

int main() {
    testBasics();
    testKthSmallest();
    testBuilding();
    testBalance();
    testEveryOrder();
    testRandomChanges();
    testCopying();
    testPrinting();
    std::cout << (failures == 0 ? "\nAll tests passed\n" : "\nSome tests failed\n");
    return failures == 0 ? 0 : 1;
}
