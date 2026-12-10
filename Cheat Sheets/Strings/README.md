# Strings Cheat Sheet

Every topic has a **code file** (`code/*.cpp`, functions you paste into your solution) and a **note**
(`notes/*.md`, when to use it, how it works with pictures, how to call it, tricks, pitfalls, practice problems).

## How the code files work

1. Each file is either one `COPY FROM HERE` / `COPY UNTIL HERE` block, or several **independent blocks**
   between `// ===== name =====` lines. Copy only what you need.
2. Plain functions and global vectors, no classes. Names are prefixed by topic
   (`kmpSearch`, `hashGet`, `trieInsert`, `acBuild`, ...) so blocks never clash.
3. Indices are **0-based**. Watch the ranges: `hashGet(h, l, r)` is half-open `[l, r)`,
   `isPalindrome(l, r)` includes `r`.
4. Tries and Aho–Corasick assume lowercase `a`–`z`; call their `...Init()` once per test case.
5. Each file has an example `main` inside `#ifdef LOCAL` (compile with `-DLOCAL` to run it),
   most with a brute-force check.

## Which tool do I need?

![Which string tool?](notes/images/strings_chooser.png)

| Topic | Note | Code | Time |
|---|---|---|---|
| Prefix function, KMP search, periods, borders | [kmp.md](notes/kmp.md) | [kmp.cpp](code/kmp.cpp) | O(n) |
| Z-function | [z_function.md](notes/z_function.md) | [z_function.cpp](code/z_function.cpp) | O(n) |
| Hashing: compare substrings in O(1) | [string_hashing.md](notes/string_hashing.md) | [string_hashing.cpp](code/string_hashing.cpp) | O(n) + O(1) |
| Manacher: all palindromes | [manacher.md](notes/manacher.md) | [manacher.cpp](code/manacher.cpp) | O(n) |
| Trie, XOR trie | [trie.md](notes/trie.md) | [trie.cpp](code/trie.cpp) | O(length) |
| Aho–Corasick: many patterns | [aho_corasick.md](notes/aho_corasick.md) | [aho_corasick.cpp](code/aho_corasick.cpp) | O(26 · total) |
| Suffix array + LCP | [suffix_array.md](notes/suffix_array.md) | [suffix_array.cpp](code/suffix_array.cpp) | O(n log n) |
| Smallest rotation, Lyndon words | [lyndon_rotations.md](notes/lyndon_rotations.md) | [lyndon_rotations.cpp](code/lyndon_rotations.cpp) | O(n) |

The pictures are drawn with LaTeX (TikZ). Their sources are in `notes/images/src/`; after editing
one, run `./build.sh` there (or `./build.sh 'kmp_*'`) to regenerate the PNGs. Needs `tectonic` and `pdftocairo`.

## Learning order

1. `string_hashing` — solves the widest range of problems with one idea.
2. `kmp` (or `z_function`, whichever clicks), then `trie`.
3. `manacher`, `suffix_array`, `aho_corasick`, `lyndon_rotations` when a problem needs them.

## KMP, Z or hashing?

| Question | Simplest tool |
|---|---|
| Find `p` in `t` | any of the three |
| Period / borders | `prefixFunction` |
| "Does a prefix of length L start at i?" | `zFunction` |
| Compare two arbitrary substrings, binary search on length | hashing |
| Palindrome checks | Manacher (or forward + reverse hash) |

## Pitfalls that apply to everything here

- **`string + char` in a loop** (`s = s + c`) copies the string every time: O(n²). Use `s += c` or `push_back`.
- **Passing strings by value** to a function called many times copies them. Use `const string&`.
- **Separators** (`p + '#' + t`) must not appear in the input.
- **`s.size() - 1`** is unsigned: when `s` is empty it's huge. Cast to `int` first.
- **Reading:** `cin >> s` stops at spaces; use `getline` for full lines (and `cin.ignore()` after reading numbers).
