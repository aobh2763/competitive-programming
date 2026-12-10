# Fenwick Tree (BIT)

**Code:** [`fenwick.cpp`](../code/fenwick.cpp)

> **In one sentence:** an array where you can do `a[i] += v` *and* ask "sum of `a[l..r]`?" — both in O(log n) instead of O(n).

---

## 1. When do I reach for it?

The problem says something like:

- *"Process q queries: either add x to position i, or print the sum from l to r."*
- *"Count inversions"* (pairs `i < j` with `a[i] > a[j]`).
- *"For each element, how many earlier elements are smaller / bigger?"*
- *"Add x to every element in [l, r], then print a[k]"* (trick in section 5).

If the array **never changes**, you don't need this: use plain prefix sums.
If you need **min / max** instead of sum, use a [segment tree](segtree.md).

---

## 2. The idea (in pictures)

Plain prefix sums are fast to query but slow to update (changing `a[2]` breaks every prefix after it).
A Fenwick tree stores **partial sums of different lengths** so that both are fast.

![What each box fen[i] stores](images/fenwick_blocks.png)

Every operation only walks over a few of those boxes:

![fenPrefix jumps down, fenAdd jumps up](images/fenwick_ops.png)

- **Prefix sum** (`fenPrefix`): start at `i`, keep **removing** the lowest set bit (`i -= i & -i`) until you reach 0, adding every box you land on.
- **Add** (`fenAdd`): start at `i`, keep **adding** the lowest set bit (`i += i & -i`) until you pass `n`, updating every box you land on.

Each step removes or adds one bit, so both take at most log n steps.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `fenInit(n)` | array of n zeros | O(n) |
| `fenAdd(i, v)` | `a[i] += v` | O(log n) |
| `fenSum(l, r)` | `a[l] + ... + a[r]` | O(log n) |
| `fenPrefix(i)` | `a[0] + ... + a[i]` | O(log n) |
| `fenKth(k)` | smallest `i` with prefix ≥ k (values ≥ 0) | O(log n) |

All indices are **0-based, inclusive**, just like your vector.

### Full example — CSES "Dynamic Range Sum Queries"

Input: `n q`, the array, then queries `1 k u` (set a[k] = u) or `2 a b` (print sum a..b). Indices in input are 1-based.

```cpp
int main() {
    int n, q; cin >> n >> q;
    vector<ll> a(n);
    fenInit(n);
    for (int i = 0; i < n; i++) { cin >> a[i]; fenAdd(i, a[i]); }

    while (q--) {
        int type; cin >> type;
        if (type == 1) {
            int k; ll u; cin >> k >> u; k--;          // to 0-based
            fenAdd(k, u - a[k]);                      // SET = add the difference
            a[k] = u;
        } else {
            int l, r; cin >> l >> r; l--; r--;
            cout << fenSum(l, r) << "\n";
        }
    }
}
```

---

## 4. Classic use: counting inversions

Walk left to right. Before inserting `a[i]`, ask "how many already-inserted values are **bigger** than `a[i]`?"

```cpp
// values must be small (0..MAXV-1). If they're big, compress them first.
fenInit(MAXV);
ll inv = 0;
for (int i = 0; i < n; i++) {
    inv += fenSum(a[i] + 1, MAXV - 1);   // earlier values bigger than a[i]
    fenAdd(a[i], 1);                     // "a[i] has been seen once more"
}
```
Here the Fenwick is indexed by **value**, not position, and stores **counts**. This "count array in a Fenwick" pattern is very common.

---

## 5. Tricks

**Range add, point query** ("add v to a[l..r]" then "what is a[i]?"):
store the *differences* instead of the values.
```cpp
fenAdd(l, v);  fenAdd(r + 1, -v);      // add v to a[l..r]
fenPrefix(i);                          // current value of a[i] (on top of the original)
```
Why? Look at the difference array for `l = 1, r = 3`. Its prefix sums are `v` exactly inside `[l, r]`:

| position | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| what we added | 0 | **+v** | 0 | 0 | **−v** | 0 |
| prefix sum = extra value of `a[i]` | 0 | v | v | v | 0 | 0 |

**k-th smallest in a multiset:** keep counts by value (`fenAdd(x, 1)` to insert, `fenAdd(x, -1)` to erase), then `fenKth(k)` is the k-th smallest value (k is 1-based: `fenKth(1)` = smallest).

**Big values (up to 1e9):** compress first:
```cpp
vector<ll> vals = a; sort(vals.begin(), vals.end());
vals.erase(unique(vals.begin(), vals.end()), vals.end());
int id = lower_bound(vals.begin(), vals.end(), x) - vals.begin();   // 0..size-1
```

---

## 6. Pitfalls

- Sums overflow `int` quickly — the code uses `long long`.
- `fenAdd` **adds**. To *set* a value, add the difference and keep your own copy of the array.
- Fenwick only does things you can "undo" (sum, xor). **No min/max** — use a segment tree.
- `fenKth` only works when every value is ≥ 0.
- Multiple test cases: call `fenInit(n)` again for each test.

---

## 7. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1676H2 — Maximum Crossings (Hard Version)](https://codeforces.com/problemset/problem/1676/H2) | 1500 | count pairs `i < j` with `a[i] >= a[j]`: the inversion pattern from section 4 |
| [1915F — Greetings](https://codeforces.com/problemset/problem/1915/F) | 1500 | count nested segments: compress values, then count with a Fenwick |
| [652D — Nested Segments](https://codeforces.com/problemset/problem/652/D) | 1800 | for each segment, how many segments lie inside it |
| [1430E — String Reversal](https://codeforces.com/problemset/problem/1430/E) | 1900 | turn the problem into an inversion count |
| [1311F — Moving Points](https://codeforces.com/problemset/problem/1311/F) | 1900 | compression + two Fenwicks (one for counts, one for sums) |
| [61E — Enemy is weak](https://codeforces.com/problemset/problem/61/E) | 1900 | count triples: one Fenwick sweep from the left, one from the right |
| [540E — Infinite Inversions](https://codeforces.com/problemset/problem/540/E) | 2100 | inversions after compressing huge positions (careful with the gaps) |
