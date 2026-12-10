# Bitmask DP

**Code:** [`bitmask_dp.cpp`](../code/bitmask_dp.cpp)

> **In one sentence:** when the state is "which of the n ≤ 20 items are already used", store that set as the bits of one integer and use it as an array index.

---

## 1. When do I reach for it?

- **n ≤ 20** (sometimes ≤ 23) is the biggest hint.
- *"Visit every city exactly once"* (travelling salesman), *"order all n things"*.
- *"Assign n workers to n jobs"*, *"split items into groups"*, *"pack all items into the fewest bins"*.
- Trying every **order** is n! (too slow at 2.4·10^18 for n = 20), but every **set** is only 2^n ≈ 10^6.

The sign: the future only depends on **which** items are used (and maybe the last one), not on the order they were used in.

---

## 2. The idea (in pictures)

![a set stored as bits, and one TSP step](images/bitmask_mask.png)

Bit tricks you will use all the time:

| Code | Meaning |
|---|---|
| `mask >> i & 1` | is item `i` in the set? |
| `mask \| (1 << i)` | add item `i` |
| `mask & ~(1 << i)` | remove item `i` |
| `(1 << n) - 1` | the set of all `n` items |
| `__builtin_popcount(mask)` | how many items are in the set |
| `for (int s = mask; s; s = (s - 1) & mask)` | every non-empty subset `s` of `mask` |

Adding an item only makes the mask **bigger as a number**, so looping `mask` from 0 upward always
handles a state after every state that leads to it.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `tsp(d)` | shortest tour 0 → every node once → 0; `d[u][v] = INF` = no edge | O(2ⁿ·n²) |
| `assignment(cost)` | worker `i` gets a different job each, min total `cost[i][job]` | O(2ⁿ·n) |
| `countHamiltonianPaths(g)` | directed paths visiting every node once (`g` = adjacency matrix) | O(2ⁿ·n²) |
| `minBins(w, cap)` | fewest bins of capacity `cap` holding all items | O(2ⁿ·n) |

```cpp
int main() {
    int n; cin >> n;
    vector<vector<ll>> d(n, vector<ll>(n));
    for (auto& row : d) for (auto& x : row) cin >> x;
    cout << tsp(d) << "\n";
}
```

**Memory check:** `dp[1 << 20][20]` of `ll` = 160 MB, usually too much. Use `int`, or drop the
second dimension if you can (like `assignment`: the next worker is `popcount(mask)`).

---

## 4. Tricks

- **Path that does not return home:** in `tsp`, the answer is just `min dp[ALL][v]`, without `+ d[v][0]`.
- **Start anywhere:** set `dp[1 << v][v] = 0` for every `v` (like `countHamiltonianPaths`).
- **"Next worker = popcount(mask)"** removes one dimension whenever items are processed in a fixed order.
- **Subset enumeration** over all masks costs O(3ⁿ) in total (n ≤ ~15): `dp[mask] = min over s ⊂ mask of dp[mask ^ s] + cost[s]`.
- **Sum over subsets** (`f[mask] = Σ g[sub]` for all `sub ⊆ mask`) in O(2ⁿ·n):
  `for i: for mask: if (mask >> i & 1) f[mask] += f[mask ^ (1 << i)];`

---

## 5. Pitfalls

- **`1 << n` with n ≥ 31** overflows an `int`: use `1LL << n` (but then the DP is too big anyway).
- **Operator precedence:** `mask & 1 << i` works, `mask & (1 << i) == 0` does **not** (`==` binds first). Add parentheses.
- **Forgetting that the order of bits is the order of items:** bit 0 is item 0, the rightmost bit.
- **Time:** 2^20 · 20 · 20 = 4·10^8, borderline. Skip states that are unreachable (`if (dp[mask][v] >= INF) continue;`).

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [580D Kefa and Dishes](https://codeforces.com/problemset/problem/580/D) | 1800 | `dp[mask][last]`, like TSP without returning |
| [16E Fish](https://codeforces.com/problemset/problem/16/E) | 1900 | probabilities over the set of alive fish |
| [8C Looking for Order](https://codeforces.com/problemset/problem/8/C) | 2000 | always take the lowest unused item first |
| [1102F Elongated Matrix](https://codeforces.com/problemset/problem/1102/F) | 2000 | Hamiltonian path over rows, fixed start |
| [11D A Simple Task](https://codeforces.com/problemset/problem/11/D) | 2200 | count cycles: start at the lowest node of the mask |
| [1238E Keyboard Purchase](https://codeforces.com/problemset/problem/1238/E) | 2200 | cost of adding one letter depends only on the mask |
