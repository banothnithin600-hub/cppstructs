# cppstructs

A header-only, typed collection of data structures C++'s STL doesn't give you out of the box.

Pure C++17 · Zero dependencies · Header-only · Templated

## Why cppstructs?

The STL is excellent but has gaps: no DSU/Union-Find, no Trie, no OO-style heap with a clean
`push`/`pop`/`peek` API. cppstructs fills those gaps with one coherent, well-tested library.

| Need              | STL                          | cppstructs              |
|-------------------|-------------------------------|--------------------------|
| Union-Find        | ❌                             | `DSU` (path compression + union by rank) |
| Prefix search      | ❌                             | `Trie`                   |
| Object-oriented heap | `std::priority_queue` (limited API) | `MinHeap<T>` (typed, `peek`, exceptions) |

## Quick Start

```cpp
#include <cppstructs/cppstructs.hpp>

int main() {
    // Union-Find
    cs::DSU dsu(5);
    dsu.unite(0, 1);
    dsu.connected(0, 1); // true

    // Trie
    cs::Trie t;
    t.insert("apple");
    t.search("apple");       // true
    t.starts_with("app");    // true

    // MinHeap
    cs::MinHeap<int> h{9, 3, 7, 1};
    h.pop(); // 1
}
```

## Installation

Header-only — no build step required to use it.

### Option 1: copy the headers
Copy `include/cppstructs/` into your project and `#include <cppstructs/cppstructs.hpp>`.

### Option 2: CMake FetchContent
```cmake
include(FetchContent)
FetchContent_Declare(
    cppstructs
    GIT_REPOSITORY https://github.com/<you>/cppstructs.git
    GIT_TAG v0.1.0
)
FetchContent_MakeAvailable(cppstructs)

target_link_libraries(your_target PRIVATE cppstructs)
```

## Data Structures

### DSU (Union-Find)
```cpp
cs::DSU dsu(n);
dsu.unite(a, b);       // merge sets, returns false if already connected
dsu.connected(a, b);   // bool
dsu.count();           // number of remaining disjoint sets
```

### Trie
```cpp
cs::Trie t;
t.insert("word");
t.search("word");        // exact match
t.starts_with("wo");     // prefix match
t.remove("word");        // deletes and prunes dangling nodes
```

### MinHeap<T>
```cpp
cs::MinHeap<int> h{5, 1, 3};
h.push(2);
h.peek();   // smallest, no removal
h.pop();    // removes and returns smallest
h.empty();
h.size();
```

## Building tests

Requires CMake 3.14+. GoogleTest is fetched automatically.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

## Design Principles

- **Header-only** — no linking step, just `#include`.
- **Templated where it matters** — `MinHeap<T>` works for any comparable type.
- **RAII + smart pointers** — `Trie` uses `std::unique_ptr` internally, no manual `new`/`delete`.
- **Exceptions over silent failure** — `std::out_of_range` on invalid operations, not UB.
- **Iterative where practical** — avoids deep recursion blowing the stack on large inputs
  (note: `Trie::remove` is currently recursive — see open issues if you want to help fix that).

## Roadmap
- [ ] Segment Tree
- [ ] Sparse Table
- [ ] LRU Cache
- [ ] Graph (BFS/DFS/Dijkstra)
- [ ] Benchmark CLI

## License
MIT
