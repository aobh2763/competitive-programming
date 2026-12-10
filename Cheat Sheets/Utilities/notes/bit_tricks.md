# Bit Tricks

**Code:** [`bit_tricks.cpp`](../code/bit_tricks.cpp)

> **In one sentence:** a number's bits can stand for a subset of up to 60 items; built-ins count and find bits in O(1), SOS DP sums over all subsets in O(n·2ⁿ), and an XOR basis answers "what can XOR-ing some of these numbers give?".

---

## 1. When do I reach for it?

- At most ~20 items and you need **every subset** (brute force over masks, [bitmask DP](../../Dynamic%20Programming/notes/bitmask_dp.md)).
- *"For every mask, sum / count over all its submasks (or supermasks)"*: SOS DP.
- *"Maximum XOR of a subset"*, *"how many different XORs"*, *"can x be made as an XOR of some elements?"*: XOR basis.
- Anything with XOR or AND per bit: handle each bit separately (bits don't interact).

---

## 2. The idea (in pictures)

![bitmask as a subset](images/bit_masks.png)

**SOS DP:** to sum over all submasks, add in one bit at a time. After processing bits `0..b`,
`f[mask]` holds the sum over submasks that differ from `mask` only in those bits.

**XOR basis:** keep at most one number per highest bit (like Gaussian elimination). Every inserted
number either adds a new highest bit (the span doubles) or reduces to 0 (it was already reachable).

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `__builtin_popcountll(x)` | number of 1 bits | O(1) |
| `__builtin_ctzll(x)`, `63 − __builtin_clzll(x)` | lowest / highest 1 bit (x ≠ 0) | O(1) |
| `sosSubsets(f, bits)` | `f[mask]` = Σ `f[sub]` over submasks | O(bits · 2^bits) |
| `sosSupersets(f, bits)` | `f[mask]` = Σ `f[sup]` over supermasks | O(bits · 2^bits) |
| `xbInsert(x)` | add to the basis; `true` if it was new | O(60) |
| `xbCanMake(x)` | `x` = XOR of some inserted numbers? | O(60) |
| `xbMax()` | largest reachable XOR | O(60) |
| `xbRank` | basis size; `2^xbRank` reachable values | — |

```cpp
int main() {                          // 1097B: n angles, each + or -, can the total be 0 mod 360?
    int n; cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    for (int mask = 0; mask < (1 << n); mask++) {          // bit i set = angle i is "-"
        int s = 0;
        for (int i = 0; i < n; i++) s += (mask >> i & 1) ? -a[i] : a[i];
        if (s % 360 == 0) { cout << "YES\n"; return 0; }
    }
    cout << "NO\n";
}
```

---

## 4. Tricks

- **Count pairs with `a[i] & a[j] == 0`** (165E): `f[mask]` = count of values equal to mask, `sosSubsets`, then look up `f[~a[i] & full]`.
- **Count subsets with AND = 0** (449D): `sosSupersets` gives "how many numbers contain mask", then inclusion–exclusion over masks.
- **XOR of all subarrays / pairs:** work bit by bit and count how many results have that bit set.
- **Number of subsets with XOR = x:** `2^(n − xbRank)` if `xbCanMake(x)`, else 0 (959F).
- **Reset the basis** between test cases: `memset(xb, 0, sizeof xb); xbRank = 0;`.

---

## 5. Pitfalls

- `1 << 40` is an `int` overflow. Write `1LL << 40`.
- `__builtin_popcount` (no `ll`) truncates to 32 bits.
- Operator precedence: `x & 1 == 0` means `x & (1 == 0)`. Write `(x & 1) == 0`.
- `2²⁰ · 20` is fine; `2²⁵ · 25` usually isn't.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1097B Petr and a Combination Lock](https://codeforces.com/problemset/problem/1097/B) | 1200 | brute force over all masks |
| [165E Compatible Numbers](https://codeforces.com/problemset/problem/165/E) | 2200 | SOS over submasks, keep a witness |
| [1101G (Zero XOR Subset)-less](https://codeforces.com/problemset/problem/1101/G) | 2300 | answer = rank of the prefix XORs |
| [449D Jzzhu and Numbers](https://codeforces.com/problemset/problem/449/D) | 2400 | supersets SOS + inclusion–exclusion |
| [959F Mahmoud and Ehab and yet another xor task](https://codeforces.com/problemset/problem/959/F) | 2400 | prefix bases, count subsets with XOR x |
