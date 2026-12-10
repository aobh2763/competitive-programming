# MST (Minimum Spanning Tree, Kruskal)

**Code:** [`mst.cpp`](../code/mst.cpp)

> **In one sentence:** sort the edges from cheapest to most expensive and keep each one that connects two parts not connected yet; the kept edges are the cheapest way to connect everything.

---

## 1. When do I reach for it?

- *"Connect all cities with roads / cables at minimum total cost."*
- *"Minimise the largest edge on the paths"* (the MST also minimises the maximum edge between any two nodes).
- *"Is edge e in some / every MST?"*, *"MST if edge e must be used"* (609E, 160D).
- Graphs where the edges are implicit (every pair with some cost) but only a few can matter (1513D, 1095F).

---

## 2. The idea (in pictures)

![Kruskal](images/mst_kruskal.png)

Why is taking the cheapest safe? Consider any cut of the nodes into two sides: the cheapest edge
crossing it can always be swapped into a spanning tree without increasing the cost. Kruskal's
"cheapest edge joining two different parts" is always such an edge.

"Different parts?" is answered by a DSU (`mstFind`), almost O(1) per edge.

---

## 3. How to use it

```cpp
vector<Edge> edges;
edges.push_back({u, v, w});
auto [cost, used] = kruskal(n, edges);
```

| Result | Meaning |
|---|---|
| `cost` | total weight of the chosen edges |
| `used` | indices into `edges` of the chosen edges |
| `used.size() == n - 1` | the graph is connected (otherwise you got a spanning **forest**) |

Time: O(m log m) for the sort.

```cpp
int main() {
    int m; cin >> n >> m;
    vector<Edge> edges(m);
    for (auto& e : edges) { cin >> e.u >> e.v >> e.w; e.u--; e.v--; }
    auto [cost, used] = kruskal(n, edges);
    if ((int)used.size() != n - 1) cout << "IMPOSSIBLE\n";
    else cout << cost << "\n";
}
```

---

## 4. Tricks

- **Maximum spanning tree:** sort in decreasing order (or negate the weights).
- **Forced edges:** process them first (add to the DSU and the cost), then run the rest.
- **Special offers + a default cost** (1095F): the cheapest node connects to everyone, add those `n − 1` edges to the offers, then Kruskal.
- **Second-best MST / MST containing edge e:** MST cost − (largest edge on the MST path between e's ends) + w(e). The "largest edge on a path" comes from [LCA](../../Trees/notes/lca.md) with max-jumps.
- **Dense graph (n ≤ 5000, every pair is an edge):** Prim with an O(n²) array is faster than sorting n² edges.

---

## 5. Pitfalls

- 1-based input: subtract 1 from `u` and `v`.
- Use `ll` for the total cost.
- If the graph is disconnected the answer is usually "impossible": check `used.size()`.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [25D Roads not only in Berland](https://codeforces.com/problemset/problem/25/D) | 1900 | DSU: find useless edges and the parts to join |
| [1095F Make It Connected](https://codeforces.com/problemset/problem/1095/F) | 1900 | add the n − 1 cheap edges, then Kruskal |
| [1513D GCD and MST](https://codeforces.com/problemset/problem/1513/D) | 2000 | implicit edges, take cheap ones greedily |
| [609E Minimum spanning tree for each edge](https://codeforces.com/problemset/problem/609/E) | 2100 | MST + max edge on a tree path |
| [1108F MST Unification](https://codeforces.com/problemset/problem/1108/F) | 2100 | equal weights: which edges are interchangeable |
