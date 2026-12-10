# Bellman-Ford

**Code:** [`bellman_ford.cpp`](../code/bellman_ford.cpp)

> **In one sentence:** try to improve every edge, n − 1 times; that finds shortest paths even with negative weights, and anything that still improves afterwards is affected by a negative cycle.

---

## 1. When do I reach for it?

- Some edge weights are **negative** (discounts, refunds, "gain" instead of "cost").
- *"Is there a cycle that makes money forever?"*, *"can the score become infinitely large?"*
  (maximising a score = shortest path with every weight negated).
- n · m is small enough (≤ ~10^8). With all weights ≥ 0 use [Dijkstra](dijkstra.md) instead.

---

## 2. The idea (in pictures)

**Relaxing** an edge `u → v` with weight `w` means: `if d[u] + w < d[v], set d[v] = d[u] + w`.

- A shortest path without repeated nodes has at most n − 1 edges.
- Each round of relaxing **all** edges makes at least one more edge of every shortest path correct.
- So after n − 1 rounds everything is final, unless a negative cycle exists:

![negative cycle](images/bellman_neg.png)

`bellmanFord` then runs n more rounds and marks everything that can still improve (and everything
reachable from it) as `-INF`.

---

## 3. How to use it

```cpp
vector<Edge> edges;
edges.push_back({u, v, w});          // DIRECTED edge u -> v, w may be negative
vector<ll> d = bellmanFord(n, edges, src);
```

| Result `d[v]` | Meaning |
|---|---|
| `INF` | `v` cannot be reached from `src` |
| `-INF` | a negative cycle makes the cost to `v` as low as you want |
| anything else | the cheapest cost `src → v` |

Time: O(n · m), usually much faster because it stops as soon as a round changes nothing.

**Example: "maximum score from 1 to n, or -1 if it can be infinite"**

```cpp
vector<Edge> edges;
for (auto [a, b, score] : input) edges.push_back({a, b, -score});   // max score = min of -score
vector<ll> d = bellmanFord(n, edges, 0);
if (d[n - 1] == -INF) cout << -1;
else cout << -d[n - 1];
```

---

## 4. Tricks

- **Only care about cycles that matter:** a negative cycle that cannot reach the target does not
  change the answer. The `-INF` marks handle that: only check `d[target]`.
- **Any negative cycle anywhere** (not only reachable from `src`): add a fake node with 0-weight edges to every node and use it as `src`.
- **Find the cycle itself:** remember the parent of each relaxation; in the n-th round take a node that improved, walk parents n times (to land on the cycle), then walk until you return.
- **All pairs with negative weights, small n:** [Floyd-Warshall](floyd_warshall.md).

---

## 5. Pitfalls

- **Undirected negative edge** = a negative cycle of length 2. Most problems with negative weights are directed.
- **Never relax from `INF`:** `INF + (-5)` is not "unreachable" any more. The code checks `d[e.u] < INF`.
- **Too slow** for n = m = 2·10^5 in the worst case. Use it only when the limits allow n · m.

---

## 6. Practice

Negative weights are rare on Codeforces, and there is no well-known easy problem that needs exactly this.
Practise the relaxation loop on the [Dijkstra](dijkstra.md) problems, and the negative-cycle part with
[Floyd-Warshall](floyd_warshall.md) (`fwHasNegativeCycle`).
