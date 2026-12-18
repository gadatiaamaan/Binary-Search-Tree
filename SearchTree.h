#ifndef SEARCH_TREE_H
#define SEARCH_TREE_H

#include <algorithm>
#include <cstddef>
#include <memory>
#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// A set of values kept in order by a self-balancing binary search tree (an AVL
// tree). Adding a value that is already there has no effect.
//
// In every node, the heights of the two sides differ by at most one. That keeps
// the tree shallow, so adding, removing, searching, and finding the k-th
// smallest value all take O(log n) steps, whatever order the values arrive in.
//
// Values only need the < operator.
template <typename T>
class SearchTree {
public:
    SearchTree() = default;

    // Builds a balanced tree from values in any order
    explicit SearchTree(std::vector<T> values) {
        std::sort(values.begin(), values.end());
        const auto same = [](const T& left, const T& right) { return !(left < right); };
        values.erase(std::unique(values.begin(), values.end(), same), values.end());
        root_ = build(values, 0, values.size());
    }

    SearchTree(const SearchTree& other) : root_(copy(other.root_)) {}
    SearchTree(SearchTree&&) noexcept = default;
    SearchTree& operator=(SearchTree other) noexcept {
        std::swap(root_, other.root_);
        return *this;
    }

    std::size_t size() const { return size(root_); }
    int height() const { return height(root_); }

    // Returns false if the value was already there
    bool insert(T value) { return insert(root_, value); }

    // Returns false if the value wasn't there. Takes a copy, because the
    // argument may refer to the value that is about to be deleted.
    bool remove(T value) { return remove(root_, value); }

    bool contains(const T& value) const {
        const Node* node = root_.get();
        while (node != nullptr) {
            if (value < node->value) {
                node = node->left.get();
            } else if (node->value < value) {
                node = node->right.get();
            } else {
                return true;
            }
        }
        return false;
    }

    // The k-th smallest value, counting from 1. Each node knows how many values
    // are below it, so this goes straight down instead of visiting them all.
    const T& kthSmallest(std::size_t k) const {
        if (k < 1 || k > size()) {
            throw std::out_of_range("k must be from 1 to the number of values");
        }
        const Node* node = root_.get();
        while (true) {
            const std::size_t position = size(node->left) + 1;
            if (k == position) {
                return node->value;
            }
            if (k < position) {
                node = node->left.get();
            } else {
                k -= position;
                node = node->right.get();
            }
        }
    }

    // How many values in the tree are smaller than this one
    std::size_t countSmaller(const T& value) const {
        std::size_t count = 0;
        const Node* node = root_.get();
        while (node != nullptr) {
            if (node->value < value) {
                count += size(node->left) + 1;
                node = node->right.get();
            } else {
                node = node->left.get();
            }
        }
        return count;
    }

    // Every value, smallest first (an inorder traversal)
    std::vector<T> values() const {
        std::vector<T> result;
        result.reserve(size());
        collect(root_, result);
        return result;
    }

    // Draws the tree on its side, with the root on the left and the largest value at the top
    void print(std::ostream& out) const { print(out, root_, "", Side::root); }

private:
    struct Node;
    using Link = std::unique_ptr<Node>;

    struct Node {
        explicit Node(T newValue) : value(std::move(newValue)) {}
        T value;
        int height = 1;
        std::size_t size = 1;
        Link left;
        Link right;
    };

    enum class Side { root, left, right };

    static int height(const Link& link) { return link ? link->height : 0; }
    static std::size_t size(const Link& link) { return link ? link->size : 0; }

    static void update(Node& node) {
        node.height = 1 + std::max(height(node.left), height(node.right));
        node.size = 1 + size(node.left) + size(node.right);
    }

    // The right child moves up and the node becomes its left child
    static void rotateLeft(Link& link) {
        Link child = std::move(link->right);
        link->right = std::move(child->left);
        update(*link);
        child->left = std::move(link);
        link = std::move(child);
        update(*link);
    }

    // The left child moves up and the node becomes its right child
    static void rotateRight(Link& link) {
        Link child = std::move(link->left);
        link->left = std::move(child->right);
        update(*link);
        child->right = std::move(link);
        link = std::move(child);
        update(*link);
    }

    // Restores the height rule after one side has changed by one level
    static void rebalance(Link& link) {
        update(*link);
        const int difference = height(link->left) - height(link->right);
        if (difference > 1) {
            if (height(link->left->left) < height(link->left->right)) {
                rotateLeft(link->left);
            }
            rotateRight(link);
        } else if (difference < -1) {
            if (height(link->right->right) < height(link->right->left)) {
                rotateRight(link->right);
            }
            rotateLeft(link);
        }
    }

    static bool insert(Link& link, T& value) {
        if (!link) {
            link = std::make_unique<Node>(std::move(value));
            return true;
        }
        bool added = false;
        if (value < link->value) {
            added = insert(link->left, value);
        } else if (link->value < value) {
            added = insert(link->right, value);
        }
        if (added) {
            rebalance(link);
        }
        return added;
    }

    static bool remove(Link& link, const T& value) {
        if (!link) {
            return false;
        }
        if (value < link->value) {
            if (!remove(link->left, value)) {
                return false;
            }
        } else if (link->value < value) {
            if (!remove(link->right, value)) {
                return false;
            }
        } else if (!link->left) {
            link = std::move(link->right);
            return true;
        } else if (!link->right) {
            link = std::move(link->left);
            return true;
        } else {
            // Two children: the next larger value takes this node's place
            Link next = detachSmallest(link->right);
            next->left = std::move(link->left);
            next->right = std::move(link->right);
            link = std::move(next);
        }
        rebalance(link);
        return true;
    }

    static Link detachSmallest(Link& link) {
        if (link->left) {
            Link smallest = detachSmallest(link->left);
            rebalance(link);
            return smallest;
        }
        Link smallest = std::move(link);
        link = std::move(smallest->right);
        return smallest;
    }

    // Makes the middle value the root, then does the same for each half
    static Link build(std::vector<T>& values, std::size_t start, std::size_t end) {
        if (start == end) {
            return nullptr;
        }
        const std::size_t middle = start + (end - start) / 2;
        Link link = std::make_unique<Node>(std::move(values[middle]));
        link->left = build(values, start, middle);
        link->right = build(values, middle + 1, end);
        update(*link);
        return link;
    }

    static Link copy(const Link& link) {
        if (!link) {
            return nullptr;
        }
        Link result = std::make_unique<Node>(link->value);
        result->left = copy(link->left);
        result->right = copy(link->right);
        update(*result);
        return result;
    }

    static void collect(const Link& link, std::vector<T>& result) {
        if (link) {
            collect(link->left, result);
            result.push_back(link->value);
            collect(link->right, result);
        }
    }

    static void print(std::ostream& out, const Link& link, const std::string& indent, Side side) {
        if (!link) {
            return;
        }
        // A line continues past a node only on the side that faces its parent
        const std::string space = side == Side::root ? "" : "    ";
        const std::string line = side == Side::root ? "" : "│   ";
        print(out, link->right, indent + (side == Side::left ? line : space), Side::right);
        out << indent << (side == Side::root ? "" : side == Side::right ? "┌── " : "└── ") << link->value << "\n";
        print(out, link->left, indent + (side == Side::right ? line : space), Side::left);
    }

    Link root_;
};

#endif
