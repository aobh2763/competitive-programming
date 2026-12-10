# Random Utilities

**Code:** [`random_utils.cpp`](../code/random_utils.cpp)

> **In one sentence:** a good random generator (`mt19937_64`), helpers that build random arrays, permutations, strings, trees and graphs for stress tests, and a hash that makes `unordered_map` safe against anti-hash tests.

---

## 1. When do I reach for it?

- Writing `gen.cpp` for a [stress test](stress.md).
- Using `unordered_map` / `unordered_set` on Codeforces: tests (and hacks) can make the default hash O(n) per operation.
- Randomised algorithms (random pivot, shuffle before inserting, random base for hashing).

---

## 2. The idea

`rand()` is weak (only 32767 values on Windows) and `rand() % n` is biased. `mt19937_64` with
`uniform_int_distribution` is fast and uniform.

`unordered_map<ll, …>` hashes `x` to `x` itself, so someone can pick keys that all land in the same
bucket. `custom_hash` mixes the key with a random number chosen when your program starts, so no
fixed test can do that.

---

## 3. How to use it

| Call | Meaning |
|---|---|
| `rnd(l, r)` | random integer in `[l, r]` |
| `shuffle(v.begin(), v.end(), rng)` | random order |
| `randArray(n, lo, hi)` | `n` values in `[lo, hi]` |
| `randPerm(n)` | shuffled `1..n` |
| `randString(n, alpha)` | letters from the first `alpha` of `a..z` |
| `randTree(n, shape)` | `n − 1` edges on `1..n`; shape 0 random, 1 path, 2 star |
| `randGraph(n, m)` | connected, simple, `n − 1 ≤ m ≤ n(n−1)/2` |
| `unordered_map<ll, int, custom_hash>` | hack-proof hash map |

```cpp
int main(int argc, char* argv[]) {          // gen.cpp: random tree with 2..8 nodes
    rng.seed(atoi(argv[1]));                // reproducible: the same seed gives the same test
    int n = rnd(2, 8);
    cout << n << "\n";
    for (auto [a, b] : randTree(n, rnd(0, 2))) cout << a << " " << b << "\n";
}
```

---

## 4. Tricks

- **Shapes catch different bugs:** a path breaks deep recursion, a star breaks O(degree²) loops.
- **Small values** (`rnd(1, 3)`) create many ties and duplicates, where bugs hide.
- **Pair keys in a hash map:** combine as `a * 1'000'000'007 + b` (or `(ull)a << 32 | b`) and hash that number.

---

## 5. Pitfalls

- Clock-seeded `rng` isn't reproducible; in a generator seed it from `argv[1]`.
- `rnd(l, r)` needs `l ≤ r`.
- `randGraph` with `m` above `n(n−1)/2` never finishes.
- Generated nodes are 1-based.
