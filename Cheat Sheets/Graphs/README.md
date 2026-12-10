# Graph Algorithms Cheat Sheet

Every topic has a **code file** (`code/*.cpp`, functions you paste into your solution) and a **note**
(`notes/*.md`, when to use it, how it works with pictures, how to call it, tricks, pitfalls, practice problems).

## How the code files work

1. Each file is either one `COPY FROM HERE` / `COPY UNTIL HERE` block, or several **independent blocks**
   between `// ===== name =====` lines. Copy only what you need.
2. Plain functions and global vectors, no classes. Names are prefixed by topic
   (`dijkstra`, `fwRun`, `sccRun`, `brAddEdge`...) so blocks never clash with each other or with the Trees / DP files.
3. A section *"your solution already has these (don't copy twice)"* lists the shared globals:
   - `int n; vector<vector<int>> adj;` for unweighted graphs,
   - `vector<vector<pair<int, ll>>> wadj;` for weighted graphs (Dijkstra),
   - `const ll INF = LLONG_MAX / 4;` and `struct Edge { int u, v; ll w; };` (edge lists).
4. Nodes are **0-based**. Input is usually 1-based: subtract 1 when reading.
5. Every DFS is written with an explicit stack, so a path of 2·10^5 nodes does not crash.
6. Each file has an example `main` inside `#ifdef LOCAL` (compile with `-DLOCAL` to run it).

## Which algorithm do I need?

![Which graph algorithm?](notes/images/graphs_chooser.png)

| Topic | Note | Code | Time |
|---|---|---|---|
| BFS, path, components, bipartite, grid | [graph_traversal.md](notes/graph_traversal.md) | [graph_traversal.cpp](code/graph_traversal.cpp) | O(n + m) |
| Dijkstra, 0-1 BFS | [dijkstra.md](notes/dijkstra.md) | [dijkstra.cpp](code/dijkstra.cpp) | O((n + m) log n) |
| Bellman-Ford (negative weights) | [bellman_ford.md](notes/bellman_ford.md) | [bellman_ford.cpp](code/bellman_ford.cpp) | O(n · m) |
| Floyd-Warshall (all pairs) | [floyd_warshall.md](notes/floyd_warshall.md) | [floyd_warshall.cpp](code/floyd_warshall.cpp) | O(n³) |
| Topological sort, DAG DP | [toposort.md](notes/toposort.md) | [toposort.cpp](code/toposort.cpp) | O(n + m) |
| Strongly connected components, 2-SAT | [scc.md](notes/scc.md) | [scc.cpp](code/scc.cpp) | O(n + m) |
| Bridges, articulation points | [bridges.md](notes/bridges.md) | [bridges.cpp](code/bridges.cpp) | O(n + m) |
| Minimum spanning tree (Kruskal) | [mst.md](notes/mst.md) | [mst.cpp](code/mst.cpp) | O(m log m) |

Trees are graphs too: for LCA, Euler tours, subtree queries and DSU see the [Trees section](../Trees/README.md).

The pictures are drawn with LaTeX (TikZ). Their sources are in `notes/images/src/`; after editing
one, run `./build.sh` there (or `./build.sh 'scc_*'`) to regenerate the PNGs. Needs `tectonic` and `pdftocairo`.

## Learning order

1. `graph_traversal` (BFS, components) — most graph problems start here.
2. `dijkstra`, then `toposort` and `mst`.
3. `scc`, `bridges`, `floyd_warshall`, `bellman_ford` when a problem needs them.

## Graph size guide

| Limits | What fits |
|---|---|
| n, m ≤ 2·10^5 – 10^6 | BFS, DFS, Dijkstra, toposort, SCC, bridges, Kruskal |
| n ≤ 5000 | O(n²): BFS from every node, Prim on a dense graph |
| n ≤ 400 – 500 | Floyd-Warshall O(n³) |
| n · m ≤ 10^7 – 10^8 | Bellman-Ford |

## Pitfalls that apply to everything here

- **Directed vs undirected:** for an undirected edge, push it in **both** adjacency lists.
- **Overflow:** distances can reach 10^14. Use `ll` and `INF = LLONG_MAX / 4` (so `INF + w` is still safe); never `INT_MAX`.
- **1-based input:** subtract 1 when reading, add 1 when printing.
- **Multiple test cases:** `adj.assign(n, {})` (and the other `...Init` calls) at the start of every test.
- **Multi-edges and self-loops:** the code handles them; make sure the problem's definition matches (e.g. two parallel edges are not bridges).
