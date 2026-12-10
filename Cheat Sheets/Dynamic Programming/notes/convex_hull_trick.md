# Convex Hull Trick (Li Chao tree)

**Code:** [`convex_hull_trick.cpp`](../code/convex_hull_trick.cpp)

> **In one sentence:** if `dp[i] = min over j of (something of j) × (something of i) + (something of j)`, every `j` is a **line** and every `i` is a **query point**; a Li Chao tree answers "lowest line at x" in O(log) instead of trying every `j`.

---

## 1. When do I reach for it?

- You wrote a correct O(n²) DP of the form
  `dp[i] = min over j < i of ( dp[j] + cost(j, i) )`
  and n is around 10^5 to 10^6.
- `cost(j, i)` contains a **product** of a value that depends only on `j` and one that depends only on `i`,
  e.g. `(x[i] − x[j])²`, `a[j] · b[i]`, `(pre[i] − pre[j]) · t[i]`.

If the cost is not that shape, look at [dp_optimizations](dp_optimizations.md) instead.

---

## 2. The idea (in pictures)

Expand `cost(j, i)` and group the terms:

```text
dp[i] = min over j of [ m_j · X_i + b_j ] + (terms with only i)
                        ^^^^^^^^^^^^^^^
                        a line with slope m_j and intercept b_j, evaluated at X_i
```

So each finished `j` adds the line `y = m_j · x + b_j`, and computing `dp[i]` asks for the
**lowest line at x = X_i**:

![lines and their lower envelope](images/cht_lines.png)

A **Li Chao tree** is a segment tree over the x-range where each node keeps one line. Inserting a
line walks down one path and keeps, at each node, whichever line is lower at the middle:

![Li Chao insert step](images/cht_lichao.png)

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `lcInit(lo, hi)` | empty structure, queries at integer `x` in `[lo, hi]` | O(1) |
| `lcAddLine(m, b)` | add the line `y = m·x + b` | O(log(hi − lo)) |
| `lcQuery(x)` | minimum over all lines at `x` (`LC_INF` if no line yet) | O(log(hi − lo)) |

Lines and queries can come in **any order** (no sorting needed), and nodes are created lazily, so
`[lo, hi]` can be as large as `[-10^9, 10^9]`.

**Worked example** (`splitCost` in the file): sorted points `x`, cut them into consecutive groups,
a group `x[j..i-1]` costs `(x[i-1] − x[j])² + C`.

```text
dp[i] = min over j of  dp[j] + (x[i-1] − x[j])² + C
      = min over j of  [ (−2·x[j]) · x[i-1] + (dp[j] + x[j]²) ]  +  x[i-1]² + C
                          slope m_j            intercept b_j
```

```cpp
lcInit(minX, maxX);
lcAddLine(-2 * x[0], dp[0] + x[0] * x[0]);                 // j = 0
for (int i = 1; i <= n; i++) {
    dp[i] = lcQuery(x[i - 1]) + x[i - 1] * x[i - 1] + C;   // ask at X_i
    if (i < n) lcAddLine(-2 * x[i], dp[i] + x[i] * x[i]);  // j = i becomes a line
}
```

---

## 4. Tricks

- **Maximum instead of minimum:** add `(−m, −b)` and use `−lcQuery(x)`.
- **Query x not an integer / not in a small range:** compress the query points first and use their indices, evaluating with the real value.
- **Segments instead of full lines** (a line only valid for x in `[l, r]`): Li Chao can do it by inserting into the O(log) nodes covering `[l, r]` (not in this file).
- **Sorted slopes and sorted queries** allow the classic deque version in O(1) amortised, but Li Chao is simpler and fast enough almost always.
- **On trees** (932F): merge Li Chao trees of children (small-to-large) to answer queries for every subtree.

---

## 5. Pitfalls

- **Overflow:** `m · x + b` must fit in `ll`. With `|m|, |x| ≤ 10^9` and `|b| ≤ 10^18` you are on the edge. `LC_INF = 4e18`.
- **Query outside `[lo, hi]`** silently gives wrong answers. Set the range from all the x you will query.
- **Adding the line for `j` too early** (before `dp[j]` is final), or forgetting `j = 0`.
- **The "only i" terms** are added after the query, not inside the line.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [319C Kalila and Dimna in the Logging Industry](https://codeforces.com/problemset/problem/319/C) | 2100 | the textbook `dp[j] + b[j] · a[i]` |
| [311B Cats Transport](https://codeforces.com/problemset/problem/311/B) | 2400 | k layers, each layer one CHT pass |
| [1083E The Fair Nut and Rectangles](https://codeforces.com/problemset/problem/1083/E) | 2400 | sort first, then lines |
| [631E Product Sum](https://codeforces.com/problemset/problem/631/E) | 2600 | queries for every position, no DP order |
| [932F Escape Through Leaf](https://codeforces.com/problemset/problem/932/F) | 2700 | Li Chao on a tree, merging children |
