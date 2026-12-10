# Tree DP & Rerooting

**Code:** [`tree_dp.cpp`](../code/tree_dp.cpp)

> **In one sentence:** compute `dp[v]` for the subtree of `v` from the `dp` of its children (children first), and if you need the answer for **every** root, push the answer from each parent to its children in a second pass.

---

## 1. When do I reach for it?

- *"Choose nodes of a tree, no two adjacent, maximise the weight."*
- *"Longest path in the tree"*, *"the best connected piece containing v"*.
- *"For every vertex v, compute the sum of distances / the best value if v were the root."* (→ **rerooting**)
- *"Colour / cut the tree so that each part satisfies ..."*

The sign: the input is a tree, and the answer for a subtree only depends on the answers for the
children's subtrees (plus `v` itself).

---

## 2. The idea (in pictures)

**Children before parents.** `tdpRoot(root)` lists the nodes in BFS order (parents before children).
Walking that list **backwards** visits every child before its parent, without recursion
(no stack overflow on a path of 2·10^5 nodes).

When one number is not enough, keep **one value per situation**. For an independent set: the best
if `v` is skipped (`no`) and the best if `v` is chosen (`yes`):

![max independent set: no / yes per node](images/tree_mis.png)

**Rerooting.** Running the DP once per root is O(n²). Instead, compute the answer for one root, then
move the root along each edge and fix the answer with a formula:

![rerooting from p to v](images/tree_reroot.png)

---

## 3. How to use it

Fill the usual global `adj` (nodes `0..n-1`), call `tdpRoot(root)` once, then:

| Call | Meaning | Time |
|---|---|---|
| `tdpRoot(root)` | fills `tdpParent`, `tdpOrder` (BFS order), `tdpSize` (subtree sizes) | O(n) |
| `maxIndependentSet(w)` | max total weight of chosen nodes, no two adjacent | O(n) |
| `treeDiameterDP()` | longest path, in edges | O(n) |
| `sumOfDistances()` | `ans[v]` = Σ distances from `v` to every node, for **every** `v` | O(n) |

```cpp
int main() {
    cin >> n;
    adj.assign(n, {});
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b; a--; b--;
        adj[a].push_back(b); adj[b].push_back(a);
    }
    tdpRoot(0);
    vector<ll> ans = sumOfDistances();
    for (ll x : ans) cout << x << " ";
}
```

Your own tree DP follows the same loop:

```cpp
for (int i = n - 1; i >= 0; i--) {         // children first
    int v = tdpOrder[i];
    // dp[v] is complete here: every child already added itself
    int p = tdpParent[v];
    if (p != -1) { /* add dp[v] into dp[p] */ }
}
```

And a rerooting pass goes forwards (parents first):

```cpp
for (int i = 1; i < n; i++) {
    int v = tdpOrder[i], p = tdpParent[v];
    ans[v] = /* ans[p], minus v's contribution, plus "everything above v" */;
}
```

---

## 4. Tricks

- **Two best children:** the longest path through `v` uses the two largest `down[child] + 1` (`treeDiameterDP`).
- **Rerooting with max instead of sum:** you cannot "subtract" a max. Keep the best **and** second best child value, so when the best child becomes the new root you still know the best of the others.
- **"Number of ways" on trees:** multiply the children's counts (`dp[v] = Π (dp[c] + 1)` for "connected pieces containing v").
- **Knapsack on a tree** ("pick k nodes in v's subtree"): merging children with sizes `a` and `b` costs `a · b`, which sums to O(n²) overall. Loop only up to the current subtree size.
- **Subtree queries instead?** If the problem is "sum over a subtree after updates", use an Euler tour + Fenwick tree (see the Trees section) instead.

---

## 5. Pitfalls

- **Recursion depth:** a recursive DFS on a 2·10^5-node path can crash. The BFS order here has no recursion.
- **Forgetting the parent:** when looping over `adj[v]`, skip `tdpParent[v]`.
- **Overflow:** sums of distances reach n² ≈ 4·10^10. Use `ll`.
- **Forest / 1-based input:** convert to 0-based, and call `tdpRoot` once per component (or link them to a fake root).

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [982C Cut 'em all!](https://codeforces.com/problemset/problem/982/C) | 1500 | subtree sizes, cut when even |
| [1528A Parsa's Humongous Tree](https://codeforces.com/problemset/problem/1528/A) | 1600 | 2 states per node (take l or r) |
| [1324F Maximum White Subtree](https://codeforces.com/problemset/problem/1324/F) | 1800 | rerooting with "add the child only if positive" |
| [1083A The Fair Nut and the Best Path](https://codeforces.com/problemset/problem/1083/A) | 1800 | two best children, like the diameter |
| [1092F Tree with Maximum Cost](https://codeforces.com/problemset/problem/1092/F) | 1900 | rerooting, almost exactly `sumOfDistances` |
| [461B Appleman and Tree](https://codeforces.com/problemset/problem/461/B) | 2000 | counting ways: 2 states, multiply children |
| [1187E Tree Painting](https://codeforces.com/problemset/problem/1187/E) | 2100 | rerooting with subtree sizes |
