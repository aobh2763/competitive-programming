# SCC (Strongly Connected Components)

**Code:** [`scc.cpp`](../code/scc.cpp)

> **In one sentence:** in a directed graph, split the nodes into groups where everyone can reach everyone; shrinking each group to one node leaves a graph without cycles.

---

## 1. When do I reach for it?

- *"Which nodes can reach each other in both directions?"*
- *"Directed graph with cycles, and you want a DP over paths"*: shrink the cycles first, then do the DP on the DAG.
- *"Fewest edges to add so that everything is reachable from everything"*: `max(#sources, #sinks)` of the condensed DAG (if it has more than one node).
- **2-SAT** (*"choose true/false for each variable so that every clause (a or b) holds"*): nodes `x` and `not x`; satisfiable iff no `x` is in the same SCC as `not x`.

---

## 2. The idea (in pictures)

![SCCs and the condensed DAG](images/scc_condense.png)

`sccRun` uses **Kosaraju's** two passes:

1. DFS the graph and record the order in which nodes **finish**.
2. Reverse every edge. Take nodes in reverse finishing order; from each one not taken yet,
   everything it reaches in the reversed graph (and is not taken yet) is exactly its SCC.

The node that finishes last is in a "source" SCC. In the reversed graph, that SCC cannot leave
itself into a new SCC, so the second DFS only collects its own group.

---

## 3. How to use it

`adj` is **directed**.

| Call | Meaning | Time |
|---|---|---|
| `sccRun()` | number of SCCs; `sccId[v]` = SCC of `v` | O(n + m) |
| `sccCondense()` | `dag[c]` = SCCs reachable by one edge from SCC `c` (no duplicates) | O(n + m log m) |

`sccId` is a **topological order** of the condensed DAG: every edge goes from a smaller id to a larger one.

```cpp
int cnt = sccRun();
vector<vector<int>> dag = sccCondense();
// value of an SCC = sum of its nodes' values; best path sum in the DAG:
vector<ll> val(cnt, 0), best(cnt, 0);
for (int v = 0; v < n; v++) val[sccId[v]] += a[v];
for (int c = cnt - 1; c >= 0; c--) {                       // sinks first
    best[c] = val[c];
    for (int d : dag[c]) best[c] = max(best[c], val[c] + best[d]);
}
```

**2-SAT** with `n` variables: node `2*i` = "x_i true", `2*i+1` = "x_i false".
A clause `(a or b)` adds the edges `not a → b` and `not b → a`.
After `sccRun()`, `x_i` is true iff `sccId[2*i] > sccId[2*i+1]` (the true node comes later in topological order).

---

## 4. Tricks

- **Sources / sinks:** an SCC with no incoming (outgoing) edge in `dag`. Count them with an in-degree array.
- **"Which nodes can reach every node?"**: only possible if the condensed DAG has exactly **one** source SCC; then the answer is the nodes of that SCC (check it really reaches all, e.g. with one BFS).
- **Cycle exists?** iff some SCC has more than one node (or a self-loop).

---

## 5. Pitfalls

- Directed graphs only. Undirected "groups" are [components](graph_traversal.md); undirected "no single edge disconnects it" is [bridges](bridges.md).
- The order of ids is the opposite of Tarjan's (which numbers sinks first). Check the comment in the file before relying on it.
- Recursive DFS on 2·10^5 nodes can crash; this one is iterative.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [427C Checkposts](https://codeforces.com/problemset/problem/427/C) | 1700 | min per SCC, count the ways |
| [999E Reachability from the Capital](https://codeforces.com/problemset/problem/999/E) | 2000 | count source SCCs |
| [1137C Museums Tour](https://codeforces.com/problemset/problem/1137/C) | 2500 | SCC on (city, day) states + DAG DP |
