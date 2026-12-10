# Meet in the Middle

**Code:** [`meet_in_the_middle.cpp`](../code/meet_in_the_middle.cpp)

> **In one sentence:** when trying all 2ⁿ subsets is too slow (n ≈ 40), split the items in half, list all 2^(n/2) results of each half, and combine the two lists with sorting and binary search.

---

## 1. When do I reach for it?

- `n ≤ 40` and the question is about **subsets** (sum = X, sum ≤ X, max sum mod m).
- A path or sequence of length ~40 where you could do each half separately (grid paths from both corners meeting on the diagonal, 1006F).
- The tell-tale sign: `n` is just too big for 2ⁿ, but 2^(n/2) ≈ 10⁶ is fine.

---

## 2. The idea (in pictures)

![meet in the middle](images/mitm_split.png)

A subset of all items = a subset of the left half + a subset of the right half. So "sum = X"
becomes "find `x` in `L` and `y` in `R` with `x + y = X`": sort `R` and binary search `X − x`.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `subsetSums(a)` | all 2ⁿ subset sums of `a` (use on a half) | O(2ⁿ) |
| `countSubsetsEqual(a, X)` | subsets with sum exactly `X` | O(2^(n/2) · n) |
| `countSubsetsAtMost(a, X)` | subsets with sum ≤ `X` | O(2^(n/2) · n) |
| `maxSubsetSumMod(a, m)` | max of (subset sum) mod `m` | O(2^(n/2) · n) |

```cpp
int main() {                                   // 888E: n <= 35, maximise (subset sum) mod m
    int n; ll m; cin >> n >> m;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    cout << maxSubsetSumMod(a, m) << "\n";
}
```

---

## 4. Tricks

- **Combine with two pointers** instead of binary search when both lists are sorted (one goes up, the other down).
- **Grid paths of length ~40** (1006F): walk 20 steps from the start and store (cell, value) in maps; walk back 20 steps from the end and look them up.
- **Products instead of sums** (912E): generate the numbers of each half, sort both, binary search on the answer and count pairs with two pointers.
- Split unevenly if one half is cheaper to generate.

---

## 5. Pitfalls

- 2²⁰ ≈ 10⁶ values per half is fine; 2²³ per half with `ll` is ~70 MB.
- Sums can exceed `int`: use `ll`.
- Equal elements counted twice? Each subset is counted once; that's correct for "number of subsets".

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [888E Maximum Subsequence](https://codeforces.com/problemset/problem/888/E) | 1800 | `maxSubsetSumMod` directly |
| [1006F Xor-Paths](https://codeforces.com/problemset/problem/1006/F) | 2100 | meet on the diagonal of a grid |
| [912E Prime Gift](https://codeforces.com/problemset/problem/912/E) | 2400 | split the primes, binary search + two pointers |
