// =====================================================================
//  BACKTRACKING — try every choice, undo it, try the next
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE
//    allSubsets(a);               // every subset (2^n of them), n <= ~20
//    allCombinations(n, k);       // every k-element subset of 0..n-1, in lexicographic order
//    allPermutations(a);          // every ordering (n! of them), n <= ~10
//    countQueens(n);              // ways to place n non-attacking queens, n <= ~14
//    solveSudoku(g);              // g = 9 strings of '1'-'9' and '.'; fills g, false if impossible
//
//  THE PATTERN:
//    void go(state) {
//        if (state is complete) { record it; return; }
//        for (each choice) {
//            if (choice is not allowed) continue;     // prune early: this is what makes it fast
//            apply choice;  go(next state);  undo choice;
//        }
//    }
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== allSubsets =====
// Each subset is a bitmask: bit i set = take a[i].                             O(2^n * n)
vector<vector<ll>> allSubsets(const vector<ll>& a) {
    int N = a.size();
    vector<vector<ll>> res;
    for (int mask = 0; mask < (1 << N); mask++) {
        vector<ll> cur;
        for (int i = 0; i < N; i++) if (mask >> i & 1) cur.push_back(a[i]);
        res.push_back(cur);
    }
    return res;
}

// ===== allCombinations =====
// Choose the next element bigger than the last one; stop when not enough are left.
vector<vector<int>> allCombinations(int N, int k) {
    vector<vector<int>> res;
    vector<int> cur;
    auto go = [&](auto& self, int start) -> void {
        if ((int)cur.size() == k) { res.push_back(cur); return; }
        for (int i = start; i <= N - (k - (int)cur.size()); i++) {   // leave room for the rest
            cur.push_back(i);
            self(self, i + 1);
            cur.pop_back();                                      // undo
        }
    };
    go(go, 0);
    return res;
}

// ===== allPermutations =====
// next_permutation walks through all orderings in lexicographic order (sort first!).
vector<vector<ll>> allPermutations(vector<ll> a) {
    sort(a.begin(), a.end());
    vector<vector<ll>> res;
    do res.push_back(a); while (next_permutation(a.begin(), a.end()));
    return res;                                // duplicates in a are handled: no repeated orders
}

// ===== countQueens =====
// Row by row. Bitmasks of attacked columns and diagonals make "is this square free?" O(1).
int countQueens(int N) {
    int full = (1 << N) - 1, cnt = 0;
    auto go = [&](auto& self, int cols, int d1, int d2) -> void {
        if (cols == full) { cnt++; return; }
        int freeSq = full & ~(cols | d1 | d2);
        while (freeSq) {
            int bit = freeSq & -freeSq;                  // try the lowest free column
            freeSq -= bit;
            self(self, cols | bit, (d1 | bit) << 1 & full, (d2 | bit) >> 1);
        }
    };
    go(go, 0, 0, 0);
    return cnt;
}

// ===== solveSudoku =====
// Fill the empty cell with the FEWEST options first (fail fast).
bool solveSudoku(vector<string>& g) {
    int bestR = -1, bestC = -1, bestMask = 0, bestCnt = 10;
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++) {
            if (g[r][c] != '.') continue;
            int used = 0;
            for (int k = 0; k < 9; k++) {
                if (g[r][k] != '.') used |= 1 << (g[r][k] - '1');
                if (g[k][c] != '.') used |= 1 << (g[k][c] - '1');
                char b = g[r / 3 * 3 + k / 3][c / 3 * 3 + k % 3];
                if (b != '.') used |= 1 << (b - '1');
            }
            int opts = 511 & ~used, cnt = __builtin_popcount(opts);
            if (cnt < bestCnt) { bestCnt = cnt; bestR = r; bestC = c; bestMask = opts; }
        }
    if (bestR == -1) return true;                        // no empty cell: solved
    for (int d = 0; d < 9; d++) {
        if (!(bestMask >> d & 1)) continue;
        g[bestR][bestC] = '1' + d;
        if (solveSudoku(g)) return true;
    }
    g[bestR][bestC] = '.';                               // undo
    return false;
}
// =====

#ifdef LOCAL
int main() {
    cout << allSubsets({1, 2, 3}).size() << " " << allCombinations(5, 2).size() << " "
         << allPermutations({1, 1, 2}).size() << "\n";                       // 8 10 3
    vector<vector<int>> combos = allCombinations(4, 2);
    for (int x : combos[1]) cout << x;                                        // 02
    cout << "\n" << countQueens(8) << " " << countQueens(6) << "\n";          // 92 4
    vector<string> g = {"53..7....", "6..195...", ".98....6.", "8...6...3", "4..8.3..1",
                        "7...2...6", ".6....28.", "...419..5", "....8..79"};
    cout << solveSudoku(g) << " " << g[0] << "\n";                            // 1 534678912
}
#endif
