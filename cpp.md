# C++ for Python and Java developers

## Read the starter

Open [solution.cpp](day00/src/solution.cpp) for the calculation and
[main.cpp](day00/src/main.cpp) for input and output. Here's the same function
signature in three languages.

```python
def final_altitude(changes: list[int]) -> int:
```

```java
static long finalAltitude(List<Integer> changes)
```

```cpp
long long final_altitude(const std::vector<int>& changes)
```

Read the C++ parameter from right to left. **`changes`** is its name.
**`&`** means the parameter refers to the caller's vector. **`std::vector<int>`**
is a growable array of integers. **`const`** prevents this function from
modifying the vector through that reference. The return type is **`long long`**,
a signed integer at least 64 bits wide.

| C++ | How to read it |
| --- | --- |
| `#include <vector>` | Makes the vector declarations available in this source file |
| `std::` | Looks up a name in the standard library namespace |
| `int main()` | Program entry point. Reaching the end returns success |
| `long long altitude = 0;` | Declare and initialise a local variable. A bare local `int x;` has no useful initial value |
| `for (int change : changes)` | Python's `for change in changes` or Java's enhanced `for` |
| `changes.push_back(change);` | Python's `append` or Java's `add` |
| `std::cin >> change` | Parse an integer from standard input. The stream tests false on failure |
| `std::cin >> std::ws` | Skip whitespace so the starter can distinguish a clean end of input from a bad number |
| `std::cout << altitude << '\n';` | Print a value followed by a newline |
| `std::cerr << change << '\n';` | Print a debugging value without changing the answers on standard output |

## Try this first · copies and references

In Python, assigning a list to another variable gives you two names for the same
list. Java does the same with an `ArrayList`. Predict what the following prints.
You can paste it inside `main` in [main.cpp](day00/src/main.cpp) and run `make run`.

```cpp
std::vector<int> a = {3, 8};
auto b = a;
auto& c = a;
b.at(0) = 10;
c.at(1) = 20;
std::cerr << a.at(0) << ' ' << a.at(1) << '\n';
```

<details>
<summary>Check your prediction</summary>

It prints `3 20`. The compiler infers `b`'s type from its initialiser. Here,
`auto b = a` copies the vector, while `auto& c = a` makes an alias. Try changing
`auto&` to `const auto&` and read the compiler error on the assignment to `c.at(1)`.
Remove the experiment when you're done.

</details>

The same rule applies in loops. Copy small integers with `for (int x : xs)`.
Read bigger objects with `for (const auto& row : rows)`. Use
`for (auto& row : rows)` when your edits should persist.

## Four surprises that matter for puzzles

1. **Check bounds while learning.** `v.at(i)` throws if the index is invalid.
   An invalid `v[i]` has undefined behaviour and can appear to work. Python's
   `v[-1]` becomes `v.back()` on a nonempty vector. For reverse loops,
   `std::ssize(v)` from `<iterator>` gives a signed length. `v.size()` is unsigned.
2. **Choose the width before doing arithmetic.** Python integers grow, and
   Java signed integer arithmetic wraps on overflow. C++ signed overflow is
   undefined. For two `int` values, use `long long area = 1LL * width * height;`.
   With `width * height`, the product is computed as an `int` before assignment.
   Integer division truncates toward zero, so `-3 / 2` is `-1`.
3. **Watch lifetimes.** A local vector releases its storage when it goes out of
   scope. Return a local vector by value. A reference to it would dangle.
   A `push_back` that reallocates a vector also invalidates references to its
   elements. A vector or string handles its own memory, so skip `new` and `delete`
   for these exercises.
4. **Map lookups can mutate the map.** For a frequency table,
   `++counts[word]` inserts a missing integer count as zero before incrementing.
   Use `counts.contains(word)` to check membership without inserting.

## What to learn next

| Puzzle task | Python / Java | C++20 | Header |
| --- | --- | --- | --- |
| Read a grid | List of strings | `std::vector<std::string> grid;` | `<vector>`, `<string>` |
| Read one row including spaces | `input()` / `readLine()` | `std::getline(std::cin, row)` | `<iostream>`, `<string>` |
| Count words | `Counter` / `HashMap` | `std::unordered_map<std::string, int> counts;` | `<unordered_map>`, `<string>` |
| Track visited IDs | `set` / `HashSet` | `std::unordered_set<int> seen;` | `<unordered_set>` |
| Sort in place | `list.sort()` / `Collections.sort` | `std::ranges::sort(values);` | `<algorithm>` |
| Explore a grid breadth-first | `deque` / `ArrayDeque` | `std::queue<int> pending;` | `<queue>` |

For a small follow-up exercise, read a flight one line at a time with
`std::getline`, count how often you visit each altitude, then print the first
altitude you visit twice. Decide whether the starting altitude counts before
you write your tests.
