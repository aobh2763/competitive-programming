# Sorting & Selection

**Code:** [`sorting_selection.cpp`](../code/sorting_selection.cpp)

> **In one sentence:** `sort` with your own comparator solves most ordering problems; `nth_element` finds the k-th smallest in O(n); counting and radix sort are faster when values are small integers.

---

## 1. When do I reach for it?

- Almost every greedy starts with "sort by …".
- *"k-th smallest"*, *"median"* of an array (once, not changing): `kthSmallest`.
- You need to sort but remember where each element came from: `sortedIndices`.
- Values are small (≤ 10⁶) and n is huge: `countingSort`.

---

## 2. The idea

- `sort` is O(n log n) and accepts any **strict** "comes before" rule.
- `nth_element` is quicksort that only recurses into the side containing position `k`: O(n) on average.
- Counting sort counts each value, then writes them out: O(n + maxValue). Radix sort does that byte by byte.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `sort(a.begin(), a.end(), cmp)` | built-in, `cmp(x, y)` = "x strictly before y" | O(n log n) |
| `sortedIndices(a)` | indices in the order that sorts `a` | O(n log n) |
| `kthSmallest(a, k)` | 0-based k-th smallest (`a` unchanged) | O(n) avg |
| `countingSort(a, maxVal)` | values in `[0, maxVal]` | O(n + maxVal) |
| `radixSort(a)` | `unsigned long long` values | O(8n) |

Common comparators:

```cpp
sort(v.begin(), v.end(), [](auto& x, auto& y) {         // by second, then first descending
    if (x.second != y.second) return x.second < y.second;
    return x.first > y.first;
});
sort(v.begin(), v.end(), greater<>());                   // descending
sort(s.begin(), s.end(), [](const string& x, const string& y) {
    return x.size() != y.size() ? x.size() < y.size() : x < y;   // by length, then alphabet
});
```

---

## 4. Tricks

- **Is the array sortable by reversing one segment?** (451B) Compare with the sorted copy: the first and last differences mark the segment.
- **Sort pairs to "attach" data:** `vector<pair<ll,int>> v = {value, index}`, sort, then read the indices.
- **Median of medians, quickselect** by hand is never needed: `nth_element` does it.
- **"Sorted?"** `is_sorted(a.begin(), a.end())`.

---

## 5. Pitfalls

- Comparator with `<=` → undefined behaviour (often a crash). Always strict.
- `sort` is not stable; use `stable_sort` if equal elements must keep their order.
- `nth_element` leaves both sides **unsorted**.
- Counting sort on values up to 10⁹ needs [compression](../../Utilities/notes/array_utils.md) first.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [977C Less or Equal](https://codeforces.com/problemset/problem/977/C) | 1200 | sort, look at positions k−1 and k |
| [451B Sort the Array](https://codeforces.com/problemset/problem/451/B) | 1300 | compare with the sorted copy |
| [1490F Equalize the Array](https://codeforces.com/problemset/problem/1490/F) | 1500 | sort the counts, try every target count |
