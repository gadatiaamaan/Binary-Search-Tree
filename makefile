CXX ?= g++
CXXFLAGS ?= -O2
override CXXFLAGS += -std=c++17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion

.PHONY: all run test sanitize leakcheck clean

all: bst

bst: main.cpp SearchTree.h
	$(CXX) $(CXXFLAGS) main.cpp -o $@

test_search_tree: tests/test_search_tree.cpp SearchTree.h
	$(CXX) $(CXXFLAGS) tests/test_search_tree.cpp -o $@

run: bst
	./bst

test: test_search_tree
	./test_search_tree

# Runs the tests with checks for memory errors and undefined behavior
sanitize:
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -fno-sanitize-recover=all tests/test_search_tree.cpp -o test_sanitize
	./test_sanitize

# Needs Valgrind, which is available on Linux
leakcheck: test_search_tree
	valgrind --leak-check=full --error-exitcode=1 ./test_search_tree

clean:
	rm -f bst test_search_tree test_sanitize
