# Lazy Segment Tree

**Code:** [`lazy_segtree.cpp`](../code/lazy_segtree.cpp)

> **In one sentence:** a [segment tree](segtree.md) that can also **add v to a whole range** `[l, r]` in O(log n), and still answer sum / min / max of any range.

---

## 1. When do I reach for it?

- *"Add x to every element from l to r"* **and** *"print the sum (or min/max) from l to r"*, many times.
- *"Set every element from l to r to x"* (needs the small change in section 5).

Shortcuts:
- Range add, but only **single-element** questions? → [Fenwick](fenwick.md) difference trick, much shorter.
- Only point updates? → normal [segment tree](segtree.md).

---

## 2. The idea: leave a sticky note

Adding `v` to `a[l..r]` element by element costs O(n). Instead, when a box is **fully inside** `[l, r]`:

1. fix that box's stored answers right now (sum grows by `v × length`, min and max grow by `v`),
2. stick a note on it: **"my children still owe +v"** (`lzTag`),
3. **stop** and don't go further down.

![lazyAdd leaves a tag instead of touching the leaves](images/lazy_tag.png)

The note is only passed down (`lazyPush`) when someone later needs to walk *through* that box:

![lazyPush hands the tag to the children](images/lazy_push.png)

The answer is correct, and work was only done where someone actually looked.

The three helper functions are the whole story:

| Function | Job |
|---|---|
| `lazyApply(node, l, r, v)` | add `v` to this whole box: update its answers + its note |
| `lazyPush(node, l, r)` | give the note to both children, then erase it |
| `lazyPull(node)` | recompute a box from its two children |

Rule: **push before going down, pull after coming back up.**

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `lazyBuild(a)` | build from `vector<ll> a` (use `vector<ll>(n, 0)` for zeros) | O(n) |
| `lazyAdd(l, r, v)` | `a[l..r] += v` | O(log n) |
| `lazySum(l, r)` | sum of `a[l..r]` | O(log n) |
| `lazyMin(l, r)` | min of `a[l..r]` | O(log n) |
| `lazyMax(l, r)` | max of `a[l..r]` | O(log n) |

0-based, inclusive ranges.

### Full example — CSES "Range Updates and Sums" (add part)

```cpp
int main() {
    int n, q; cin >> n >> q;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    lazyBuild(a);
    while (q--) {
        int type, l, r; cin >> type >> l >> r; l--; r--;
        if (type == 1) { ll x; cin >> x; lazyAdd(l, r, x); }
        else cout << lazySum(l, r) << "\n";
    }
}
```

---

## 4. A single point

- Value of `a[i]` right now: `lazySum(i, i)`.
- Update a single point by `v`: `lazyAdd(i, i, v)`.

---

## 5. Variant: range ASSIGN ("set a[l..r] = x")

Change only the note. Assign needs a **flag** because "assign 0" is a real assignment:

```cpp
vector<ll> asg; vector<bool> hasAsg;        // instead of lzTag

void lazyApply(int node, int l, int r, ll x) {      // x = assigned value
    lzSum[node] = x * (r - l + 1);
    lzMin[node] = lzMax[node] = x;
    asg[node] = x; hasAsg[node] = true;
}
void lazyPush(int node, int l, int r) {
    if (!hasAsg[node]) return;
    int mid = (l + r) / 2;
    lazyApply(2 * node, l, mid, asg[node]);
    lazyApply(2 * node + 1, mid + 1, r, asg[node]);
    hasAsg[node] = false;
}
```
(Remember to `assign` the two new vectors in `lazyBuild` and reset `hasAsg` there.)

Both **add and assign** in one problem: keep both notes; an assign wipes any pending add; an add on a box with a pending assign just adds to the assigned value.

---

## 6. Pitfalls

- Forgetting `lazyPush` before going into children → you read stale numbers.
- Forgetting `lazyPull` after → parents don't see the change.
- `v * (r - l + 1)` overflows `int`; everything is `long long` here.
- 4 vectors of size 4n: with n = 2·10⁵ that's ~25 MB, fine. Don't create dozens of these.
- Multiple test cases: call `lazyBuild` again.

---

## 7. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [242E — XOR on Segment](https://codeforces.com/problemset/problem/242/E) | 2000 | range XOR + range sum: keep a count per bit, the tag says which bits to flip |
| [343D — Water Tree](https://codeforces.com/problemset/problem/343/D) | 2100 | Euler tour + range ASSIGN (section 5) |
| [620E — New Year Tree](https://codeforces.com/problemset/problem/620/E) | 2100 | Euler tour + assign a colour bitmask to a subtree, OR to query |
| [52C — Circular RMQ](https://codeforces.com/problemset/problem/52/C) | 2200 | range add + range min; a wrapped range is split into two |
| [145E — Lucky Queries](https://codeforces.com/problemset/problem/145/E) | 2400 | a "flip" tag; each box stores 4 numbers |
| [1114F — Please, another Queries on Array?](https://codeforces.com/problemset/problem/1114/F) | 2400 | range multiply + product, plus a bitmask of primes |

Want a guided path? The **Codeforces EDU → Segment Tree, part 2** course is all about lazy propagation.
