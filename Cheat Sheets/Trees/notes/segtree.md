# Segment Tree

**Code:** [`segtree.cpp`](../code/segtree.cpp)

> **In one sentence:** an array where you can change one element and ask "sum / min / max / gcd of `a[l..r]`?", both in O(log n).

---

## 1. When do I reach for it?

- *"Update position i, then print the minimum (or max, gcd…) of [l, r]."*
- Anything a [Fenwick](fenwick.md) would do, but the operation is **min, max or gcd** (things you can't "subtract").
- *"Find the first position from the left with value ≥ x"* (the optional `segFirstAtLeast`).

If you also need to update **whole ranges** at once, use the [lazy segment tree](lazy_segtree.md).
If the array never changes and you want min/max, the [sparse table](sparse_table.md) is simpler and faster.

---

## 2. The idea (in pictures)

Build a "tournament bracket" over the array. Every box stores the answer for its piece of the array.

![Segment tree over [5, 3, 8, 1]](images/segtree_structure.png)

The root is node `1` and the children of node `x` are `2x` and `2x+1`, so one flat `vector` holds the whole tree.

### Query `a[1..2]`

Start at the root and ask each box *"how much do you overlap [1, 2]?"*. There are only three possible answers:

![Query [1, 2]](images/segtree_query.png)

Those three cases are exactly the three lines in `segQueryRec`. Any range gets split into at most ~2 log n "fully inside" boxes.

### Update `a[2] = 0`

Change the leaf, then recompute every box on the way back up to the root. Only log n boxes change:

![Update a[2] = 0](images/segtree_update.png)

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `segBuild(a)` | build from `vector<ll> a` | O(n) |
| `segSet(i, v)` | `a[i] = v` | O(log n) |
| `segQuery(l, r)` | combine of `a[l..r]` (inclusive) | O(log n) |
| `segFirstAtLeast(from, x)` | first `i ≥ from` with `a[i] ≥ x`, or -1 (max tree only) | O(log n) |

### Choosing the operation

Edit the two lines marked `<-- EDIT` at the top of the snippet:

| Goal | `SEG_EMPTY` | `segCombine(a, b)` |
|---|---|---|
| sum | `0` | `a + b` |
| min | `LLONG_MAX` | `min(a, b)` |
| max | `LLONG_MIN` | `max(a, b)` |
| gcd | `0` | `__gcd(a, b)` |
| xor | `0` | `a ^ b` |

`SEG_EMPTY` is the answer for "no elements": a value that never changes the result when combined (`min(x, +∞) = x`, `x + 0 = x`).

### Full example — CSES "Dynamic Range Minimum Queries"

```cpp
// at the top of the snippet:
//   const ll SEG_EMPTY = LLONG_MAX;
//   ll segCombine(ll a, ll b) { return min(a, b); }
int main() {
    int n, q; cin >> n >> q;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    segBuild(a);
    while (q--) {
        int type; cin >> type;
        if (type == 1) { int k; ll u; cin >> k >> u; segSet(k - 1, u); }
        else           { int l, r; cin >> l >> r; cout << segQuery(l - 1, r - 1) << "\n"; }
    }
}
```

### Need TWO different trees in one problem (say a min and a max)?
Copy the snippet twice and rename the prefix (`seg` → `mn`, `seg` → `mx`) with find-and-replace.

---

## 4. Custom "merge" (advanced but common)

Sometimes one number per box isn't enough. Example: *maximum subarray sum with updates*. Each box needs 4 numbers: total, best prefix, best suffix, best inside. Merging left `L` and right `R`:
```
sum    = L.sum + R.sum
pref   = max(L.pref, L.sum + R.pref)
suf    = max(R.suf, R.sum + L.suf)
best   = max({L.best, R.best, L.suf + R.pref})
```
Same shape of code — just store 4 vectors (or a small struct) and write that merge in `segCombine`.

---

## 5. Pitfalls

- Ranges are **inclusive** `[l, r]` and **0-based**. Convert 1-based input with `l-1, r-1`.
- `segSet` **replaces** the value. To add: keep your own `a` and call `segSet(i, a[i] += v)`.
- Use `LLONG_MAX` / `LLONG_MIN` as `SEG_EMPTY` for min/max, not `0`!
- Size the tree with `4 * n` (the code does this) — `2 * n` is not enough for a recursive tree.
- Multiple test cases: `segBuild` resets everything, just call it again.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1234D — Distinct Characters Queries](https://codeforces.com/problemset/problem/1234/D) | 1600 | store a 26-bit mask per box, combine with `a | b` |
| [339D — Xenia and Bit Operations](https://codeforces.com/problemset/problem/339/D) | 1700 | the combine alternates OR / XOR by level: a custom combine |
| [380C — Sereja and Brackets](https://codeforces.com/problemset/problem/380/C) | 2000 | custom merge with 3 numbers per box (matched, open, close), like section 4 |
| [474F — Ant colony](https://codeforces.com/problemset/problem/474/F) | 2100 | gcd of a range + how many times the minimum appears |
| [1179C — Serge and Dining Room](https://codeforces.com/problemset/problem/1179/C) | 2200 | walk down the tree to find a position (the `segFirstAtLeast` idea) |

Want a guided path? The **Codeforces EDU → Segment Tree, part 1** course has lessons and problems in increasing difficulty.
