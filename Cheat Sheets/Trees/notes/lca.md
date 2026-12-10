# LCA (Lowest Common Ancestor) — Binary Lifting

**Code:** [`lca.cpp`](../code/lca.cpp)

> **In one sentence:** after O(n log n) preparation, find the closest common ancestor of any two nodes, the distance between them, or "the node k steps above v" in O(log n).

---

## 1. When do I reach for it?

- *"q queries: distance between u and v in a tree."* → `lcaDist`
- *"Who is the k-th boss above employee v?"* → `kthAncestor`
- *"Is x on the path between u and v?"* → `lcaDist(u,x) + lcaDist(x,v) == lcaDist(u,v)`
- Anything about **paths** in a tree that doesn't change.

---

## 2. What is the LCA?

The **lowest common ancestor** of u and v is the deepest node that is above both (a node counts as its own ancestor).

![Three LCA examples](images/lca_examples.png)

The path from u to v always goes **u → up to the lca → down to v**, so
`distance(u, v) = depth[u] + depth[v] - 2 * depth[lca]`.

---

## 3. The idea: jumps of 1, 2, 4, 8, …

Walking up one step at a time is O(n) per query. Instead, precompute for every node `up[v][j]` = the node `2^j` steps above `v`.
Any number of steps is a sum of powers of two (its binary digits), so `k` steps take at most log k jumps. That's `kthAncestor`.

![Binary lifting jumps](images/lca_jumps.png)

### Finding the LCA in two steps

1. **Level them.** Lift the deeper node until both have the same depth.
2. **Climb together.** Try jumps from the biggest to the smallest. Take a jump **only if it lands them on different nodes**, so it never overshoots the LCA. At the end they sit just below the LCA, and the answer is their parent.

![How lca(3, 5) runs](images/lca_steps.png)

The root's parent is set to the root itself, so jumps that are too big just "stick" at the root instead of crashing.

---

## 4. How to use it

| Call | Meaning | Time |
|---|---|---|
| `lcaBuild(root)` | precompute (after filling `adj`) | O(n log n) |
| `lca(u, v)` | lowest common ancestor | O(log n) |
| `lcaDist(u, v)` | edges between u and v | O(log n) |
| `kthAncestor(v, k)` | k steps above v, or -1 | O(log n) |
| `lcaDepth[v]` | depth (root = 0) | O(1) |

### Full example — CSES "Distance Queries"
```cpp
int main() {
    int q; cin >> n >> q;
    adj.assign(n, {});
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b; a--; b--;
        adj[a].push_back(b); adj[b].push_back(a);
    }
    lcaBuild(0);
    while (q--) {
        int a, b; cin >> a >> b; a--; b--;
        cout << lcaDist(a, b) << "\n";
    }
}
```

### Full example — CSES "Company Queries I" (k-th boss)
```cpp
int x, k; cin >> x >> k; x--;
int ans = kthAncestor(x, k);
cout << (ans == -1 ? -1 : ans + 1) << "\n";
```

---

## 5. Extensions

- **Weighted distance:** also store `distRoot[v]` (sum of weights from root) in `lcaDfs`; then `distRoot[u] + distRoot[v] - 2 * distRoot[lca(u, v)]`.
- **Min/max edge on a path (no updates):** keep a second table `mn[v][j]` = min edge over those `2^j` steps, filled the same way, and combine it during the jumps.
- **Values change?** Use [HLD](hld.md) instead.

---

## 6. Pitfalls

- Call `lcaBuild` **after** all edges are read.
- Convert 1-based input.
- Memory is `n × 20` ints: 2·10⁵ nodes → 16 MB. Fine.
- Recursive DFS: fine on Codeforces; see the tree basics note about very deep trees on other judges.

---

## 7. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1328E — Tree Queries](https://codeforces.com/problemset/problem/1328/E) | 1900 | ancestor checks with `tin`/`tout` or `lca` |
| [832D — Misha, Grisha and Underground](https://codeforces.com/problemset/problem/832/D) | 1900 | combine a few `lcaDist` values |
| [191C — Fools and Roads](https://codeforces.com/problemset/problem/191/C) | 1900 | +1 at u and v, −2 at their LCA, then subtree sums |
| [1702G2 — Passable Paths (hard version)](https://codeforces.com/problemset/problem/1702/G2) | 2000 | are all these nodes on one path? `lcaDist` checks |
| [1304E — 1-Trees and Queries](https://codeforces.com/problemset/problem/1304/E) | 2000 | distances with one extra edge, plus a parity argument |
| [519E — A and B and Lecture Rooms](https://codeforces.com/problemset/problem/519/E) | 2100 | `kthAncestor` to find the middle of a path + subtree sizes |
| [609E — Minimum spanning tree for each edge](https://codeforces.com/problemset/problem/609/E) | 2100 | Kruskal + max edge on a path (the second table from section 5) |
