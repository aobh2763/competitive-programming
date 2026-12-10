# Sqrt Decomposition & Mo's Algorithm

**Code:** [`sqrt_decomposition.cpp`](../code/sqrt_decomposition.cpp)

> **In one sentence:** cut the array into √n blocks so every range touches only O(√n) pieces; Mo's algorithm reorders offline range queries so a sliding window moves only O(√n) per query.

---

## 1. When do I reach for it?

- Range queries with updates where a [segment tree](../../Trees/notes/segtree.md) is awkward (hard to merge two halves), and n, q ≤ ~10⁵.
- *"Many queries [l, r], answer about the multiset of values inside"*: number of distinct values, most frequent value, Σ cnt² · value. All queries known in advance → **Mo**.
- Anything where "add one element to the window" and "remove one element" are O(1), but merging two halves isn't.

---

## 2. The idea (in pictures)

![sqrt blocks](images/sqrt_blocks.png)

**Mo:** sort queries by `(block of l, r)`. Inside one block of `l`, `r` only moves forward
(O(n) per block, √n blocks), and `l` moves at most √n per query. Total O((n + q)√n) calls of
`moAdd` / `moRemove`.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `sqInit(a)` | build blocks | O(n) |
| `sqAdd(l, r, v)` | `a[l..r] += v` (inclusive) | O(√n) |
| `sqQuery(l, r)` | sum of `a[l..r]` | O(√n) |
| `moSolve(qs)` | answers for `qs = {l, r}` (inclusive), in input order | O((n + q)√n) |

For Mo, fill `moA` with values **compressed** to `0..n−1`. For a different question change only
`moAdd`, `moRemove` and the line that records the answer.

```cpp
int main() {                                   // distinct values in a[l..r], 1-based queries
    int n, q; cin >> n >> q;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    vector<ll> vals = a;                       // compress
    sort(vals.begin(), vals.end());
    moA.resize(n);
    for (int i = 0; i < n; i++) moA[i] = lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin();
    vector<pair<int, int>> qs(q);
    for (auto& [l, r] : qs) { cin >> l >> r; l--; r--; }
    for (ll x : moSolve(qs)) cout << x << "\n";
}
```

---

## 4. Tricks

- **86D (Powerful array):** answer Σ cnt[v]² · v; `moAdd` changes it by `(2·cnt + 1)·v`.
- **617E (XOR = k):** run Mo over prefix XORs; `moAdd` adds `cnt[p ^ k]`.
- **Block size** for Mo: `n / √q` (the code uses that) is better than `√n` when q ≠ n.
- **Sqrt on queries:** collect updates in a buffer, rebuild everything every √q updates.
- Prefer a Fenwick / segment tree when one fits: they're faster and simpler to debug.

---

## 5. Pitfalls

- Mo is **offline**: queries must all be read first, and there are no updates (Mo with updates exists but is harder).
- In `moSolve`, grow the window before shrinking it, otherwise it can become "negative".
- `moCnt` is sized `n + 1`: values must be compressed first.
- O((n + q)√n) with n = q = 2·10⁵ is ~10⁸ operations: keep `moAdd` / `moRemove` tiny (no `map`).

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [220B Little Elephant and Array](https://codeforces.com/problemset/problem/220/B) | 1800 | Mo with a count array |
| [86D Powerful array](https://codeforces.com/problemset/problem/86/D) | 2200 | Mo, Σ cnt² · value |
| [617E XOR and Favorite Number](https://codeforces.com/problemset/problem/617/E) | 2200 | Mo over prefix XORs |
| [13E Holes](https://codeforces.com/problemset/problem/13/E) | 2700 | sqrt blocks storing "jumps out of the block" |
