# Array Utilities

**Code:** [`array_utils.cpp`](../code/array_utils.cpp)

> **In one sentence:** prefix sums, difference arrays, monotonic stacks and deques, compression, LIS and inversions: small O(n) or O(n log n) tricks that replace an O(n²) loop.

---

## 1. When do I reach for it?

| The problem says | Tool |
|---|---|
| many "sum of a[l..r]" or "sum of a rectangle" questions | `prefixSums`, `prefix2D` + `rectSum` |
| many "add v to a[l..r]" updates, read everything at the end | difference array (`diffAdd` in 2D) |
| "for each element, the next/previous bigger/smaller one" | `nextGreater`, `prevSmaller`, … |
| "max/min of every window of length k" | `slidingMax`, `slidingMin` |
| values up to 10⁹ but only 2·10⁵ distinct, need them as indices | `compress` |
| longest increasing subsequence, number of inversions, best subarray | `lisLength`, `countInversions`, `kadane` |

---

## 2. The idea (in pictures)

![prefix sums](images/prefix_2d.png)

![monotonic stack](images/mono_stack.png)

![sliding window](images/sliding_window.png)

---

## 3. How to use it

Read values into `vector<ll>`.

| Call | Meaning | Time |
|---|---|---|
| `compress(a)` | `a[i]` → rank `0..k−1`; returns the sorted distinct values | O(n log n) |
| `prefixSums(a)` | `P`, sum of `a[l..r]` = `P[r+1] − P[l]` | O(n) |
| `prefix2D(g)`, `rectSum(P, r1, c1, r2, c2)` | inclusive rectangle sums | O(RC), O(1) |
| `diffAdd(d, r1, c1, r2, c2, v)`, `diffBuild(d)` | `d` is (R+1)×(C+1) zeros; add to rectangles, build once | O(1), O(RC) |
| `nextGreater(a)`, `nextSmaller(a)` | index of the next strictly bigger/smaller to the right, `n` if none | O(n) |
| `prevGreater(a)`, `prevSmaller(a)` | … to the left, `-1` if none | O(n) |
| `slidingMax(a, k)`, `slidingMin(a, k)` | `n − k + 1` window answers | O(n) |
| `lisLength(a)` | longest strictly increasing subsequence | O(n log n) |
| `countInversions(a)` | pairs `i < j` with `a[i] > a[j]` | O(n log n) |
| `kadane(a)` | max sum of a non-empty subarray | O(n) |

1D difference array (no function needed):

```cpp
vector<ll> d(n + 1, 0);
d[l] += v; d[r + 1] -= v;                  // a[l..r] += v, for every update
for (int i = 1; i < n; i++) d[i] += d[i - 1];  // now d[i] = total added to a[i]
```

Largest rectangle in a histogram, with the stack functions:

```cpp
vector<int> L = prevSmaller(h), R = nextSmaller(h);
ll best = 0;
for (int i = 0; i < n; i++) best = max(best, h[i] * (R[i] - L[i] - 1));   // h[i] is the lowest bar
```

---

## 4. Tricks

- **Subarrays with sum k:** count earlier prefix sums equal to `P[i] − k` in a `map`.
- **"Element is the minimum of how many subarrays?"** `(i − prevSmaller[i]) · (nextSmaller[i] − i)` (use `<` on one side and `<=` on the other to not double-count equal values).
- **Pairs with a[i] + a[j] > b[i] + b[j]** (1324D): look at `c = a − b`, sort, binary search or two pointers.
- **LIS, non-decreasing:** change `lower_bound` to `upper_bound`.
- **Adjacent swaps to sort** = number of inversions.

---

## 5. Pitfalls

- Prefix sums of `int` overflow quickly: use `ll`.
- `prefix2D` / `rectSum` corners are **inclusive** and 0-based.
- After `compress(a)`, `a` holds ranks; keep the returned values if you need the originals.
- Equal values: "next greater" here is **strictly** greater.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [816B Karen and Coffee](https://codeforces.com/problemset/problem/816/B) | 1400 | difference array + prefix sums |
| [295A Greg and Array](https://codeforces.com/problemset/problem/295/A) | 1400 | difference array, twice |
| [1324D Pair of Topics](https://codeforces.com/problemset/problem/1324/D) | 1400 | rewrite as `c[i] + c[j] > 0`, sort |
| [1398C Good Subarrays](https://codeforces.com/problemset/problem/1398/C) | 1600 | prefix sums + counting equal values |
| [466C Number of Ways](https://codeforces.com/problemset/problem/466/C) | 1700 | split into 3 equal parts with prefix sums |
| [547B Mike and Feet](https://codeforces.com/problemset/problem/547/B) | 1900 | `prevSmaller` / `nextSmaller` window sizes |
| [1313C2 Skyscrapers (hard)](https://codeforces.com/problemset/problem/1313/C2) | 1900 | monotonic stack DP from both sides |
| [1430E String Reversal](https://codeforces.com/problemset/problem/1430/E) | 1900 | count inversions of a permutation |
