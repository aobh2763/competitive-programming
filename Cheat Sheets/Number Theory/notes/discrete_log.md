# Discrete Log & Primitive Root

**Code:** [`discrete_log.cpp`](../code/discrete_log.cpp)

> **In one sentence:** to solve `aˣ ≡ b (mod m)` split `x = i·s − j` with `s ≈ √m`; store the `s` "baby" values `b·aʲ` in a hash map and walk the `s` "giant" values `a^(i·s)` until one matches: O(√m) instead of O(m).

---

## 1. When do I reach for it?

- *"Find the smallest x with aˣ ≡ b (mod m)"*.
- Turning a product problem into a sum problem: with a primitive root `g`, every `y ≠ 0 mod p` is `g^k`, so `y₁·y₂` becomes `k₁ + k₂` (mod `p − 1`).
- Solving `xᵏ ≡ b (mod p)`: write `x = g^y`, `b = g^t`, then `k·y ≡ t (mod p − 1)` is a linear equation ([gcd_crt](gcd_crt.md)).

---

## 2. The idea (in pictures)

![baby-step giant-step](images/bsgs.png)

`a^(i·s) = b · aʲ` means `a^(i·s − j) = b`. Every `x` in `[0, s²]` can be written as `i·s − j`, so
checking `s` giant values against `s` baby values covers all of them.

A **primitive root** `g` of a prime `p` is a number whose powers `g¹, g², …, g^(p−1)` hit every
`1..p−1`. To test a candidate: `g^((p−1)/q) ≠ 1` for every prime `q` dividing `p − 1`.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `discreteLog(a, b, m)` | smallest `x ≥ 0` with `aˣ ≡ b (mod m)`, or `-1`. **Any** `m` up to ~3·10⁹ | O(√m) |
| `primitiveRoot(p)` | smallest primitive root of the prime `p` | O(√p + tries · log p) |

```cpp
int main() {
    ll a, b, m; cin >> a >> b >> m;
    cout << discreteLog(a, b, m) << "\n";        // 2 8 13 -> 3
}
```

---

## 4. Tricks

- **Primitive roots worth remembering:** 3 for 998244353, 5 for 10⁹ + 7.
- **k-th root mod p** (1106F): `discreteLog(g, b, p)` gives `t`, solve `k·y ≡ t (mod p − 1)`, answer `g^y`.
- **Many queries with the same `a` and `m`:** keep the hash map of giant steps and only redo the baby side.

---

## 5. Pitfalls

- `unordered_map` with `√m ≈ 5·10⁴` entries is fine; with many test cases, `reserve` it or it gets slow.
- `m` above ~3·10⁹: products overflow; switch to `mulmod`.
- `x = 0` is a valid answer when `b ≡ 1` (the code checks that first).

---

## 6. Practice (Codeforces)

| Problem | Rating | What it trains |
|---|---|---|
| [1106F Lunar New Year and a Recursive Sequence](https://codeforces.com/problemset/problem/1106/F) | 2400 | matrix power on exponents, then a k-th root via discrete log |
