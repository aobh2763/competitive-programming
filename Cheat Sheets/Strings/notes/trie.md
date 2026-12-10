# Tries (words and XOR)

**Code:** [`trie.cpp`](../code/trie.cpp)

> **In one sentence:** a tree where every node is a prefix; inserting or looking up a word walks one path, O(length). The same tree over the bits of numbers answers "maximum XOR with x".

---

## 1. When do I reach for it?

- *"How many stored words start with this prefix?"*, a dictionary with inserts and deletes.
- Games or DP over prefixes of a word set (455B).
- *"Maximum XOR of x with any number in the set"*, *"maximum XOR of a subarray"* (prefix XORs), with inserts and deletes.

---

## 2. The idea (in pictures)

![trie](images/trie_words.png)

Words with a common start share nodes. Each node keeps two counters: how many words pass through
(`triePass`) and how many end there (`trieEnd`).

**XOR trie:** store numbers as 30-bit strings, highest bit first. To maximise `x ^ y`, at each
bit go to the child with the **opposite** bit if one exists: a 1 in a higher bit beats anything below.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `trieInit()` | empty trie (once per test case) | O(1) |
| `trieInsert(w)` / `trieErase(w)` | add / remove one copy (lowercase a–z) | O(\|w\|) |
| `trieCount(w)` | copies of exactly `w` | O(\|w\|) |
| `trieCountPrefix(p)` | words starting with `p` | O(\|p\|) |
| `trieLongestPrefix(w)` | longest prefix of `w` that starts some stored word | O(\|w\|) |
| `xtInit()`, `xtInsert(x)`, `xtErase(x)` | XOR trie over `XT_BITS`-bit numbers | O(bits) |
| `xtMaxXor(x)` | max of `x ^ y` over stored `y` (not empty!) | O(bits) |

```cpp
int main() {                                   // 706D: + x, - x, ? x  (0 is always in the set)
    xtInit(); xtInsert(0);
    int q; cin >> q;
    while (q--) {
        char op; int x; cin >> op >> x;
        if (op == '+') xtInsert(x);
        else if (op == '-') xtErase(x);
        else cout << xtMaxXor(x) << "\n";
    }
}
```

---

## 4. Tricks

- **Max XOR subarray:** prefix XORs `P[i]`; `a[l..r]` XOR = `P[r+1] ^ P[l]`. Insert `P` as you go and ask `xtMaxXor(P[i])`.
- **Minimum XOR:** same walk, but prefer the **same** bit.
- **Count y with x ^ y < k:** walk the bits of `k`; when `k` has a 1, add the count of the child that gives a 0 there.
- **Games on a word set** (455B): win/lose for each node is a DP from the leaves up.
- **Memory:** a node per letter, 26 ints each. 10⁶ total letters ≈ 100 MB: reserve or shrink the alphabet.

---

## 5. Pitfalls

- Forgetting `trieInit()` / `xtInit()` between test cases.
- `xtMaxXor` on an empty trie walks into `-1`. Insert something first.
- Values ≥ 2³⁰: raise `XT_BITS` and switch the `int`s to `long long` (`1LL << b`).

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [706D Vasiliy's Multiset](https://codeforces.com/problemset/problem/706/D) | 1800 | XOR trie with deletions |
| [923C Perfect Security](https://codeforces.com/problemset/problem/923/C) | 1800 | greedy minimum XOR, then erase |
| [455B A Lot of Games](https://codeforces.com/problemset/problem/455/B) | 1900 | win/lose DP on a word trie |
| [282E Sausage Maximization](https://codeforces.com/problemset/problem/282/E) | 2200 | prefix XOR vs suffix XOR in a trie |
