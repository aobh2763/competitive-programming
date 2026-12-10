# Greedy

**Code:** [`greedy.cpp`](../code/greedy.cpp)

> **In one sentence:** sort by the right key and always take the locally best choice; it is correct only when you can show that swapping any solution towards your choice never makes it worse.

---

## 1. When do I reach for it?

- *"Maximum number of …"*, *"minimum cost to …"* with a natural order (deadlines, ends, weights).
- Intervals: most non-overlapping, fewest points to hit all.
- Merging piles / items where merging costs their sum (Huffman).
- *"Arrange these to get the largest/smallest result"*: sort with a comparator.
- When n is large (10⁵+) and a DP would be too slow, try to find a greedy, then **check it** with a brute force.

---

## 2. The idea (in pictures)

![activity selection](images/greedy_intervals.png)

**How to convince yourself (exchange argument):** take any optimal answer. If it doesn't start with
your greedy choice, swap its first choice for yours and show the answer is still valid and no
worse. Repeat for the rest. If you can't make that argument, look for a counterexample with
[stress testing](../../Utilities/notes/stress.md).

---

## 3. How to use it

Intervals are `{start, end}`, closed.

| Call | Meaning | Time |
|---|---|---|
| `maxNonOverlapping(iv)` | most intervals, no two sharing a point | O(n log n) |
| `minPointsToHitAll(iv)` | fewest points hitting every interval (returns the points) | O(n log n) |
| `fractionalKnapsack(items, W)` | items `{weight, value}`, parts allowed | O(n log n) |
| `huffmanCost(w)` | cheapest total for merging all piles (cost = sum of the two merged) | O(n log n) |
| `maxProfitDeadlines(jobs)` | jobs `{deadline, profit}`, 1 time unit each | O(n log n) |
| `largestConcatenation(nums)` | order strings so the glued result is largest | O(n log n · len) |

```cpp
int main() {                     // 545D: people in a queue; serve in the best order,
    int n; cin >> n;             // a person is happy if waiting time <= own service time
    vector<ll> t(n);
    for (ll& x : t) cin >> x;
    sort(t.begin(), t.end());    // quick ones first; skip (send to the end) anyone already unhappy
    ll waited = 0; int happy = 0;
    for (ll x : t) if (waited <= x) { happy++; waited += x; }
    cout << happy << "\n";
}
```

---

## 4. Tricks

- **Undo a choice with a heap** (1526C2, `maxProfitDeadlines`): take everything, and when the rule is broken, drop the worst taken item.
- **Sort by a combined key:** for "order to minimise penalty" problems compare two neighbours `x, y`: put `x` first iff cost(x, y) < cost(y, x).
- **Fix one parameter, greedy on the rest** (1140C: fix the minimum beauty, take the k longest lengths among songs at least that beautiful).
- **Greedy from the end** is sometimes the right direction (build from the largest value down).

---

## 5. Pitfalls

- The most "natural" greedy is often wrong (coin change with coins {1, 3, 4} and amount 6). Test it.
- Comparators must be a **strict** order: `return a < b`, never `a <= b` (it can crash `sort`).
- `largestConcatenation` style comparators compare strings, not numbers (`"9" > "34"`).
- Ties: decide them explicitly (equal ends, equal deadlines) and check both orders on small cases.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1360B Honest Coach](https://codeforces.com/problemset/problem/1360/B) | 800 | sort, look at neighbours |
| [545D Queue](https://codeforces.com/problemset/problem/545/D) | 1300 | sort ascending, skip the hopeless |
| [1197C Array Splitting](https://codeforces.com/problemset/problem/1197/C) | 1400 | cut at the largest gaps |
| [1526C2 Potions (Hard)](https://codeforces.com/problemset/problem/1526/C2) | 1600 | take all, drop the worst with a heap |
| [1140C Playlist](https://codeforces.com/problemset/problem/1140/C) | 1600 | fix the minimum, keep the k best in a heap |
| [1029C Maximal Intersection](https://codeforces.com/problemset/problem/1029/C) | 1600 | remove one interval: prefix/suffix max-start, min-end |
