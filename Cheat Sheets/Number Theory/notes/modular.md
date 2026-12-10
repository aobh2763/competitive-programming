# Modular Arithmetic

**Code:** [`modular.cpp`](../code/modular.cpp)

> **In one sentence:** when the answer is huge and the statement says "print it modulo 10⁹ + 7", keep every number in `[0, MOD)` after each `+ − ×`, and replace division by multiplying with an inverse.

---

## 1. When do I reach for it?

- *"Print the answer modulo 10⁹ + 7"* (or 998244353). Almost every counting problem.
- *"Compute a^b"* with `b` up to 10¹⁸.
- *"The answer is a fraction p/q; print p · q⁻¹ mod M"* (expected values, probabilities).

---

## 2. The idea (in pictures)

![arithmetic on a clock](images/mod_clock.png)

Working mod `m` is working on a clock with `m` positions. `+`, `−` and `×` don't care whether
you reduce before or after, so reduce **after every operation** and nothing overflows.

![fast power](images/mod_power.png)

`power` reads the exponent in binary: square the base each step, multiply it in when the bit is
1. That's `log₂ e` steps, so `e = 10¹⁸` takes about 60.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `power(a, e)` / `power(a, e, m)` | aᵉ mod MOD (or mod m, m ≤ ~3·10⁹) | O(log e) |
| `invMod(a)` | a⁻¹ mod MOD. **MOD must be prime** and `a % MOD != 0` | O(log MOD) |
| `inversesUpTo(N)` | `inv[i]` for every 1 ≤ i ≤ N | O(N) |
| `mulmod(a, b, m)` | a·b mod m for m up to ~9·10¹⁸ | O(1) |
| `power64(a, e, m)` | aᵉ mod m for m up to ~9·10¹⁸ | O(log e) |

The four rules, with `x, y` already in `[0, MOD)`:

```cpp
(x + y) % MOD               // add
(x - y + MOD) % MOD         // subtract: C++ % can be negative!
x * y % MOD                 // multiply: x and y must be long long
x * invMod(y) % MOD         // divide
```

Example: the expected value is `p / q`, print it mod MOD.

```cpp
int main() {
    ll p, q; cin >> p >> q;
    cout << p % MOD * invMod(q % MOD) % MOD << "\n";
}
```

---

## 4. Tricks

- **Huge exponent:** for a prime `p` and `a` not a multiple of `p`, `aᵉ = a^(e mod (p−1))`. Example: `a^(b^c)` → `power(a, power(b, c, MOD - 1))`.
- **Many inverses of 1..N** (e.g. harmonic sums): `inversesUpTo(N)` is O(N) instead of N calls to `invMod`.
- **Inverse of a product:** invert once at the end, `invMod(q1 * q2 % MOD)`, instead of inverting each factor.
- **Modulus not prime?** `invMod` silently gives garbage. Use `modInverse` from [gcd_crt](gcd_crt.md).
- **Answer is "0" suspiciously often?** You probably divided by something that is `0 mod p`.

---

## 5. Pitfalls

- `int x = a * b % MOD` with `int a, b` overflows **before** the `%`. Use `ll`.
- `(x - y) % MOD` can be negative; add `MOD` first.
- `power(a, e)` with `a` negative: the code fixes it, but your own `%` won't.
- Comparing values mod p (`max`, `<`) is meaningless: compare the real numbers, or don't.
- `1e9 + 7` is a `double`. Write `1'000'000'007`.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [913A Modular Exponentiation](https://codeforces.com/problemset/problem/913/A) | 900 | when is `m mod 2ⁿ` just `m`? |
| [1312D Count the Arrays](https://codeforces.com/problemset/problem/1312/D) | 1700 | counting mod p, powers of 2 |
| [1279D Santa's Bot](https://codeforces.com/problemset/problem/1279/D) | 1700 | probability as p · q⁻¹ mod p |
