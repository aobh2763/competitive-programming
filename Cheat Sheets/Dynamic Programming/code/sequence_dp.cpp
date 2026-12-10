// =====================================================================
//  SEQUENCE DP — comparing strings / arrays
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE
//    lcs(a, b);                       // longest common SUBSEQUENCE (the string itself)
//    editDistance(a, b);              // fewest insert / delete / replace to turn a into b
//    longestPalSubseq(s);             // longest palindromic SUBSEQUENCE (length)
//    longestCommonSubstring(a, b);    // longest common SUBSTRING (contiguous, length)
//    lisIndices(a);                   // one longest strictly increasing subsequence
//                                     //   (its indices; .size() is the length)
//
//  subsequence = keep some characters in order, gaps allowed   ("ace" in "abcde")
//  substring   = a contiguous piece                            ("bcd" in "abcde")
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== lcs =====
// state:      dp[i][j] = LCS length of the prefixes a[0..i) and b[0..j)
// transition: last chars equal -> dp[i-1][j-1] + 1
//             otherwise        -> max(dp[i-1][j], dp[i][j-1])   (drop one last char)
// base:       dp[0][*] = dp[*][0] = 0 (an empty prefix)
// answer:     dp[n][m]; walk back from there to rebuild the string.   O(n * m)
string lcs(const string& a, const string& b) {
    int N = a.size(), m = b.size();
    vector<vector<int>> dp(N + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= m; j++)
            if (a[i - 1] == b[j - 1]) dp[i][j] = dp[i - 1][j - 1] + 1;
            else dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
    string res;
    int i = N, j = m;
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) { res += a[i - 1]; i--; j--; }   // part of the LCS
        else if (dp[i - 1][j] >= dp[i][j - 1]) i--;
        else j--;
    }
    reverse(res.begin(), res.end());
    return res;
}

// ===== editDistance =====
// state:      dp[i][j] = cost to turn a[0..i) into b[0..j)
// transition: min of  dp[i-1][j] + 1                      (delete a[i-1])
//                     dp[i][j-1] + 1                      (insert b[j-1])
//                     dp[i-1][j-1] + (a[i-1] != b[j-1])   (replace, or free if equal)
// base:       dp[i][0] = i, dp[0][j] = j
// Only the previous row is needed, so two rows are kept.   O(n * m) time, O(m) memory
int editDistance(const string& a, const string& b) {
    int N = a.size(), m = b.size();
    vector<int> prev(m + 1), cur(m + 1);
    for (int j = 0; j <= m; j++) prev[j] = j;
    for (int i = 1; i <= N; i++) {
        cur[0] = i;
        for (int j = 1; j <= m; j++)
            cur[j] = min({prev[j] + 1, cur[j - 1] + 1, prev[j - 1] + (a[i - 1] != b[j - 1])});
        swap(prev, cur);
    }
    return prev[m];
}

// ===== longestPalSubseq =====
// state:      dp[i][j] = answer for the window s[i..j]
// transition: s[i] == s[j] -> dp[i+1][j-1] + 2, else max(dp[i+1][j], dp[i][j-1])
// base:       dp[i][i] = 1
// order:      i from right to left (dp[i+1][..] must be ready)     answer: dp[0][n-1]   O(n^2)
int longestPalSubseq(const string& s) {
    int N = s.size();
    if (N == 0) return 0;
    vector<vector<int>> dp(N, vector<int>(N, 0));
    for (int i = N - 1; i >= 0; i--) {
        dp[i][i] = 1;
        for (int j = i + 1; j < N; j++)
            if (s[i] == s[j]) dp[i][j] = dp[i + 1][j - 1] + 2;
            else dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);
    }
    return dp[0][N - 1];
}

// ===== longestCommonSubstring =====
// state:      dp[i][j] = length of the common piece ENDING at a[i-1] and b[j-1]
// transition: equal chars -> dp[i-1][j-1] + 1, otherwise 0 (the piece is broken)
// answer:     the maximum over all cells.            O(n * m) time, O(m) memory
int longestCommonSubstring(const string& a, const string& b) {
    int N = a.size(), m = b.size(), best = 0;
    vector<int> prev(m + 1, 0), cur(m + 1, 0);
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= m; j++) {
            cur[j] = (a[i - 1] == b[j - 1]) ? prev[j - 1] + 1 : 0;
            best = max(best, cur[j]);
        }
        swap(prev, cur);
    }
    return best;
}

// ===== lisIndices =====
// tails[k] = index of the SMALLEST possible last element of an increasing subsequence of
// length k+1. For each a[i], binary-search the first tail >= a[i] and replace it (or append).
// prevIdx[i] remembers the element before a[i], to rebuild the answer.     O(n log n)
// For NON-decreasing (equal allowed), change  a[tails[mid]] < a[i]  to  <=.
vector<int> lisIndices(const vector<ll>& a) {
    int N = a.size();
    vector<int> tails, prevIdx(N, -1);
    for (int i = 0; i < N; i++) {
        int lo = 0, hi = tails.size();
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (a[tails[mid]] < a[i]) lo = mid + 1; else hi = mid;
        }
        if (lo > 0) prevIdx[i] = tails[lo - 1];
        if (lo == (int)tails.size()) tails.push_back(i);
        else tails[lo] = i;
    }
    vector<int> res;
    for (int i = tails.empty() ? -1 : tails.back(); i != -1; i = prevIdx[i]) res.push_back(i);
    reverse(res.begin(), res.end());
    return res;
}
// =====

#ifdef LOCAL
int main() {
    cout << lcs("AGGTAB", "GXTXAYB") << "\n";                     // GTAB
    cout << editDistance("kitten", "sitting") << "\n";            // 3
    cout << longestPalSubseq("bbbab") << "\n";                    // 4
    cout << longestCommonSubstring("abcdef", "zcdemf") << "\n";   // 3 ("cde")
    vector<ll> a = {10, 9, 2, 5, 3, 7, 101, 18};
    for (int i : lisIndices(a)) cout << a[i] << " ";              // 2 3 7 18
    cout << "\n";
}
#endif
