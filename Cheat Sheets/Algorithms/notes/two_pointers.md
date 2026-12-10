# Two Pointers / Sliding Window

**Code:** [`two_pointers.cpp`](../code/two_pointers.cpp)

> **In one sentence:** move a left and a right index only forward, so a question about all O(n²) subarrays (or pairs) is answered in O(n).

---

## 1. When do I reach for it?

- *"Longest / shortest subarray with sum ≤ K (or ≥ S)"*, values non-negative.
- *"Longest subarray with at most k distinct values / at most k changes / max − min ≤ d"*.
- *"Count subarrays satisfying …"* where shrinking a good window keeps it good.
- *"Pairs in a sorted array with sum = / ≤ X"*: one pointer at each end.
- Merging two sorted lists, matching items of two sorted lists greedily.

---

## 2. The idea (in pictures)

![sliding window](images/tp_window.png)

For every right end `r`, the best left end `l` never moves left when `r` grows. So `l` only
moves forward, and both pointers together take at most `2n` steps.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `longestWindowAtMost(a, K)` | longest subarray with sum ≤ K (a ≥ 0) | O(n) |
| `shortestWindowAtLeast(a, S)` | shortest subarray with sum ≥ S, 0 if none (a ≥ 0) | O(n) |
| `countWindowsAtMost(a, K)` | number of subarrays with sum ≤ K (a ≥ 0) | O(n) |
| `longestAtMostKDistinct(a, k)` | longest subarray with ≤ k different values | O(n log n) |
| `pairWithSum(a, t)` | `{i, j}` with `a[i] + a[j] = t` in **sorted** `a`, or `{-1, -1}` | O(n) |
| `countPairsAtMost(a, X)` | pairs `i < j` with `a[i] + a[j] ≤ X` in **sorted** `a` | O(n) |

Your own condition, written the same way (1354B: shortest substring containing `1`, `2` and `3`):

```cpp
int shortest = INT_MAX;
int cnt[4] = {};
for (int r = 0, l = 0; r < n; r++) {
    cnt[s[r] - '0']++;                                   // add s[r]
    while (cnt[1] && cnt[2] && cnt[3]) {                 // window is good: try to shrink
        shortest = min(shortest, r - l + 1);
        cnt[s[l] - '0']--; l++;
    }
}
```

---

## 4. Tricks

- **"Exactly K"** = `atMost(K) − atMost(K − 1)` (e.g. subarrays with exactly k distinct values).
- **Negative numbers break the sum windows.** Use prefix sums + a `map` (count of `P[r] − K` seen so far) instead.
- **Max − min ≤ d in a window:** keep a `multiset` of the window, or two monotonic deques for O(n).
- **Binary search alternative:** if `ok(length)` is monotone, binary search on the length; two pointers is usually simpler and faster.
- **Change at most k elements** (676C, 660C): the window is good while "number of bad elements ≤ k".

---

## 5. Pitfalls

- Forgetting to remove `a[l]` before `l++` (or doing it after).
- The window `[l, r]` can become empty (`l = r + 1`); guard with `l <= r` when needed.
- `pairWithSum` / `countPairsAtMost` need the array **sorted**; sorting loses the original indices (keep pairs `{value, index}`).
- Sums can overflow `int`: use `ll`.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1354B Ternary String](https://codeforces.com/problemset/problem/1354/B) | 1200 | shortest window containing all three characters |
| [1538C Number of Pairs](https://codeforces.com/problemset/problem/1538/C) | 1300 | count pairs in a range: `atMost(r) − atMost(l − 1)` |
| [279B Books](https://codeforces.com/problemset/problem/279/B) | 1400 | `longestWindowAtMost` directly |
| [602B Approximating a Constant Range](https://codeforces.com/problemset/problem/602/B) | 1400 | window with max − min ≤ 1 |
| [676C Vasya and String](https://codeforces.com/problemset/problem/676/C) | 1500 | at most k changed letters |
| [660C Hard Process](https://codeforces.com/problemset/problem/660/C) | 1600 | at most k zeros, print the window |
