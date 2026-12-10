# Primality & Factoring up to 10¹⁸

**Code:** [`primality.cpp`](../code/primality.cpp)

> **In one sentence:** Miller–Rabin answers "is n prime?" exactly for any 64-bit `n` with 12 modular powers, and Pollard's rho splits a composite `n` in about `n^(1/4)` steps.

---

## 1. When do I reach for it?

- `n` up to 10¹⁸ and you must test it for primality or factor it. Trial division would need 10⁹ steps.
- For `n ≤ 10¹²` trial division ([number_functions](number_functions.md)) is simpler and fast enough.
- Honestly rare on Codeforces: most problems keep numbers small enough for a sieve or √n.

---

## 2. The idea (in words)

**Miller–Rabin.** Write `n − 1 = d · 2ˢ`. For a prime `n`, any base `a` satisfies: `a^d ≡ 1`, or
one of `a^d, a^(2d), …, a^(2^(s−1)·d)` is `≡ −1`. A composite fails this for most bases, and the
first 12 primes as bases catch **every** composite below 3·10²⁴. So the test is exact.

**Pollard's rho.** Walk `x → x² + c (mod n)`. Modulo a hidden prime factor `p` the walk starts
repeating after about `√p` steps (birthday paradox), much earlier than modulo `n`. When `x` and
`y` (moving twice as fast) collide mod `p`, `gcd(|x − y|, n)` is a multiple of `p`. Recurse on both
halves.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `isPrime(n)` | exact, `n` up to ~1.8·10¹⁹ | ~12 · 64 mulmods |
| `pollardFactor(n)` | sorted `{prime, exponent}` pairs | ~n^(1/4) |

```cpp
int main() {
    unsigned long long n; cin >> n;
    for (auto [p, e] : pollardFactor(n)) cout << p << "^" << e << " ";
}
```

---

## 4. Tricks

- **Divisor count of a 10¹⁸ number:** `pollardFactor` then `Π(e + 1)`.
- **Is n a perfect power?** Factor it and take the gcd of the exponents.
- **Only need "is it prime?"** for many numbers ≤ 10¹⁸: `isPrime` alone, no rho.

---

## 5. Pitfalls

- Use `unsigned long long` (`u64`) for the inputs; the code needs `__int128` (GCC is fine).
- Pollard is randomised; it is correct but the time varies. Many 10¹⁸ inputs (10⁴+) can get slow.
- `pollardFactor(0)` loops forever; `pollardFactor(1)` returns empty.

---

## 6. Practice (Codeforces)

| Problem | Rating | What it trains |
|---|---|---|
| [1033D Divisors](https://codeforces.com/problemset/problem/1033/D) | 2000 | numbers up to 2·10¹⁸ with 3–5 divisors: perfect powers + pairwise gcd |
