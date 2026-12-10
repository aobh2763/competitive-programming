# Tree Basics: DFS, Euler Tour, Diameter

**Code:** [`tree_basics.cpp`](../code/tree_basics.cpp)

> **In one sentence:** one DFS gives you each node's parent, depth, subtree size and a numbering where **every subtree is one contiguous range** — the starting point for almost every tree problem.

---

## 1. Reading a tree

A tree with `n` nodes has `n - 1` edges and no cycles. Input usually looks like:
```text
6          <- n
1 2        <- n-1 edges (1-based!)
1 3
2 4
2 5
5 6
```
Store it as an adjacency list (convert to 0-based):
```cpp
cin >> n;
adj.assign(n, {});
for (int i = 0; i < n - 1; i++) {
    int u, v; cin >> u >> v; u--; v--;
    adj[u].push_back(v);
    adj[v].push_back(u);
}
```
Sometimes the input gives **parents** instead ("p2 p3 … pn"): then `adj[p].push_back(i); adj[i].push_back(p);`.

---

## 2. What `treeDfs(root)` computes

Take the example tree rooted at 0. The DFS visits the nodes in the order `0, 1, 3, 4, 5, 2`. `tin[v]` is the position at which v is visited, and `tout[v]` is the **last** position used inside v's subtree.

| v | parent | depth | subSize | tin | tout |
|---|---|---|---|---|---|
| 0 | -1 | 0 | 6 | 0 | 5 |
| 1 | 0 | 1 | 4 | 1 | 4 |
| 2 | 0 | 1 | 1 | 5 | 5 |
| 3 | 1 | 2 | 1 | 2 | 2 |
| 4 | 1 | 2 | 2 | 3 | 4 |
| 5 | 4 | 3 | 1 | 4 | 4 |

### The Euler tour trick (the important one)

Write the nodes in visit order (`order`). **Every subtree is a contiguous range** of it:

![tin/tout and the Euler order](images/tree_euler.png)

So "sum of values in the subtree of v" becomes "sum of `flat[tin[v] .. tout[v]]`", where `flat[tin[v]] = value[v]`. Put `flat` into a [Fenwick](fenwick.md) or [segment tree](segtree.md) and you can update nodes and query subtrees in O(log n).

**Ancestor test for free:** u is an ancestor of v ⟺ v's range sits inside u's range:
`tin[u] <= tin[v] && tout[v] <= tout[u]` (that's `isAncestor`).

---

## 3. Diameter (longest path)

Two BFS runs:
1. BFS from any node; the farthest node `a` is one end of a longest path.
2. BFS from `a`; the farthest distance is the diameter.

![Diameter with two BFS runs](images/tree_diameter.png)

`bfsDist(src)` is also handy on its own (distances from a node in any unweighted graph).

---

## 4. How to use it

| Call / array | Meaning |
|---|---|
| `treeDfs(root)` | fills everything below, O(n) |
| `parent[v]`, `depth[v]`, `subSize[v]` | as in the table |
| `tin[v]`, `tout[v]`, `order[p]` | Euler tour (subtree = `tin[v]..tout[v]`) |
| `isAncestor(u, v)` | O(1) |
| `bfsDist(src)` | vector of distances (edges) from src |
| `treeDiameter()` | length of the longest path, in edges |

### Full example — CSES "Subordinates"
For every employee print how many people are below them.
```cpp
int main() {
    cin >> n;
    adj.assign(n, {});
    for (int i = 1; i < n; i++) {
        int boss; cin >> boss; boss--;
        adj[boss].push_back(i); adj[i].push_back(boss);
    }
    treeDfs(0);
    for (int v = 0; v < n; v++) cout << subSize[v] - 1 << " ";
}
```

### Full example — CSES "Subtree Queries"
Change a node's value / print the sum of a subtree. Combine with `fenwick.cpp`:
```cpp
treeDfs(0);
fenInit(n);
for (int v = 0; v < n; v++) fenAdd(tin[v], val[v]);
// change value of v to x:
fenAdd(tin[v], x - val[v]); val[v] = x;
// sum of subtree of v:
fenSum(tin[v], tout[v]);
```

---

## 5. Pitfalls

- Input is usually **1-based** — subtract 1.
- **Multiple tests:** `adj.assign(n, {})` every test, or old edges stay.
- **Deep trees:** a path of 2·10⁵ nodes means recursion depth 2·10⁵. That's fine on Codeforces (big stack), but can crash on some other judges. If it does, see the iterative version in the git history.
- A **forest** (several trees): loop over all nodes and call the DFS on each unvisited one.
- `tout` here is **inclusive** (last position of the subtree).

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [115A — Party](https://codeforces.com/problemset/problem/115/A) | 900 | answer = maximum depth in a forest |
| [1676G — White-Black Balanced Subtrees](https://codeforces.com/problemset/problem/1676/G) | 1300 | compute something for every subtree from its children |
| [580C — Kefa and Park](https://codeforces.com/problemset/problem/580/C) | 1500 | DFS carrying a state from parent to child |
| [1881F — Minimum Maximum Distance](https://codeforces.com/problemset/problem/1881/F) | 1700 | two-BFS diameter trick, between marked nodes only |
| [1805D — A Wide, Wide Graph](https://codeforces.com/problemset/problem/1805/D) | 1800 | distances from both ends of the diameter |
| [383C — Propagating tree](https://codeforces.com/problemset/problem/383/C) | 2000 | Euler tour + Fenwick (sign depends on depth parity) |
