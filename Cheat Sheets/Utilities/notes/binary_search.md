# Binary Search & Ternary Search

**Code:** [`binary_search.cpp`](../code/binary_search.cpp)

> **In one sentence:** if a yes/no question `ok(x)` flips from "no" to "yes" exactly once as `x` grows, you can find the flip point in about 60 questions, even among 10¹⁸ candidates.

---

## 1. When do I reach for it?

- *"Find the minimum x such that …"* / *"the maximum x such that …"*: **binary search on the answer**.
- The answer is hard to compute directly, but *checking* a given answer is easy (greedy, simulation, counting).
- Searching in a sorted array (`lower_bound` / `upper_bound` do this already).
- A function that goes down then up (a "valley"): ternary search for its lowest point.

---

## 2. The idea (in pictures)

![binary search boundary](images/bs_boundary.png)

The whole trick is writing `ok(x)`. Ask yourself: *"if x works, does x + 1 also work?"* If yes,
`ok` is monotone and `firstTrue` finds the smallest working `x`.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `firstTrue(lo, hi, ok)` | smallest `x` in `[lo, hi]` with `ok(x)`; `hi + 1` if none | O(log(hi − lo)) checks |
| `lastTrue(lo, hi, ok)` | largest `x` in `[lo, hi]` with `ok(x)` (shape T…TF…F); `lo − 1` if none | same |
| `bisectReal(lo, hi, ok)` | real boundary, 100 halvings | 100 checks |
| `ternaryMinInt(lo, hi, f)` | `x` minimising a valley-shaped `f` | O(log) evaluations |
| `ternaryMinReal(lo, hi, f)` | same on reals | 100 rounds |

```cpp
int main() {                                // 1201C: raise the median of n numbers with k (+1)s
    int n; ll k; cin >> n >> k;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    sort(a.begin(), a.end());
    auto ok = [&](ll med) {                 // can the median reach `med`?
        ll need = 0;
        for (int i = n / 2; i < n; i++) need += max(0LL, med - a[i]);
        return need <= k;                   // T T T F F F  -> lastTrue
    };
    cout << lastTrue(1, 2'000'000'000, ok) << "\n";
}
```

---

## 4. Tricks

- **Maximise the minimum / minimise the maximum** → almost always binary search on that value.
- **k-th smallest of something you can't list** (e.g. all pair sums): `firstTrue` on `x` with `ok(x)` = "at least k values are ≤ x".
- **Bounds:** pick `hi` safely above the answer; `ok` must not overflow there (cap sums early).
- **Ternary on integers** needs **strict** decrease/increase; flat parts break it. Then binary search on `f(x+1) − f(x) ≥ 0` instead.

---

## 5. Pitfalls

- `ok` not monotone → silently wrong answers. Test it on a few `x` by hand.
- `(l + r) / 2` with big negative ranges: the code uses `l + (r − l) / 2`.
- Real numbers: loop a **fixed** number of times, not `while (hi − lo > eps)`.
- Off by one between `firstTrue` and `lastTrue`: check which shape your `ok` has.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1873E Building an Aquarium](https://codeforces.com/problemset/problem/1873/E) | 1100 | largest height with total water ≤ x |
| [1201C Maximum Median](https://codeforces.com/problemset/problem/1201/C) | 1400 | answer-search with a greedy check |
| [760B Frodo and pillows](https://codeforces.com/problemset/problem/760/B) | 1500 | check with an arithmetic-series formula |
| [812C Sagheer and Nubian Market](https://codeforces.com/problemset/problem/812/C) | 1500 | check = sort the costs for k items |
| [1251D Salary Changing](https://codeforces.com/problemset/problem/1251/D) | 1900 | maximise the median with a budget |
| [578C Weakness and Poorness](https://codeforces.com/problemset/problem/578/C) | 2000 | ternary search on a real number |
