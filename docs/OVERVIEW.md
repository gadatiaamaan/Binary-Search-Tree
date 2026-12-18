# Binary Search Tree at a Glance

**A data structure that keeps values in order and finds any of them quickly, even when there are millions. Written from scratch in C++17, with a program to see it work.**

---

## In plain terms

Finding a name in an unsorted list means checking every entry. If the list is in order, you can open it in the middle and rule out half at once. A binary search tree works the same way, and also makes it quick to add and remove entries.

There is a catch: a simple tree becomes lopsided if entries arrive in order, and then it's no faster than the unsorted list. This one rearranges itself after every change, so it stays fast.

The program lets you:

- **Build a tree** by adding and removing numbers.
- **See it:** draw the tree and watch it rebalance.
- **Ask questions:** is this number there, how many are smaller, and what is the 3rd smallest?

## For engineers

A templated **AVL tree** in a single **C++17** header, extended with subtree sizes.

- **Logarithmic operations:** insert, remove, find, k-th smallest, and rank all take O(log n) steps.
- **Order statistics:** each node stores the size of its subtree, so finding the k-th smallest value follows one path down the tree.
- **Automatic memory management:** nodes are held by `std::unique_ptr`. Trees can be copied and moved safely.
- **Works with any ordered type:** values only need the `<` operator.
- **Tested against the standard library:** the tree is compared with `std::set` after each of 20,000 random changes, and for every possible order of adding and removing seven values.

---

## A two-minute tour

Start it with `make run`, then try these in order:

| Enter | What it shows |
|---|---|
| `add 1 2 3 4 5 6 7` | Numbers added in order, the worst case for a simple tree |
| `show` | A balanced tree with 3 levels. Without balancing, it would have 7 |
| `kth 3` | The 3rd smallest number |
| `find 5` | Whether a number is there, and how many are smaller |
| `remove 4` then `show` | The root is replaced, and the tree stays in order |
| `sample` | A tree of 15 numbers |

---

## Questions and answers

**Why balance the tree?**
Adding a million numbers in order to a simple tree makes it a million levels deep. This one has at most 28 levels for a million values, whatever order they arrive in.

**How does it find the k-th smallest value so quickly?**
Each node knows how many values are below it. If the left side holds 10 values, the node itself is the 11th smallest. For a smaller k, go left. For a larger one, subtract 11 and go right.

**What were the hardest problems?**
- **Removing a value with two children.** The next larger value has to take its place, and every node on the path to it may need rebalancing.
- **Keeping heights and sizes right.** Each rotation changes both for two nodes, and they must be updated from the bottom up. One mistake gives wrong answers much later, which is why the tests check everything after every change.

**Why not use `std::set`?**
In most programs, I would. `std::set` can't find the k-th smallest value without stepping through the values, though, and building a tree is the best way to understand how it works.

**Why rebuild it?**
The first version built a tree from 15 fixed numbers. It couldn't add, remove, or search, and it never freed its memory. It used -1 to mean "not found", so it couldn't handle a tree that contained -1.

**What are its limits?**
Each value is stored once, so repeats are ignored. It isn't safe to change from several threads at once.

---

## Key facts

| | |
|---|---|
| **Stack** | C++17 and Make, with no other dependencies |
| **Data structure** | AVL tree with subtree sizes |
| **Speed** | O(log n) to add, remove, find, or get the k-th smallest |
| **Tests** | 20 checks, including comparisons with `std::set`: `make test` |
| **Setup** | One command: `make run` |

## Links

- **Source code:** [github.com/gadatiaamaan/Binary-Search-Tree](https://github.com/gadatiaamaan/Binary-Search-Tree)
- **Run it, and use the tree in your own code:** [README.md](../README.md)
