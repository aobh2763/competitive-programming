# Dijkstra & 0-1 BFS

**Code:** [`dijkstra.cpp`](../code/dijkstra.cpp)

> **In one sentence:** with non-negative edge weights, repeatedly "finish" the unfinished node with the smallest distance; a min-heap finds it, so all shortest paths from one source take O((n + m) log n).

---

## 1. When do I reach for it?

- *"Cheapest / fastest route from A to B"* (or from A to everyone) and the weights are **≥ 0**.
- Weights only **0 or 1** (*"moving right is free, breaking a wall costs 1"*) → `zeroOneBfs`, which is O(n + m).
- All weights equal → plain [BFS](graph_traversal.md) is enough.
- A negative weight anywhere → [Bellman-Ford](bellman_ford.md).

---

## 2. The idea (in pictures)

![Dijkstra run](images/dijkstra_run.png)

- `dist[src] = 0`, everything else `INF`; the heap holds `(distance, node)` pairs.
- Pop the smallest pair. If it is **outdated** (a better distance was found after it was pushed), skip it.
- Otherwise the node is finished: try every edge out of it ("relax"), and push every neighbour that got cheaper.

Why is a popped node final? Any other route to it must leave the finished region through some node
that is at least as far, and adding non-negative edges cannot make it cheaper.

---

## 3. How to use it

```cpp
wadj.assign(n, {});
wadj[u].push_back({v, w});          // directed edge u -> v
wadj[v].push_back({u, w});          // add this too if the edge is undirected
```

| Call | Meaning | Time |
|---|---|---|
| `dijkstra(src)` | `dist[v]` = cheapest cost `src → v` (`INF` = unreachable) | O((n + m) log n) |
| `dijkstraPath(t)` | the nodes on a cheapest path `src → t` (empty if unreachable) | O(path) |
| `zeroOneBfs(src)` | same answer when every weight is 0 or 1 | O(n + m) |

```cpp
int main() {
    int m; cin >> n >> m;
    wadj.assign(n, {});
    for (int i = 0; i < m; i++) {
        int a, b; ll w; cin >> a >> b >> w; a--; b--;
        wadj[a].push_back({b, w});
    }
    vector<ll> dist = dijkstra(0);
    for (int v = 0; v < n; v++) cout << (dist[v] == INF ? -1 : dist[v]) << " ";
}
```

---

## 4. Tricks

- **Many sources:** push all of them with distance 0 at the start (or add a fake node with 0-edges to all of them).
- **Distances *to* a target from everyone:** run Dijkstra from the target on the **reversed** graph.
- **"Is edge (u, v, w) on some shortest path from s to t?"** ⇔ `distS[u] + w + distT[v] == distS[t]`, with `distT` from the reversed graph.
- **Extra state** (*"you may use one free ticket"*, *"the current speed"*): node = `(v, state)`, e.g. `id = v * 2 + usedTicket`. 1915G and 1473E are like this.
- **Count shortest paths:** when `dist[v] + w == dist[u]`, add `ways[v]` to `ways[u]`; when strictly smaller, reset `ways[u] = ways[v]`.

---

## 5. Pitfalls

- **Negative weights** silently give wrong answers.
- **`int` overflow:** distances can reach 10^5 · 10^9 = 10^14. Use `ll` and `INF = LLONG_MAX / 4`.
- **Forgot the outdated check** (`if (dv > dist[v]) continue;`): still correct but can be O(m²) slow.
- **Undirected edge** = push it in both lists.
- `priority_queue` is a **max**-heap by default; the `greater<>` in the code makes it a min-heap.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1063B Labyrinth](https://codeforces.com/problemset/problem/1063/B) | 1800 | 0-1 BFS on a grid |
| [1076D Edge Deletion](https://codeforces.com/problemset/problem/1076/D) | 1800 | keep the shortest-path tree edges |
| [1915G Bicycles](https://codeforces.com/problemset/problem/1915/G) | 1800 | Dijkstra on (node, best bike) states |
| [20C Dijkstra?](https://codeforces.com/problemset/problem/20/C) | 1900 | the plain algorithm + printing the path |
| [545E Paths and Trees](https://codeforces.com/problemset/problem/545/E) | 2000 | cheapest shortest-path tree |
| [1473E Minimum Path](https://codeforces.com/problemset/problem/1473/E) | 2400 | Dijkstra with 4 extra states per node |
