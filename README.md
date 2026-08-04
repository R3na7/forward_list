[![Header-only](https://img.shields.io/badge/library-header--only-informational.svg)](#installation)

An educational, header-only C++17 implementation of `std::forward_list`.

The project was created to explore the internal mechanics of a singly linked container: node ownership, allocator-aware memory management, forward iterators, exception handling, and list algorithms. Its public interface intentionally stays close to the standard library container while keeping the implementation readable enough to study.

> [!NOTE]
> This is a learning project, not a drop-in replacement for the standard library. It has not been audited or tested to production-library standards.

## Features

* Header-only implementation
* C++17-compatible API
* Generic `cppdsa::forward_list<T, Allocator>` container
* Mutable and constant forward iterators
* Custom allocator support through `std::allocator_traits`
* Copy and move construction/assignment
* Range and initializer-list construction
* Insertion, emplacement, and erasure after an iterator
* List operations such as `merge`, `splice_after`, `remove`, `reverse`, `unique`, and `sort`
* Relational operators and class template argument deduction

## Project structure

```text
forward_list/
└── include/
    └── forward_list.hpp
```

## Requirements

* A C++17-compatible compiler, such as GCC, Clang, or MSVC
* No third-party dependencies

## Installation

Clone the repository:

```bash
git clone https://github.com/R3na7/forward_list.git
cd forward_list
```

The library is header-only, so no separate build or installation step is required. Add the `include` directory to your compiler's include path and include the header in your source file:

```cpp
#include "forward_list.hpp"
```

## Quick start

Create a file named `main.cpp`:

```cpp
#include <iostream>

#include "forward_list.hpp"

int main() {
    cppdsa::forward_list<int> values{4, 1, 3, 2, 2};

    values.sort();
    values.unique();
    values.push_front(0);

    for (const int value : values) {
        std::cout << value << ' ';
    }

    std::cout << '\n';
}
```

Compile it with GCC or Clang:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic \
    -Iinclude main.cpp -o forward_list_example
```

Run the program:

```bash
./forward_list_example
```

Expected output:

```text
0 1 2 3 4
```

## Usage examples

### Insert elements after a position

```cpp
cppdsa::forward_list<int> values{1, 4};

auto position = values.begin();
values.insert_after(position, 2);
values.emplace_after(++position, 3);
```

### Work with `before_begin()`

A singly linked list cannot insert directly before an arbitrary element. Like `std::forward_list`, this implementation exposes a special iterator that refers to the position before the first element:

```cpp
cppdsa::forward_list<int> values;

auto position = values.before_begin();
position = values.insert_after(position, 10);
position = values.insert_after(position, 20);
position = values.insert_after(position, 30);
```

The resulting list contains `10, 20, 30`.

### Remove matching elements

```cpp
cppdsa::forward_list<int> values{1, 2, 3, 4, 5, 6};

values.remove_if([](int value) {
    return value % 2 == 0;
});
```

The resulting list contains `1, 3, 5`.

### Merge sorted lists

```cpp
cppdsa::forward_list<int> left{1, 3, 5};
cppdsa::forward_list<int> right{2, 4, 6};

left.merge(right);
```

After the operation, `left` contains `1, 2, 3, 4, 5, 6`, and `right` is empty.

### Use a custom comparison function

```cpp
cppdsa::forward_list<int> values{2, 5, 1, 4, 3};

values.sort([](int lhs, int rhs) {
    return lhs > rhs;
});
```

## Implemented interface

### Construction and assignment

* Default, allocator, count, value, range, copy, move, and initializer-list constructors
* Copy and move assignment
* Initializer-list assignment
* `assign`
* `get_allocator`

### Element access and iterators

* `front`
* `before_begin`, `cbefore_begin`
* `begin`, `cbegin`
* `end`, `cend`

### Capacity

* `empty`
* `max_size`

As with `std::forward_list`, there is no constant-time `size()` member because the container does not store an element count.

### Modifiers

* `clear`
* `insert_after`
* `emplace_after`
* `erase_after`
* `push_front`
* `emplace_front`
* `pop_front`
* `resize`
* `swap`

### List operations

* `merge`
* `splice_after`
* `remove`
* `remove_if`
* `reverse`
* `unique`
* `sort`

### Non-member operations

* `==`, `!=`
* `<`, `<=`, `>`, `>=`
* `swap`
* Range constructor deduction guide

## Complexity overview

| Operation                                                              |                             Complexity |
| ---------------------------------------------------------------------- | -------------------------------------: |
| `front`, `empty`                                                       |                                 `O(1)` |
| `push_front`, `pop_front`, single-element `insert_after`/`erase_after` |                                 `O(1)` |
| Traversal, `remove`, `remove_if`, `reverse`, `unique`                  |                                 `O(n)` |
| `sort`                                                                 |                           `O(n log n)` |
| `merge`                                                                | Linear in the total number of elements |

Some overloads that need to locate the end of a transferred range may require linear traversal.

## Implementation notes

The container uses a sentinel head node. `before_begin()` refers to this sentinel, which makes insertion and erasure at the front consistent with other `*_after` operations.

Each value is stored in a separately allocated node. Node allocation, construction, destruction, and deallocation are performed through a rebound allocator and `std::allocator_traits`.

Sorting is implemented as merge sort over linked nodes, allowing the list to be reordered without random-access iterators.

## Contributing

This repository is primarily educational, but bug reports, implementation suggestions, tests, and documentation improvements are welcome. Open an issue or submit a pull request with a focused description of the proposed change.

## License

No license file is currently included in the repository. Unless a license is added, the source remains under the default copyright rules and should not be assumed to be freely redistributable.
