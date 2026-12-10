# Number Theory Cheat Sheet

Every topic has a **code file** (`code/*.cpp`, functions you paste into your solution) and a **note**
(`notes/*.md`, when to use it, how it works with pictures, how to call it, tricks, pitfalls, practice problems).

## How the code files work

1. Each file is either one `COPY FROM HERE` / `COPY UNTIL HERE` block, or several **independent blocks**
   between `// ===== name =====` lines. Copy only what you need.
2. Plain functions, no classes or templates. Everything is `long long` (`ll`).
3. A section *"your solution probably already has these (don't copy twice)"* lists what is shared:
   `const ll MOD = 1'000'000'007;` and `power(a, e, m = MOD)` from [modular.cpp](code/modular.cpp).
4. Each file has an example `main` inside `#ifdef LOCAL` (compile with `-DLOCAL` to run it),
   most with a brute-force check.

## Which tool do I need?

![Which number theory tool?](notes/images/nt_chooser.png)

| Topic | Note | Code | Time |
|---|---|---|---|
| `power`, `invMod`, mod rules | [modular.md](notes/modular.md) | [modular.cpp](code/modular.cpp) | O(log e) |
| `extGcd`, inverse mod any m, `ax + by = c`, CRT | [gcd_crt.md](notes/gcd_crt.md) | [gcd_crt.cpp](code/gcd_crt.cpp) | O(log) |
| `nCr`, Catalan, stars and bars, Lucas | [combinatorics.md](notes/combinatorics.md) | [combinatorics.cpp](code/combinatorics.cpp) | O(N) once, O(1) each |
| Sieve, `spf`, φ/μ for all, segmented sieve | [sieve.md](notes/sieve.md) | [sieve.cpp](code/sieve.cpp) | O(N) |
| Factor / divisors / φ of one number, ⌊n/i⌋ blocks | [number_functions.md](notes/number_functions.md) | [number_functions.cpp](code/number_functions.cpp) | O(√n) |
| Miller–Rabin, Pollard rho (10¹⁸) | [primality.md](notes/primality.md) | [primality.cpp](code/primality.cpp) | ~n^(1/4) |
| Matrix power, linear recurrences | [matrix_expo.md](notes/matrix_expo.md) | [matrix_expo.cpp](code/matrix_expo.cpp) | O(d³ log n) |
| NTT polynomial multiply | [ntt.md](notes/ntt.md) | [ntt.cpp](code/ntt.cpp) | O(n log n) |
| Discrete log, primitive root | [discrete_log.md](notes/discrete_log.md) | [discrete_log.cpp](code/discrete_log.cpp) | O(√m) |

The pictures are drawn with LaTeX (TikZ). Their sources are in `notes/images/src/`; after editing
one, run `./build.sh` there (or `./build.sh 'comb_*'`) to regenerate the PNGs. Needs `tectonic` and `pdftocairo`.

## Learning order

1. `modular` — needed by almost every counting problem.
2. `combinatorics`, `number_functions`, `sieve`, `gcd_crt`.
3. `matrix_expo`, then `ntt`, `primality`, `discrete_log` when a problem needs them.

## Which factorisation?

| Situation | Use |
|---|---|
| Many numbers, each ≤ ~10⁷ | `sieveInit` + `factorSieve`, O(log x) each |
| A few numbers, each ≤ ~10¹² | `trialFactor`, O(√n) |
| Numbers up to 10¹⁸ | `pollardFactor` |

## Handy facts

- **Fermat:** `p` prime, `p ∤ a` ⇒ `a^(p−1) ≡ 1 (mod p)`, so `a⁻¹ = a^(p−2)` and exponents can be reduced mod `p − 1`.
- **Euler:** `gcd(a, m) = 1` ⇒ `a^φ(m) ≡ 1 (mod m)`. For any `a` and `e ≥ log₂ m`: `aᵉ ≡ a^(e mod φ(m) + φ(m))`.
- **φ(n)** = `n · Π(1 − 1/p)`; the sum of φ(d) over the divisors `d` of `n` is `n`.
- **Divisor count** `d(n) = Π(eᵢ + 1)`: at most 1344 for n ≤ 10⁹, 103 680 for n ≤ 10¹⁸.
- **Prime counts:** 78 498 below 10⁶, 664 579 below 10⁷, 50 847 534 below 10⁹. Gaps between primes below 10⁹ are under 300.
- **Useful primes:** 10⁹ + 7 (primitive root 5), 998244353 (primitive root 3, NTT-friendly), 10⁹ + 9.
- **Wilson:** `(p − 1)! ≡ −1 (mod p)` for prime `p`.

## Pitfalls that apply to everything here

- **Negative remainders:** in C++ `-7 % 5 == -2`. Normalise with `((x % m) + m) % m`.
- **Overflow:** `a * b % m` needs `a * b` to fit in 64 bits: fine for `m` up to ~3·10⁹; above that use `mulmod`.
- **Division mod m** = multiply by the inverse. It exists only if `gcd(a, m) = 1`; Fermat's `invMod` also needs `m` prime.
- **Modulus choice:** NTT needs 998244353; factorial tables need a prime modulus larger than `N`.
- **`1e9 + 7` is a double.** Write `1'000'000'007`.
