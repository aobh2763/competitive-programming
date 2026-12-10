# Sparse Table

**Code:** [`sparse_table.cpp`](../code/sparse_table.cpp)

> **In one sentence:** precompute answers for every block whose length is a power of two, then answer "min (or max / gcd) of `a[l..r]`" in **one step** — as long as the array never changes.

---

## 1. When do I reach for it?

- *"Given an array, answer q queries: minimum on [l, r]"* with **no updates**.
- Very many queries (10⁶) where O(log n) per query would be too slow.
- Range **gcd** with no updates (super common in Codeforces Div 2 C/D).

If there are updates → [segment tree](segtree.md). If you want **sum** → prefix sums.

---

## 2. The idea

### Step 1: precompute blocks of length 1, 2, 4, 8, …

`sp[j][i]` = min of the block that starts at `i` and has length `2^j`. Each level is built from two halves of the level below:

![Building the sparse table level by level](images/sparse_levels.png)

### Step 2: any range = two blocks that may overlap

For a query `[l, r]`, let `len = r - l + 1` and `2^j` the biggest power of two ≤ `len`. Then **one block starting at l** and **one block ending at r** cover the whole range:

![Answering a query with two overlapping blocks](images/sparse_query.png)

The middle part is counted twice. That's harmless for min (min(x, x) = x) but **wrong for sum**, so the sparse table only works for "overlap-friendly" operations: **min, max, gcd, AND, OR**.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `spBuild(a)` | precompute from `vector<ll> a` | O(n log n) |
| `spQuery(l, r)` | op over `a[l..r]`, needs `l ≤ r` | O(1) |

Change the operation in `spOp` (the `<-- EDIT` line).

### Full example — CSES "Static Range Minimum Queries"

```cpp
int main() {
    int n, q; cin >> n >> q;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    spBuild(a);
    while (q--) {
        int l, r; cin >> l >> r;
        cout << spQuery(l - 1, r - 1) << "\n";
    }
}
```

### Need both min and max?
Copy the snippet twice, rename `sp` → `spMin` / `spMax` with find-and-replace, and change each `spOp`.

---

## 4. Pitfalls

- **No updates.** If the array changes, rebuild (O(n log n)) or switch to a segment tree.
- **Not for sum / xor** — overlapping double counts.
- Query needs `l ≤ r`; with `l > r`, `__lg` of a non-positive number is undefined.
- Memory: n · log n numbers. n = 10⁶ with `long long` is ~160 MB — use `int` there.

---

## 5. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1548B — Integers Have Friends](https://codeforces.com/problemset/problem/1548/B) | 1800 | sparse table of gcd on differences + two pointers |
| [359D — Pair of Numbers](https://codeforces.com/problemset/problem/359/D) | 2000 | a gcd table and a min table together |
| [475D — CGCDSSQ](https://codeforces.com/problemset/problem/475/D) | 2000 | count subarrays for every gcd value: gcd table + binary search |
| [689D — Friends and Subsequences](https://codeforces.com/problemset/problem/689/D) | 2100 | a max table and a min table + binary search |
| [1454F — Array Partition](https://codeforces.com/problemset/problem/1454/F) | 2100 | min / max tables + binary search over split points |
