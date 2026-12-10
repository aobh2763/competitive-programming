# Bridges & Articulation Points

**Code:** [`bridges.cpp`](../code/bridges.cpp)

> **In one sentence:** one DFS finds every edge (bridge) and every node (articulation point) whose removal would split the graph, by checking how high each subtree can climb back.

---

## 1. When do I reach for it?

- *"Which roads, if destroyed, disconnect two cities?"* → bridges.
- *"Which servers are single points of failure?"* → articulation points.
- *"Orient every road so that the city stays strongly connected"* → possible iff there is no bridge (118E).
- **Bridge tree:** shrink every 2-edge-connected part (what remains after deleting bridges) into one node; the result is a tree. Then use tree tools (diameter, LCA) on it (1000E).

Undirected graphs only.

---

## 2. The idea (in pictures)

![tin and low](images/bridges_low.png)

- `tin[v]` = when the DFS first visited `v`.
- `low[v]` = the smallest `tin` that `v`'s DFS subtree can reach using **one** non-tree (back) edge.
- Tree edge `p — v` is a **bridge** iff `low[v] > tin[p]`: nothing under `v` has another way up to `p` or above.
- `p` is an **articulation point** iff some child has `low[v] >= tin[p]` (for the DFS root: iff it has 2+ children).

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `brInit(n)` | `n` nodes, no edges | O(n) |
| `brAddEdge(u, v)` | undirected edge with id 0, 1, 2, ... (call order) | O(1) |
| `brRun()` | fills `isBridge[id]` and `isCut[v]` | O(n + m) |

```cpp
int main() {
    int m; cin >> n >> m;
    brInit(n);
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) { cin >> a >> b; a--; b--; brAddEdge(a, b); }
    brRun();
    for (int id = 0; id < m; id++)
        if (isBridge[id]) cout << e[id].first + 1 << " " << e[id].second + 1 << "\n";
}
```

**2-edge-connected components** (for the bridge tree): run [findComponents](graph_traversal.md)-style
BFS but never walk over an edge with `isBridge[id]`. Then connect the components with the bridges.

---

## 4. Tricks

- **Parallel edges:** two edges between the same nodes are never bridges; the code compares edge **ids**, not the parent node, so this is handled.
- **Fewest edges to add so there is no bridge:** in the bridge tree, `(leaves + 1) / 2`.
- **Biconnected components** (for articulation points) need a stack of edges; rarely needed in Codeforces Div 2.

---

## 5. Pitfalls

- Skipping the **parent node** instead of the **parent edge** breaks on parallel edges.
- The graph may be disconnected: `brRun` starts a DFS from every unvisited node.
- `isBridge` is indexed by **edge id** (order of `brAddEdge` calls), not by node.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [118E Bertown roads](https://codeforces.com/problemset/problem/118/E) | 2000 | no bridge ⇔ orientable; orient by DFS |
| [1000E We Need More Bosses](https://codeforces.com/problemset/problem/1000/E) | 2100 | bridge tree + its diameter |
| [732F Tourist Reform](https://codeforces.com/problemset/problem/732/F) | 2300 | largest 2-edge-connected part, orient the rest |
