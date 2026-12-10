# Graph Traversal (BFS, Components, Bipartite, Grid)

**Code:** [`graph_traversal.cpp`](../code/graph_traversal.cpp)

> **In one sentence:** BFS explores a graph ring by ring from a start node, so the first time it reaches a node is through a path with the **fewest edges**.

---

## 1. When do I reach for it?

- *"Minimum number of moves / steps / edges"* and every move costs the same.
- Mazes and grids (*"fewest steps from S to E, `#` are walls"*), knight moves, button presses.
- *"How many groups / islands / components?"*, *"is the graph connected?"*
- *"Split people into two teams so that enemies are in different teams"* (bipartite).

If edges have **different** weights, BFS is wrong: use [Dijkstra](dijkstra.md).

---

## 2. The idea (in pictures)

BFS keeps a queue. It starts with the source, and every node it takes out pushes its
not-yet-seen neighbours to the back. So nodes leave the queue in order of distance: all of distance 1,
then all of distance 2, and so on.

![BFS rings](images/graph_bfs.png)

The same walk can colour the graph with two colours (bipartite check):

![bipartite: even vs odd cycle](images/graph_bipartite.png)

---

## 3. How to use it

Fill the usual global `adj` first (`adj[a].push_back(b); adj[b].push_back(a);` for an undirected edge).

| Call | Meaning | Time |
|---|---|---|
| `graphBfs(src)` | `dist[v]` = fewest edges from `src` (`-1` = unreachable) | O(n + m) |
| `bfsPath(t)` | the nodes on a shortest path `src → t` (empty if unreachable) | O(path) |
| `findComponents()` | number of connected groups; `compId[v]` = group of `v` | O(n + m) |
| `isBipartite()` | can the graph be 2-coloured? colours in `bipColor` | O(n + m) |
| `gridBfs(g, sr, sc)` | `d[r][c]` = fewest steps on a grid of `.` and `#` (`-1` = unreachable) | O(R·C) |

```cpp
int main() {
    int m; cin >> n >> m;
    adj.assign(n, {});
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b; a--; b--;
        adj[a].push_back(b); adj[b].push_back(a);
    }
    vector<int> dist = graphBfs(0);
    if (dist[n - 1] == -1) { cout << "IMPOSSIBLE\n"; return 0; }
    vector<int> path = bfsPath(n - 1);
    cout << path.size() << "\n";
    for (int v : path) cout << v + 1 << " ";
}
```

---

## 4. Tricks

- **Many sources** ("distance to the nearest hospital for every cell"): push all sources at distance 0 before the loop.
- **States instead of nodes:** a "node" can be `(cell, keys held)` or `(position, direction)`. Turn it into one integer (`id = cell * 4 + dir`) and BFS as usual.
- **8 directions / knight moves:** only change the `dr` / `dc` arrays in `gridBfs`.
- **Directed graphs:** BFS works the same; only add `adj[a].push_back(b)`.
- **Path on a grid:** keep a `parent` grid (or the direction you came from) like `bfsParent`.

---

## 5. Pitfalls

- Mark a node as seen **when you push it**, not when you pop it, or the same node enters the queue many times.
- `findComponents` is for **undirected** graphs. In a directed graph use [SCC](scc.md).
- Recursive DFS on a path of 2·10^5 nodes can overflow the stack; every function here uses a queue or an explicit stack.
- Input is usually 1-based: subtract 1.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [862B Mahmoud and Ehab and the bipartiteness](https://codeforces.com/problemset/problem/862/B) | 1300 | 2-colouring, count the two sides |
| [520B Two Buttons](https://codeforces.com/problemset/problem/520/B) | 1400 | BFS over numbers (states) |
| [977E Cyclic Components](https://codeforces.com/problemset/problem/977/E) | 1500 | components + degree check |
| [1144F Graph Without Long Directed Paths](https://codeforces.com/problemset/problem/1144/F) | 1700 | bipartite colouring gives the direction |
| [1365D Solve The Maze](https://codeforces.com/problemset/problem/1365/D) | 1700 | grid BFS from the exit |
| [1037D Valid BFS?](https://codeforces.com/problemset/problem/1037/D) | 1700 | understanding the BFS queue order |
