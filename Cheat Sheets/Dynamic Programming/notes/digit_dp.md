# Digit DP

**Code:** [`digit_dp.cpp`](../code/digit_dp.cpp)

> **In one sentence:** to count the numbers in `[L, R]` with some property of their digits, build the number digit by digit from the left, remembering only a small **state** and whether you are still glued to the upper bound.

---

## 1. When do I reach for it?

- *"How many numbers between L and R (up to 10^18) ..."*
  - *"... have a digit sum divisible by K?"*
  - *"... have at most 3 non-zero digits?"*
  - *"... contain no two equal adjacent digits / never contain 13?"*
  - *"... are divisible by each of their digits?"*
- *"Sum of all such numbers"* (keep a second memo for the sum).

The sign: R is way too big to loop over, but the property only depends on the digits, and you can
check it while reading the digits left to right with a **small memory** (the state).

---

## 2. The idea (in pictures)

Count `f(N)` = how many `x` in `[0, N]` are good. Then `[L, R]` = `f(R) − f(L − 1)`.

![tight vs free digits](images/digit_tree.png)

- While **tight**, the next digit can only go up to `N`'s digit at that position.
- As soon as one digit is **smaller**, every later digit is free (0..9), and the count only depends on
  `(position, state)`. That count is computed once and stored in `digitMemo`.
- There is just one tight path, so the total work is `digits × states × 10`.

**Leading zeros** ("007" = "7") are handled with a `started` flag: until the first non-zero digit,
the state is not changed. That matters for properties like "number of digits" or "last digit".

---

## 3. How to use it

You only edit the 4 lines marked `<-- EDIT`:

| Piece | What to write |
|---|---|
| `DIGIT_STATES` | how many different states exist (state is `0 .. DIGIT_STATES-1`) |
| `DIGIT_START` | the state before any digit |
| `digitStep(state, d)` | the new state after appending digit `d` (return `-1` to reject the number) |
| `digitGood(state)` | is a finished number with this state counted? |

Then call:

| Call | Meaning | Time |
|---|---|---|
| `digitCountUpTo(N)` | how many `x` in `[0, N]` are good (0 for N < 0) | O(digits·states·10) |
| `digitCountRange(L, R)` | how many `x` in `[L, R]` are good | same |

**Example 1** (the one in the file): digit sum divisible by `K`.

```cpp
const int DIGIT_STATES = K;
const int DIGIT_START = 0;
int digitStep(int state, int d) { return (state + d) % K; }
bool digitGood(int state) { return state == 0; }
```

**Example 2:** at most 3 non-zero digits (CF 1036C "Classy Numbers"). The state = how many non-zero digits so far.

```cpp
const int DIGIT_STATES = 4;                    // 0, 1, 2, 3 non-zero digits
const int DIGIT_START = 0;
int digitStep(int state, int d) {
    int next = state + (d != 0);
    return next > 3 ? -1 : next;               // a 4th non-zero digit: reject
}
bool digitGood(int state) { return true; }
```

**Example 3:** no two equal adjacent digits. The state = the last digit (10 = "none yet").

```cpp
const int DIGIT_STATES = 11;
const int DIGIT_START = 10;
int digitStep(int state, int d) { return d == state ? -1 : d; }
bool digitGood(int state) { return true; }
```

---

## 4. Tricks

- **Two properties at once:** combine them into one number, `state = a * B + b`, and set `DIGIT_STATES = A * B`.
- **"Divisible by every digit"**: state = (number mod 2520, lcm of the digits so far). 2520 = lcm(1..9).
- **Sum instead of count:** return a pair `{count, sum}` and, when adding digit `d` at position `pos`, add `d · 10^(digits−1−pos) · count`.
- **Counting in base 2** (or any base): same code, write `N` in that base instead of `to_string`.
- **Many queries with the same rules:** the memo for `tight == false` does not depend on N if you index the position from the **right**. Then you can skip the `memset` between queries.

---

## 5. Pitfalls

- **`L − 1` when L = 0:** `digitCountUpTo(-1)` returns 0, which is correct.
- **The number 0** has no real digits: it is good iff `digitGood(DIGIT_START)`. Check whether the problem counts it.
- **Memo only when not tight.** Storing a tight result in the memo gives wrong answers for the free branches.
- **State too big:** `digitMemo` is `[20][DIGIT_STATES][2]`; with 2520 · 48 states that is fine, with 10^7 it is not.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1036C Classy Numbers](https://codeforces.com/problemset/problem/1036/C) | 1900 | count non-zero digits (Example 2) |
| [628D Magic Numbers](https://codeforces.com/problemset/problem/628/D) | 2200 | position-dependent rule + remainder mod m |
| [1073E Segment Sum](https://codeforces.com/problemset/problem/1073/E) | 2300 | **sum** of numbers, state = mask of used digits |
| [55D Beautiful numbers](https://codeforces.com/problemset/problem/55/D) | 2500 | the mod 2520 + lcm trick |
