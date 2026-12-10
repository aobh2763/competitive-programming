# Ordered Set (pb_ds)

**Code:** [`pbds.cpp`](../code/pbds.cpp)

> **In one sentence:** a GCC-only `set` that also answers "what is the k-th smallest?" and "how many elements are smaller than x?" in O(log n), while you insert and erase.

---

## 1. When do I reach for it?

- *"After each insertion, print the median / k-th smallest"*.
- *"For each i, how many earlier elements are smaller (or bigger) than a[i]?"* (inversion-style counting).
- When a [Fenwick tree](../../Trees/notes/fenwick.md) would need coordinate compression and you'd rather not.

---

## 2. The idea

It is a balanced binary search tree where every node also remembers its subtree size. Walking
down, you can tell how many elements are to the left, which gives both the rank of a value and the
value at a rank.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `ordered_set s;` | a `set<ll>` (distinct values) | — |
| `s.insert(x)`, `s.erase(x)`, `s.count(x)`, `s.lower_bound(x)` | as in `std::set` | O(log n) |
| `*s.find_by_order(k)` | k-th smallest, **0-based** | O(log n) |
| `s.order_of_key(x)` | number of elements `< x` | O(log n) |
| `ordered_multiset ms;` | duplicates allowed: store `{value, uniqueId}` | O(log n) |
| `gp_hash_table<ll, int, custom_hash>` | faster `unordered_map` | O(1) avg |

```cpp
int main() {                                    // inversions: for each a[i], earlier elements > a[i]
    int n; cin >> n;
    ordered_multiset ms; int uid = 0;
    ll inv = 0;
    for (int i = 0; i < n; i++) {
        ll x; cin >> x;
        inv += ms.size() - ms.order_of_key({x, INT_MAX});   // elements with value > x
        ms.insert({x, uid++});
    }
    cout << inv << "\n";
}
```

---

## 4. Tricks

- **Median of a growing multiset:** `ms.find_by_order((ms.size() − 1) / 2)->first`.
- **Count in a value range `[a, b]`:** `order_of_key(b + 1) − order_of_key(a)` (multiset: `{b, INT_MAX}` and `{a, −1}`).
- **Elements ≤ x in a multiset:** `ms.order_of_key({x, INT_MAX})`.

---

## 5. Pitfalls

- `find_by_order(k)` with `k ≥ size()` returns `end()`; dereferencing it is undefined.
- Plain `ordered_set` **drops duplicates**. Use the pair version.
- Erasing from the multiset: `ms.lower_bound({x, -1})` may be `end()` or a different value if `x` isn't there; check first.
- About 2–3× slower than `std::set`. With 10⁶ operations and a tight limit, prefer a Fenwick tree.
- Only GCC (Codeforces is fine; MSVC isn't).

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1676H2 Maximum Crossings (Hard)](https://codeforces.com/problemset/problem/1676/H2) | 1500 | count earlier elements ≥ a[i] |
| [459D Pashmak and Parmida's problem](https://codeforces.com/problemset/problem/459/D) | 1800 | prefix/suffix counts, then rank queries |
| [61E Enemy is weak](https://codeforces.com/problemset/problem/61/E) | 1900 | bigger-before × smaller-after for each i |
