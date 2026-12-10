# Heavy-Light Decomposition (HLD)

**Code:** [`hld.cpp`](../code/hld.cpp)
**Prerequisites:** [segment tree](segtree.md) (or [Fenwick](fenwick.md)), [tree basics](tree_basics.md)

> **In one sentence:** renumber the tree's nodes so that **any path u → v becomes a few ranges of an array** (at most ~2 log n), then use a normal segment tree on those ranges.

---

## 1. When do I reach for it?

- *"Change the value of node v"* **and** *"print the sum / max of the values on the path u → v"*.
- *"Add x to every node on the path u → v"* (HLD + [lazy segment tree](lazy_segtree.md)).
- Path queries **and** subtree queries in the same problem.

If the values never change, [binary lifting](lca.md) is easier. If you only need subtrees, the [Euler tour](tree_basics.md) is enough.

---

## 2. The idea

### Step 1: pick a heavy child

For every node, the child with the **biggest subtree** is its *heavy* child. Heavy edges glue nodes into long vertical **chains**.

### Step 2: number the nodes, heavy child first

Do a DFS that always visits the heavy child **first**. Then every chain gets **consecutive** positions in the flattened array:

![Heavy chains and the flattened array](images/hld_chains.png)

Bonus: subtrees are still contiguous (`hldSubtreeRange`), exactly like the [Euler tour](tree_basics.md).

### Step 3: answer a path by hopping chains

To cover the path `u → v`: while u and v are on different chains, take the piece from u up to the **top of its chain** (one range!) and jump to the parent of that top. Always move the one whose chain-top is **deeper**. When they share a chain, take the final piece between them.

![Path 6 to 7 becomes three ranges](images/hld_path.png)

**Why only log n hops?** Every time you leave a chain through a *light* edge, the subtree size at least doubles, and it can only double log n times.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `hldBuild(root)` | after filling `adj` | O(n) |
| `hldPos[v]` | v's index in the flattened array | O(1) |
| `hldPathRanges(u, v)` | `vector<pair<int,int>>` of inclusive ranges covering the path | O(log n) |
| `hldPathRanges(u, v, true)` | same, but skips the LCA node (edge values) | O(log n) |
| `hldSubtreeRange(v)` | `{l, r}` covering v's subtree | O(1) |
| `hldLca(u, v)` | LCA as a bonus | O(log n) |

A path query then costs O(log n) ranges × O(log n) per range = **O(log² n)**.

### Full example — CSES "Path Queries II" (change node value / max on path)

Paste `hld.cpp` **and** `segtree.cpp` (with the max settings).

```cpp
// segtree settings:  SEG_EMPTY = LLONG_MIN;  segCombine = max(a, b)
int main() {
    int q; cin >> n >> q;
    vector<ll> val(n);
    for (auto& x : val) cin >> x;
    adj.assign(n, {});
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b; a--; b--;
        adj[a].push_back(b); adj[b].push_back(a);
    }
    hldBuild(0);
    vector<ll> flat(n);
    for (int v = 0; v < n; v++) flat[hldPos[v]] = val[v];
    segBuild(flat);

    while (q--) {
        int type; cin >> type;
        if (type == 1) {
            int s; ll x; cin >> s >> x; s--;
            segSet(hldPos[s], x);
        } else {
            int a, b; cin >> a >> b; a--; b--;
            ll best = LLONG_MIN;
            for (auto [l, r] : hldPathRanges(a, b)) best = max(best, segQuery(l, r));
            cout << best << " ";
        }
    }
}
```

**Path update** (add x to all nodes on the path) with the lazy tree:
```cpp
for (auto [l, r] : hldPathRanges(a, b)) lazyAdd(l, r, x);
```

**Subtree** query/update:
```cpp
auto [l, r] = hldSubtreeRange(v);
segQuery(l, r);   // or lazyAdd(l, r, x)
```

---

## 4. Values on EDGES instead of nodes

Store each edge's weight on its **lower** endpoint (the child): for edge `(a, b)` with `hldParent[b] == a`, put the weight at `flat[hldPos[b]]`. The root stores nothing.

For a path query, the LCA's stored value belongs to the edge **above** the LCA, which is not on the path, so skip it:
```cpp
hldPathRanges(u, v, true)
```

---

## 5. Pitfalls

- It's the most code in this folder: if values don't change, use binary lifting.
- Move the node whose **chain-top is deeper**, not the node that is deeper (the code does this).
- Map nodes to positions: **always** `hldPos[v]`, never `v`, when talking to the segment tree.
- The ranges from `hldPathRanges` are **not** in path order. Fine for sum/min/max; for order-sensitive merges (e.g. "concatenate strings along the path") you need extra care.
- Multiple test cases: `adj.assign(n, {})` and `hldBuild` again.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [165D — Beard Graph](https://codeforces.com/problemset/problem/165/D) | 2100 | values on EDGES, updates + path queries (section 4) |
| [343D — Water Tree](https://codeforces.com/problemset/problem/343/D) | 2100 | subtree assign + path assign with a lazy tree |
| [1843F2 — Omsk Metro (hard version)](https://codeforces.com/problemset/problem/1843/F2) | 2300 | order-sensitive merge along a path (max subarray sum) |
| [916E — Jamie and Tree](https://codeforces.com/problemset/problem/916/E) | 2400 | subtree queries when the root keeps changing |
