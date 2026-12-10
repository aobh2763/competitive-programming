# Sweep Line (intervals)

**Code:** [`sweep_line.cpp`](../code/sweep_line.cpp)

> **In one sentence:** turn every interval into a "+1 at its start" and a "−1 at its end" event, sort the events, and walk through them once keeping a running count.

---

## 1. When do I reach for it?

- *"Merge overlapping intervals"*, *"total length covered"*.
- *"Maximum number of overlapping meetings"* = minimum number of rooms.
- *"How many points are covered by exactly k segments"* (1000C).
- Anything where the answer only changes at interval endpoints: walk the endpoints, not every coordinate (coordinates can be 10¹⁸).

---

## 2. The idea (in pictures)

![sweep line](images/sweep_events.png)

---

## 3. How to use it

Intervals are `{start, end}`, closed `[start, end]`, integers.

| Call | Meaning | Time |
|---|---|---|
| `mergeIntervals(iv)` | union as sorted, disjoint intervals | O(n log n) |
| `unionLength(iv)` | total length (`end − start` per merged piece) | O(n log n) |
| `maxOverlap(iv)` | most intervals sharing a point | O(n log n) |
| `coverCounts(iv)` | `cnt[k]` = integer points covered exactly `k` times | O(n log n) |

```cpp
int main() {                                   // 1000C: points covered by exactly k segments
    int n; cin >> n;
    vector<pair<ll, ll>> iv(n);
    for (auto& [l, r] : iv) cin >> l >> r;
    vector<ll> cnt = coverCounts(iv);
    for (int k = 1; k <= n; k++) cout << cnt[k] << " ";
}
```

---

## 4. Tricks

- **Count at a point when coordinates are small:** a plain difference array (`d[l]++`, `d[r + 1]--`, prefix sums).
- **Intersection of all intervals** = `[max of starts, min of ends]`; with one interval removed (1029C), use prefix and suffix maxima/minima.
- **Choose k intervals sharing a point** (1420D): sweep; when an interval starts while `c` others are open, add `C(c, k − 1)`.
- **2D rectangles:** sweep x, keep a [segment tree](../../Trees/notes/segtree.md) over y (union area, max overlap).

---

## 5. Pitfalls

- **Ties:** for closed intervals, starts go before ends at the same coordinate; for half-open `[s, e)`, ends go first.
- Integer points vs length: `[1, 3]` has **3** points but length **2**. `coverCounts` counts points, `unionLength` measures length.
- `mergeIntervals` does not glue `[1, 3]` and `[4, 6]` (they don't share a point); for integer points that should touch, compare `s <= last + 1`.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1029C Maximal Intersection](https://codeforces.com/problemset/problem/1029/C) | 1600 | intersection with one interval removed |
| [1000C Covered Points Count](https://codeforces.com/problemset/problem/1000/C) | 1700 | `coverCounts` directly |
| [1420D Rescue Nibel!](https://codeforces.com/problemset/problem/1420/D) | 1800 | sweep + nCr of open intervals |
| [610D Vika and Segments](https://codeforces.com/problemset/problem/610/D) | 2300 | union area of thin rectangles |
