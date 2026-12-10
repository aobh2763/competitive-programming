// =====================================================================
//  Z-FUNCTION — z[i] = how many characters s[i..] has in common with the START of s
//
//  HOW TO USE
//    vector<int> z = zFunction(s);        // z[0] = n by convention
//    zSearch(t, p);                       // every start index of p in t
//
//  Same power as the prefix function (kmp.cpp); many find z easier to think about:
//  "does the suffix starting at i begin with the whole string / a prefix of length L?"
// =====================================================================
#include <bits/stdc++.h>
using namespace std;

// ======================= COPY FROM HERE =======================
// Keep the window [l, r) that matched the prefix and reaches furthest right. Inside it,
// s[i..] looks like s[i-l..], so z[i] starts from z[i-l] (cut at r) instead of 0.     O(n)
vector<int> zFunction(const string& s) {
    int N = s.size();
    vector<int> z(N, 0);
    if (N == 0) return z;
    z[0] = N;
    for (int i = 1, l = 0, r = 0; i < N; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < N && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
    return z;
}

// z of p + '#' + t: z >= |p| at a position of t means p starts there.                O(n + m)
vector<int> zSearch(const string& t, const string& p) {
    vector<int> res;
    if (p.empty()) return res;
    string s = p + '\x01' + t;
    vector<int> z = zFunction(s);
    int m = p.size();
    for (int i = m + 1; i < (int)s.size(); i++)
        if (z[i] >= m) res.push_back(i - m - 1);
    return res;
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    for (int x : zFunction("aabxaab")) cout << x << " ";         // 7 1 0 0 3 1 0
    cout << "\n";
    for (int i : zSearch("abababa", "aba")) cout << i << " ";    // 0 2 4
    cout << "\n";
    mt19937 rng(2);                                              // brute-force check
    for (int it = 0; it < 2000; it++) {
        string s;
        for (int i = rng() % 30 + 1; i--;) s += 'a' + rng() % 2;
        vector<int> z = zFunction(s);
        for (int i = 0; i < (int)s.size(); i++) {
            int k = 0;
            while (i + k < (int)s.size() && s[k] == s[i + k]) k++;
            if (k != z[i]) { cout << "BAD\n"; return 0; }
        }
    }
    cout << "brute OK\n";
}
#endif
