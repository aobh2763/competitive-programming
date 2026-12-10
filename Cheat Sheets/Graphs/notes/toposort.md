# Topological Sort

**Code:** [`toposort.cpp`](../code/toposort.cpp)

> **In one sentence:** list the nodes of a directed graph so every edge points forward (`u → v` means `u` comes first); it exists exactly when the graph has no cycle.

---

## 1. When do I reach for it?

- *"Task u must be done before task v. Find a valid order"* (courses, build steps, recipes).
- *"Is there a cycle in this directed graph?"*
- *"Is there an alphabet order that makes these words sorted?"* (510C).
- **DP on a DAG:** longest path, number of paths, best score along a path. You need the nodes in an order where every edge's start is processed first: that is a topological order.

---

## 2. The idea (in pictures)

![Kahn's algorithm](images/topo_kahn.png)

`indeg[v]` = how many edges still point into `v`. Nodes with `indeg = 0` are ready. Taking a ready
node removes its outgoing edges, which may make other nodes ready. If you get stuck before taking
every node, the remaining nodes are on (or behind) a cycle.

---

## 3. How to use it

`adj` is **directed**: `adj[u].push_back(v)` means "`u` before `v`".

| Call | Meaning | Time |
|---|---|---|
| `topoSort()` | a valid order; `order.size() < n` ⇔ there is a cycle | O(n + m) |
| `topoSortSmallest()` | the lexicographically smallest valid order | O((n + m) log n) |
| `longestPathDag()` | `len[v]` = most edges on a path ending at `v` (empty if there is a cycle) | O(n + m) |

```cpp
int main() {
    int m; cin >> n >> m;
    adj.assign(n, {});
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b; a--; b--;
        adj[a].push_back(b);
    }
    vector<int> order = topoSort();
    if ((int)order.size() < n) { cout << "IMPOSSIBLE\n"; return 0; }
    for (int v : order) cout << v + 1 << " ";
}
```

**Your own DP on a DAG** follows `longestPathDag`: walk `order` and push values forward.

```cpp
vector<ll> ways(n, 0); ways[0] = 1;                       // number of paths from 0
for (int v : order) for (int u : adj[v]) ways[u] = (ways[u] + ways[v]) % MOD;
```

---

## 4. Tricks

- **Unique order?** It is unique iff the ready queue never holds two nodes at once.
- **Largest order:** use a max-heap. Smallest order *with the reversed meaning* (e.g. "give small labels to early nodes") is usually: reverse all edges, take the **largest** ready node, and reverse the result.
- **Undirected edges you may orient** (1385E): take a topological order of the directed part, then point every undirected edge from the earlier node to the later one.
- **Directed graph with cycles but you still want DP:** first shrink cycles with [SCC](scc.md).

---

## 5. Pitfalls

- Edge direction: decide once whether `a b` means "a before b" or "b depends on a".
- A topological order is **not** unique; if the checker wants a specific one, read the statement.
- `topoSort` on an undirected graph makes no sense (every edge is a 2-cycle).

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [510C Fox And Names](https://codeforces.com/problemset/problem/510/C) | 1600 | build letter edges, detect a cycle |
| [919D Substring](https://codeforces.com/problemset/problem/919/D) | 1700 | DP over a topological order, 26 counters |
| [1385E Directing Edges](https://codeforces.com/problemset/problem/1385/E) | 2000 | orient edges by topological position |
