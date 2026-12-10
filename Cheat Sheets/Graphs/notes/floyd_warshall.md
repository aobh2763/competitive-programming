# Floyd-Warshall

**Code:** [`floyd_warshall.cpp`](../code/floyd_warshall.cpp)

> **In one sentence:** three nested loops that compute the shortest distance between **every pair** of nodes in O(n³), allowing one more "middle node" each round.

---

## 1. When do I reach for it?

- You need distances between **many / all pairs** and **n ≤ ~400–500**.
- Negative weights (but no negative cycle) are fine, and it detects negative cycles.
- *"Can i reach j?"* for every pair (transitive closure): same loops with `bool` (or `bitset` for n ≤ 2000).
- *"Nodes are removed / added one by one, print the sum of all distances"* (295B): the order of `k` is yours to choose.

---

## 2. The idea (in pictures)

![going through k](images/floyd_k.png)

`d[i][j]` starts as the direct edge (or `INF`). Round `k` lets every path use node `k` in the middle.
After the last round every node may be used, so the distances are final.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `fwInit(n)` | no edges, `fwDist[i][i] = 0` | O(n²) |
| `fwAddEdge(u, v, w)` | undirected edge (`fwAddEdge(u, v, w, true)` = only `u → v`); keeps the cheapest of parallel edges | O(1) |
| `fwRun()` | compute all distances | O(n³) |
| `fwDist[u][v]` | cheapest cost `u → v` (`INF` = unreachable) | O(1) |
| `fwPath(u, v)` | the nodes on that path | O(path) |
| `fwHasNegativeCycle()` | some node reaches itself with cost < 0 | O(n) |

```cpp
int main() {
    int m, q; cin >> n >> m >> q;
    fwInit(n);
    for (int i = 0; i < m; i++) {
        int a, b; ll w; cin >> a >> b >> w; a--; b--;
        fwAddEdge(a, b, w);
    }
    fwRun();
    while (q--) {
        int a, b; cin >> a >> b; a--; b--;
        cout << (fwDist[a][b] == INF ? -1 : fwDist[a][b]) << "\n";
    }
}
```

---

## 4. Tricks

- **Reachability:** `reach[i][j] |= reach[i][k] && reach[k][j]`, or with bitsets: `if (reach[i][k]) reach[i] |= reach[k];` (≈ n³ / 64).
- **Adding one edge later** (u, v, w) in O(n²): `d[i][j] = min(d[i][j], d[i][u] + w + d[v][j], d[i][v] + w + d[u][j])`.
- **Nodes appear one at a time:** use the newly added node as `k` (that is the whole idea of 295B).
- **Minimax path** (smallest possible largest edge): replace `+` by `max` and keep `min`.

---

## 5. Pitfalls

- **`k` must be the outer loop.** Putting it inside gives wrong answers.
- `INF + INF` overflows: the code skips `INF` entries before adding.
- With negative cycles, distances through them are meaningless (and can underflow). Check `fwHasNegativeCycle()` first.
- n = 1000 is already 10^9 operations: too slow.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [295B Greg and Graph](https://codeforces.com/problemset/problem/295/B) | 1700 | add nodes in reverse, each one is a new `k` |
| [1204C Anna, Svyatoslav and Maps](https://codeforces.com/problemset/problem/1204/C) | 1700 | all-pairs BFS/Floyd, then greedy |
| [33B String Problem](https://codeforces.com/problemset/problem/33/B) | 1800 | Floyd on the 26 letters |
