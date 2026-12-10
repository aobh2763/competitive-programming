# Smallest Rotation & Lyndon Words

**Code:** [`lyndon_rotations.cpp`](../code/lyndon_rotations.cpp)

> **In one sentence:** the lexicographically smallest rotation of a string can be found in O(n) (Duval's algorithm); it is a canonical form, so two strings are rotations of each other iff their smallest rotations match.

---

## 1. When do I reach for it?

- *"Lexicographically smallest cyclic shift"*.
- *"Are these two strings equal up to rotation?"* / *"how many different necklaces in this list?"*: compare canonical forms.
- Rarely: Lyndon factorization itself (some constructive problems).

---

## 2. The idea (in pictures)

![rotations of cabab](images/rotations.png)

A **Lyndon word** is a string strictly smaller than all of its rotations (`ab`, `aab`, `abb`).
Every string splits uniquely into Lyndon words that never increase: `banana` → `b | an | an | a`.
Running that split on `s + s` shows where the smallest rotation starts.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `minRotationIndex(s)` | start of the smallest rotation (smallest index on ties) | O(n) |
| `minRotation(s)` | the rotation itself | O(n) |
| `sameNecklace(a, b)` | is `b` a rotation of `a`? | O(n) |
| `duval(s)` | Lyndon factorization `w₁ ≥ w₂ ≥ … ≥ w_k` | O(n) |

```cpp
int main() {
    int k; cin >> k;
    set<string> kinds;                              // how many different necklaces?
    for (int i = 0; i < k; i++) { string s; cin >> s; kinds.insert(minRotation(s)); }
    cout << kinds.size() << "\n";
}
```

---

## 4. Tricks

- **Without this code:** "is `b` a rotation of `a`?" is also `a.size() == b.size()` and `b` occurs in `a + a` ([KMP](kmp.md)).
- **Rotations of a number array:** change `string` to `vector<int>`; the code only uses `<` and `==`.
- **Smallest over rotations and an extra operation** (496B: add to all digits, then rotate): try every value of the other operation, take `minRotation` each time.

---

## 5. Pitfalls

- `minRotation` is about **rotations**, not reversals. "Same up to rotation **or reflection**" → also try the reversed string.
- For n ≤ 1000 the brute force over all rotations is simpler and fine.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [496B Secret Combination](https://codeforces.com/problemset/problem/496/B) | 1500 | smallest rotation for each digit shift |
| [1690F Shifting String](https://codeforces.com/problemset/problem/1690/F) | 1700 | smallest period of rotation on each cycle |
