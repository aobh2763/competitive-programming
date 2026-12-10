// =====================================================================
//  KMP / PREFIX FUNCTION — pattern search, periods, borders in O(n)
//  Each block between two "=====" lines is INDEPENDENT (except prefixFunction,
//  which the others need): copy only what you need.
//
//  HOW TO USE
//    vector<int> pi = prefixFunction(s);  // pi[i] = longest border of s[0..i]
//    kmpSearch(t, p);                     // every start index of p in t (overlaps too)
//    smallestPeriod(s);                   // smallest q with s[i] == s[i + q] for all i
//    repeatingUnit(s);                    // shortest u with s = u u u ... u (else n)
//    allBorders(s);                       // every border length, longest first
//    countPrefixOccurrences(s);           // occ[len] = times the prefix of length len appears
//
//  A BORDER of s is a string that is both a prefix and a suffix of s (not s itself).
//  "abacaba" has borders "aba" and "a".
// =====================================================================
#include <bits/stdc++.h>
using namespace std;

// ===== prefixFunction (needed by every other block) =====
// pi[i] = length of the longest border of s[0..i]. To get pi[i], try to EXTEND the border of
// s[0..i-1] by s[i]; if that fails, fall back to the next shorter border pi[k-1].  O(n)
vector<int> prefixFunction(const string& s) {
    int N = s.size();
    vector<int> pi(N, 0);
    for (int i = 1; i < N; i++) {
        int k = pi[i - 1];
        while (k > 0 && s[i] != s[k]) k = pi[k - 1];
        if (s[i] == s[k]) k++;
        pi[i] = k;
    }
    return pi;
}

// ===== kmpSearch =====
// prefixFunction of p + '#' + t: wherever pi reaches |p|, a full copy of p ends there.  O(n + m)
vector<int> kmpSearch(const string& t, const string& p) {
    vector<int> res;
    if (p.empty()) return res;
    string s = p + '\x01' + t;               // separator that appears in neither string
    vector<int> pi = prefixFunction(s);
    int m = p.size();
    for (int i = m + 1; i < (int)s.size(); i++)
        if (pi[i] == m) res.push_back(i - 2 * m);
    return res;
}

// ===== smallestPeriod + repeatingUnit =====
// Longest border b  ->  the string repeats with period n - b.                         O(n)
int smallestPeriod(const string& s) {
    if (s.empty()) return 0;
    return s.size() - prefixFunction(s).back();
}

// "abcabc" -> 3, "abcab" -> 5 (period 3 does not divide 5, so no exact repetition).
int repeatingUnit(const string& s) {
    int N = s.size(), q = smallestPeriod(s);
    return (N > 0 && N % q == 0) ? q : N;
}

// ===== allBorders =====
// The borders of s are pi[n-1], then the borders of THAT prefix, and so on.          O(n)
vector<int> allBorders(const string& s) {
    vector<int> res;
    if (s.empty()) return res;
    vector<int> pi = prefixFunction(s);
    for (int k = pi.back(); k > 0; k = pi[k - 1]) res.push_back(k);
    return res;
}

// ===== countPrefixOccurrences =====
// occ[len] (1 <= len <= n): how many times s[0..len) occurs in s. Every position i "sees" the
// prefix of length pi[i], and through it all shorter borders: push counts down the chain. O(n)
vector<int> countPrefixOccurrences(const string& s) {
    int N = s.size();
    vector<int> pi = prefixFunction(s), occ(N + 1, 0);
    for (int i = 0; i < N; i++) occ[pi[i]]++;
    for (int i = N - 1; i > 0; i--) occ[pi[i - 1]] += occ[i];
    for (int i = 1; i <= N; i++) occ[i]++;         // the prefix itself
    return occ;
}
// =====

#ifdef LOCAL
int main() {
    for (int x : prefixFunction("abacabab")) cout << x << " ";   // 0 0 1 0 1 2 3 2
    cout << "\n";
    for (int i : kmpSearch("abababa", "aba")) cout << i << " ";  // 0 2 4
    cout << "\n" << smallestPeriod("abcabcab") << " " << repeatingUnit("abcabc")
         << " " << repeatingUnit("abcab") << "\n";              // 3 3 5
    for (int b : allBorders("abaaba")) cout << b << " ";         // 3 1
    cout << "\n";
    vector<int> occ = countPrefixOccurrences("aaaa");
    cout << occ[1] << occ[2] << occ[3] << occ[4] << "\n";        // 4321
    mt19937 rng(1);                                              // brute-force check
    for (int it = 0; it < 2000; it++) {
        string t, p;
        for (int i = rng() % 30; i--;) t += 'a' + rng() % 2;
        for (int i = rng() % 4 + 1; i--;) p += 'a' + rng() % 2;
        vector<int> slow;
        for (int i = 0; i + p.size() <= t.size(); i++) if (t.compare(i, p.size(), p) == 0) slow.push_back(i);
        if (slow != kmpSearch(t, p)) { cout << "BAD\n"; return 0; }
        if (t.empty()) continue;
        vector<int> o = countPrefixOccurrences(t);
        for (size_t len = 1; len <= t.size(); len++) {
            int c = 0;
            for (size_t i = 0; i + len <= t.size(); i++) c += t.compare(i, len, t, 0, len) == 0;
            if (c != o[len]) { cout << "BAD occ\n"; return 0; }
        }
    }
    cout << "brute OK\n";
}
#endif
