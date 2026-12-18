#include "SearchTree.h"

#include <charconv>
#include <iostream>
#include <sstream>
#include <string>
#include <system_error>
#include <vector>

namespace {

using Tree = SearchTree<long long>;

const std::vector<long long> kSample = {6, 17, 20, 41, 45, 52, 57, 65, 71, 76, 79, 87, 92, 95, 99};

void showHelp() {
    std::cout << "  add 5 3 8     add numbers\n"
              << "  remove 5      remove numbers\n"
              << "  find 5        check whether a number is in the tree\n"
              << "  kth 3         show the 3rd smallest number\n"
              << "  show          draw the tree\n"
              << "  sample        replace the tree with 15 sample numbers\n"
              << "  clear         remove everything\n"
              << "  help          show this list\n"
              << "  quit          stop\n";
}

void showTree(const Tree& tree) {
    if (tree.size() == 0) {
        std::cout << "The tree is empty.\n";
        return;
    }
    tree.print(std::cout);
    std::cout << "\nIn order:";
    for (const long long value : tree.values()) {
        std::cout << " " << value;
    }
    std::cout << "\nNumbers: " << tree.size() << ", levels: " << tree.height() << "\n";
}

// Reads the rest of the line as whole numbers. Explains the problem and returns
// nothing if there are none, or if any of them isn't a whole number.
std::vector<long long> readNumbers(std::istringstream& words) {
    std::vector<long long> numbers;
    std::string word;
    while (words >> word) {
        long long number = 0;
        const char* const end = word.data() + word.size();
        const auto [stop, error] = std::from_chars(word.data(), end, number);
        if (error == std::errc::result_out_of_range) {
            std::cout << word << " is too large.\n";
            return {};
        }
        if (error != std::errc() || stop != end) {
            std::cout << word << " isn't a whole number.\n";
            return {};
        }
        numbers.push_back(number);
    }
    if (numbers.empty()) {
        std::cout << "Please include a number, such as: add 5\n";
    }
    return numbers;
}

void add(Tree& tree, const std::vector<long long>& numbers) {
    for (const long long number : numbers) {
        std::cout << (tree.insert(number) ? "Added " : "Already there: ") << number << "\n";
    }
}

void remove(Tree& tree, const std::vector<long long>& numbers) {
    for (const long long number : numbers) {
        std::cout << (tree.remove(number) ? "Removed " : "Not in the tree: ") << number << "\n";
    }
}

void find(const Tree& tree, const std::vector<long long>& numbers) {
    for (const long long number : numbers) {
        if (tree.contains(number)) {
            std::cout << number << " is in the tree, with " << tree.countSmaller(number) << " smaller\n";
        } else {
            std::cout << "Not in the tree: " << number << "\n";
        }
    }
}

void showKth(const Tree& tree, const std::vector<long long>& numbers) {
    for (const long long k : numbers) {
        if (tree.size() == 0) {
            std::cout << "The tree is empty.\n";
        } else if (k < 1 || static_cast<unsigned long long>(k) > tree.size()) {
            std::cout << "Please choose from 1 to " << tree.size() << ".\n";
        } else {
            std::cout << "Number " << k << " from the smallest is " << tree.kthSmallest(static_cast<std::size_t>(k))
                      << "\n";
        }
    }
}

}  // namespace

int main() {
    std::cout << "Binary search tree\n";
    showHelp();

    Tree tree;
    std::string line;
    while (std::cout << "\n> " << std::flush && std::getline(std::cin, line)) {
        std::istringstream words(line);
        std::string command;
        words >> command;

        if (command == "quit") {
            return 0;
        } else if (command == "add") {
            add(tree, readNumbers(words));
        } else if (command == "remove") {
            remove(tree, readNumbers(words));
        } else if (command == "find") {
            find(tree, readNumbers(words));
        } else if (command == "kth") {
            showKth(tree, readNumbers(words));
        } else if (command == "show") {
            showTree(tree);
        } else if (command == "sample") {
            tree = Tree(kSample);
            showTree(tree);
        } else if (command == "clear") {
            tree = Tree();
            std::cout << "The tree is empty.\n";
        } else if (command == "help") {
            showHelp();
        } else if (!command.empty()) {
            std::cout << "Unknown command: " << command << ". Enter help to see the list.\n";
        }
    }
    std::cout << "\n";
    return 0;
}
