# DP Optimizations (Divide & Conquer, Knuth)

**Code:** [`dp_optimizations.cpp`](../code/dp_optimizations.cpp)

> **In one sentence:** when a "try every split point" DP is correct but too slow, and the best split point only moves in one direction, you can search a much smaller range of split points.

---

## 1. When do I reach for it?

| You have | Too slow because | Use | Becomes |
|---|---|---|---|
| `dp[g][i] = min over p < i of dp[g-1][p] + cost(p, i)` ("cut into exactly k groups") | O(k·n²) | **Divide & conquer** | O(k·n log n) |
| `dp[i][j] = min over i ≤ m < j of dp[i][m] + dp[m+1][j] + cost(i, j)` (interval DP) | O(n³) | **Knuth** | O(n²) |
| `dp[i] = min over j of dp[j] + (j-part)·(i-part)` | O(n²) | [Convex hull trick](convex_hull_trick.md) | O(n log n) |

Both tricks only work if `opt` (the best split) is **monotone**. In practice that holds when the cost
is something like "(sum of the group)²", "number of equal pairs in the group" or "sum of the segment":
costs where merging two groups never gets cheaper and longer groups cost more.
**Do not prove it, test it:** compare with the slow DP on random small inputs.

---

## 2. The idea (in pictures)

**Divide & conquer.** Within one layer, the best split for item `i` never moves left as `i` grows.
So compute the middle item by brute force, and the left half only searches splits up to its
best split, the right half only from there:

![monotone opt and the recursion](images/opt_dc.png)

**Knuth.** For an interval DP, the best split of `[i, j]` lies between the best splits of
`[i, j-1]` and `[i+1, j]`, which are already known (shorter segments):

![Knuth window](images/opt_knuth.png)

---

## 3. How to use it

**Divide & conquer:** write `dcCost(p, i)` = the cost of **one** group made of items `p+1 .. i`
(items numbered `1..n`), then call `dcOptimization(n, k)`.

| Call | Meaning | Time |
|---|---|---|
| `dcOptimization(n, k)` | min total cost of cutting items `1..n` into exactly `k` non-empty groups | O(k·n log n · cost) |

```cpp
// example in the file: cost of a group = (sum of the group)^2
pre.assign(n + 1, 0);
for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
cout << dcOptimization(n, k) << "\n";
```

**Knuth:** write `knuthCost(i, j)` = the extra price of the final merge of `[i, j]`
(items `0..n-1`), then call `knuthOptimization(n)`.

| Call | Meaning | Time |
|---|---|---|
| `knuthOptimization(n)` | `dp[0][n-1]` of the interval DP above | O(n²) |

```cpp
// example in the file: merging [i, j] costs sum(a[i..j])  ("merge piles")
cout << knuthOptimization(n) << "\n";
```

**Brute-force check** (keep this in a local file):

```cpp
// slow version of the D&C DP, O(k n^2)
vector<vector<ll>> dp(k + 1, vector<ll>(n + 1, INF));
dp[0][0] = 0;
for (int g = 1; g <= k; g++)
    for (int i = 1; i <= n; i++)
        for (int p = 0; p < i; p++)
            if (dp[g - 1][p] < INF) dp[g][i] = min(dp[g][i], dp[g - 1][p] + dcCost(p, i));
// compare dp[k][n] with dcOptimization(n, k) on random tiny arrays
```

---

## 4. Tricks

- **Cost not O(1)?** (e.g. "number of equal pairs in a group", 868F) Keep a moving window `[curL, curR]` with
  counts and move its ends while computing `dcCost`. Inside the D&C recursion the total movement stays O(n log n) per layer.
- **"At most k groups"** = exactly `min(k, n)` groups if splitting never hurts; otherwise take the min over layers.
- **Very large k** with a convex answer in k: the "Aliens trick" (Lagrangian relaxation) removes the k dimension (not in this file).

---

## 5. Pitfalls

- **Monotonicity is not guaranteed.** Wrong `opt` → wrong answer with no error. Always run the brute-force check.
- **Index conventions:** `dcCost(p, i)` = items `p+1..i` with `pre[i] − pre[p]`; `knuthCost(i, j)` = items `i..j` with `pre[j+1] − pre[i]`. Mixing them up is the #1 bug.
- **Layer g needs at least g items:** `dcSolve(g, n, g-1, n-1)` handles that; do not start at item 1.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [833B The Bakery](https://codeforces.com/problemset/problem/833/B) | 2200 | k groups, cost = distinct values (also solvable with a segment tree) |
| [868F Yet Another Minimization Problem](https://codeforces.com/problemset/problem/868/F) | 2500 | D&C with the moving-window cost |
| [321E Ciel and Gondolas](https://codeforces.com/problemset/problem/321/E) | 2600 | D&C with a 2D prefix-sum cost |

There is no well-known Codeforces problem that needs exactly Knuth; practise it by speeding up
`mergePiles` from [interval_dp](interval_dp.md) and checking it against the O(n³) version.
