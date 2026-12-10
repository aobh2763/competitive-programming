# Interval DP

**Code:** [`interval_dp.cpp`](../code/interval_dp.cpp)

> **In one sentence:** `dp[i][j]` = the answer for the segment `[i, j]`; build it from two shorter segments by trying every split point `k`, filling the table from short segments to long ones.

---

## 1. When do I reach for it?

- *"Merge adjacent piles / matrices / slimes; minimise the total cost."*
- *"Remove / paint / burst parts of a string or array; each operation's cost depends on the neighbours."*
- *"Cut a string into palindromes."*
- n is small: **n ≤ ~500** (O(n³)) or n ≤ 5000 with an O(n²) idea.

The sign: after the first operation, the problem splits into a **left part and a right part that no
longer interact**. Both are segments, so the state is a segment.

---

## 2. The idea (in pictures)

A segment can only be built from shorter segments, so fill the table **by length**: first all
segments of length 1 (the base case), then length 2, and so on. The answer is the whole array `[0, n-1]`.

![fill order and split point](images/interval_order.png)

The hard part is choosing **what `k` means**. Sometimes "the first split" works (matrix chain,
merge piles). Sometimes you must think about the **last** operation instead, because only then do the two
sides stop interacting:

![burst balloons: last balloon to burst](images/interval_balloons.png)

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `matrixChain(dims)` | matrix `i` is `dims[i] × dims[i+1]`: fewest scalar multiplications | O(n³) |
| `mergePiles(a)` | merge **adjacent** piles, each merge costs the new pile's size: min total | O(n³) |
| `minPalindromeCuts(s)` | fewest cuts so every piece is a palindrome | O(n²) |
| `burstBalloons(a)` | burst `k` earns `left · a[k] · right`: max total | O(n³) |

The skeleton to adapt for a new problem:

```cpp
// dp[i][i] = base case (usually 0)
for (int len = 2; len <= n; len++)
    for (int i = 0; i + len - 1 < n; i++) {
        int j = i + len - 1;
        dp[i][j] = INF;
        for (int k = i; k < j; k++)
            dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j] + cost(i, k, j));
    }
// answer: dp[0][n - 1]
```

---

## 4. Tricks

- **"Last operation" instead of "first operation"** (balloons, removing blocks): `k` is the last
  element removed, and its neighbours at that moment are the segment's borders.
- **Ends are equal** (Zuma, Clear the String): an extra transition `dp[i][j] = dp[i+1][j-1]` (or
  `dp[i+1][j]`) when `s[i] == s[j]` lets the two ends disappear together.
- **Circular array:** copy it twice (`a + a`), run the DP on length `2n`, and the answer is the best `dp[i][i+n-1]`.
- **Too slow at O(n³)?** If the best split moves monotonically, [Knuth's optimization](dp_optimizations.md) makes it O(n²).
- **Recursive memo** (`solve(i, j)` with a memo table) is often easier to write than the length loop, and does the same thing.

---

## 5. Pitfalls

- **Wrong fill order.** Looping `i` from 0 and `j` from `i` reads `dp[k+1][j]` before it exists. Loop by length (or `i` downward).
- **Inclusive vs exclusive borders.** `burstBalloons` uses *open* intervals `(i, j)`; `matrixChain` uses closed `[i, j]`. Pick one and stay consistent.
- **Memory:** 5000 × 5000 `ll` = 200 MB. Use `int` or keep only what you need.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1509C The Sports Festival](https://codeforces.com/problemset/problem/1509/C) | 1800 | sort, then grow a segment from either end |
| [1114D Flood Fill](https://codeforces.com/problemset/problem/1114/D) | 1900 | `dp[i][j]` with "ends are equal" transition |
| [607B Zuma](https://codeforces.com/problemset/problem/607/B) | 1900 | removing palindromes, ends equal |
| [1132F Clear the String](https://codeforces.com/problemset/problem/1132/F) | 2000 | the first letter is deleted together with a later equal one |
| [1312E Array Shrinking](https://codeforces.com/problemset/problem/1312/E) | 2100 | two interval tables: "value of the merged segment" + answer |
