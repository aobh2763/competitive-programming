# DSU (Union-Find)

**Code:** [`dsu.cpp`](../code/dsu.cpp)

> **In one sentence:** keeps track of **groups**; merging two groups and asking "are these two in the same group?" both take (almost) O(1).

---

## 1. When do I reach for it?

- *"Roads are built one by one; after each, print the number of connected components / size of the biggest one."*
- *"Are u and v connected?"* when edges are only **added**, never removed.
- **Kruskal's MST** (cheapest set of edges connecting everything).
- *"Does this edge create a cycle?"* (undirected).
- *"These items are equivalent to each other — group them"* (equal strings, same letters, friends of friends…).

---

## 2. The idea: everyone points to a boss

Each group is a little tree. Every node points to a parent; the **root is the boss** of the group. Two nodes are in the same group exactly when they have the same boss.

![dsuInit and three dsuUnite calls](images/dsu_unions.png)

- **Finding the boss** (`dsuFind`): follow the arrows up to the root.
- **Merging** (`dsuUnite`): find both bosses and make the boss of the **smaller** group point to the boss of the bigger one. This keeps the trees short.
- **Path compression:** while climbing, make nodes point higher up, so the next search is shorter:

![Path compression during dsuFind(4)](images/dsu_compress.png)

With both tricks each operation is effectively constant time.

---

## 3. How to use it

| Call | Meaning |
|---|---|
| `dsuInit(n)` | nodes `0..n-1`, each alone |
| `dsuUnite(a, b)` | merge; returns `false` if they were already together |
| `dsuSame(a, b)` | same group? |
| `dsuGroupSize(v)` | size of v's group |
| `dsuGroups` | number of groups right now (variable) |
| `dsuFind(v)` | the boss of v (use it as a "group id") |

### Full example — CSES "Road Construction"
After each new road print the number of components and the size of the largest one.

```cpp
int main() {
    int n, m; cin >> n >> m;
    dsuInit(n);
    int biggest = 1;
    while (m--) {
        int a, b; cin >> a >> b; a--; b--;
        dsuUnite(a, b);
        biggest = max(biggest, dsuGroupSize(a));
        cout << dsuGroups << " " << biggest << "\n";
    }
}
```

### Kruskal's MST in 6 lines
```cpp
sort(edges.begin(), edges.end());                 // edges = {w, u, v}
dsuInit(n);
ll total = 0;
for (auto [w, u, v] : edges)
    if (dsuUnite(u, v)) total += w;               // keep edge only if it joins 2 groups
if (dsuGroups > 1) /* graph is disconnected: impossible */;
```

### Cycle detection
```cpp
if (!dsuUnite(u, v)) cout << "edge u-v closes a cycle\n";
```

---

## 4. Tricks

- **Edges get removed?** DSU can't delete. If you know all queries in advance, process them **in reverse**: deletions become additions.
- **Group data:** keep extra info (sum, min, a list…) at the boss, and merge it inside `dsuUnite` next to `dsuSize[a] += dsuSize[b]`.
- **Bipartite / "enemies" check:** use `2n` nodes: `v` and `v + n` ("v's opposite side"). For "u and v are on different sides": `dsuUnite(u, v + n); dsuUnite(u + n, v);`. Contradiction if `dsuSame(v, v + n)`.

---

## 5. Pitfalls

- Never compare `dsuParent[a] == dsuParent[b]` — always compare `dsuFind(a) == dsuFind(b)`.
- Sizes are correct only at the boss: use `dsuGroupSize(v)`, not `dsuSize[v]`.
- DSU says *whether* things are connected, not *how* (no paths, no distances).
- Multiple test cases: `dsuInit(n)` again.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [277A — Learning Languages](https://codeforces.com/problemset/problem/277/A) | 1400 | count groups: answer = number of groups − 1 |
| [1167C — News Distribution](https://codeforces.com/problemset/problem/1167/C) | 1400 | `dsuGroupSize` for every person |
| [1559D1 — Mocha and Diana (Easy Version)](https://codeforces.com/problemset/problem/1559/D1) | 1400 | two DSUs at once; add an edge only if both say "not connected" |
| [1213G — Path Queries](https://codeforces.com/problemset/problem/1213/G) | 1800 | sort edges and queries offline; count pairs with group sizes |
| [25D — Roads not only in Berland](https://codeforces.com/problemset/problem/25/D) | 1900 | `dsuUnite` returning false = a useless edge to remove |
| [1095F — Make It Connected](https://codeforces.com/problemset/problem/1095/F) | 1900 | Kruskal with some extra special edges |
