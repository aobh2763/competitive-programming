# String Helpers

**Code:** [`string_utils.cpp`](../code/string_utils.cpp)

> **In one sentence:** small helpers for messy input and simple string questions: split, trim, change case, run-length encode, convert bases, check subsequences and palindromes. Real string algorithms live in [Strings](../../Strings/README.md).

---

## 1. When do I reach for it?

- Input like `"3,4,,5"` or whole lines with spaces.
- *"Compress runs of equal letters"*, *"groups of consecutive equal characters"*.
- Number bases 2–36.
- *"Is t a subsequence of s?"*, *"is s a palindrome?"* (one check, not many).

---

## 2. How to use it

| Call | Meaning |
|---|---|
| `split(s, ',')` | pieces between commas, empty ones kept |
| `splitWords(s)` | pieces between any whitespace, empty ones dropped |
| `join(parts, sep)`, `trim(s)`, `toLower(s)`, `toUpper(s)` | as named |
| `runLength(s)` | `"aaabcc"` → `{('a',3), ('b',1), ('c',2)}` |
| `toBase(n, b)`, `fromBase(s, b)` | `toBase(255, 16) = "ff"` |
| `isSubsequence(t, s)` | can `t` be made by deleting letters of `s`? O(\|s\|) |
| `isPalindromeStr(s)` | reads the same backwards? |

```cpp
int main() {
    int n; cin >> n;
    string line;
    getline(cin >> ws, line);                       // skip the rest of the number's line
    vector<string> words = splitWords(line);
    cout << words.size() << "\n";
}
```

---

## 3. Tricks

- **Letter counts:** `int cnt[26] = {}; for (char c : s) cnt[c - 'a']++;` — anagrams have equal counts.
- **Character ↔ index:** `c - 'a'` and `'a' + i`; digits: `c - '0'`.
- **Number of groups of equal letters** = `runLength(s).size()`; many "min operations" problems only depend on that.
- **Binary representation:** `bitset<32>(x).to_string()` or `toBase(x, 2)`.

---

## 4. Pitfalls

- `cin >> n` then `getline` reads an **empty** line. Use `getline(cin >> ws, s)`.
- `split` keeps empty pieces: `"a,,b"` has 3.
- `fromBase` does no checking and overflows past 64 bits.
- `s = s + c` in a loop is O(n²). Use `s += c`.
