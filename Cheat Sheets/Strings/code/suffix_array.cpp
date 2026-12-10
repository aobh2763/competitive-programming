// =====================================================================
//  SUFFIX ARRAY + LCP
//  Each block between two "=====" lines is INDEPENDENT (the last three need the first two).
//
//  HOW TO USE
//    vector<int> sa = suffixArray(s);     // sa[k] = start of the k-th smallest suffix
//    vector<int> lcp = lcpArray(s, sa);   // lcp[k] = common prefix of suffixes sa[k], sa[k+1]
//    countDistinctSubstrings(s);
//    saFind(s, sa, p);                    // {lo, hi}: p starts at sa[lo], ..., sa[hi - 1]
//    longestRepeated(s);                  // longest substring occurring twice (overlap ok)
//
//  Two strings? Build on a + '#' + b (a character in neither) and tell suffixes apart
//  by whether sa[k] < a.size().
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== suffixArray + lcpArray =====
// Sort suffixes by their first 1, 2, 4, 8, ... characters. Knowing the order (as a class
// number c[i]) by the first h characters, the order by 2h is the order of the PAIRS
// (c[i], c[i + h]): a counting sort on each half.                               O(n log n)
vector<int> suffixArray(string s) {
    s.push_back('\0');                           // smaller than every letter: ends the suffix
    int N = s.size(), classes = 256;
    vector<int> p(N), c(N), pn(N), cn(N), cnt(max(256, N), 0);
    for (int i = 0; i < N; i++) cnt[(unsigned char)s[i]]++;
    for (int i = 1; i < 256; i++) cnt[i] += cnt[i - 1];
    for (int i = 0; i < N; i++) p[--cnt[(unsigned char)s[i]]] = i;
    for (int i = 0; i < N; i++) c[i] = (unsigned char)s[i];
    for (int h = 1; ; h <<= 1) {
        for (int i = 0; i < N; i++) pn[i] = (p[i] - h + N) % N;     // already sorted by 2nd half
        fill(cnt.begin(), cnt.begin() + classes, 0);
        for (int i = 0; i < N; i++) cnt[c[pn[i]]]++;
        for (int i = 1; i < classes; i++) cnt[i] += cnt[i - 1];
        for (int i = N - 1; i >= 0; i--) p[--cnt[c[pn[i]]]] = pn[i]; // stable sort by 1st half
        cn[p[0]] = 0; classes = 1;
        for (int i = 1; i < N; i++) {
            if (c[p[i]] != c[p[i - 1]] || c[(p[i] + h) % N] != c[(p[i - 1] + h) % N]) classes++;
            cn[p[i]] = classes - 1;
        }
        c.swap(cn);
        if (classes == N || h >= N) break;
    }
    p.erase(p.begin());                          // drop the '\0' suffix
    return p;
}

// Kasai: going from suffix i to suffix i + 1 the LCP with its neighbour drops by at most 1,
// so the counter k only goes down once per step.                                      O(n)
vector<int> lcpArray(const string& s, const vector<int>& sa) {
    int N = s.size();
    vector<int> rnk(N), lcp(max(N - 1, 0));
    for (int i = 0; i < N; i++) rnk[sa[i]] = i;
    for (int i = 0, k = 0; i < N; i++) {
        if (rnk[i] == N - 1) { k = 0; continue; }
        int j = sa[rnk[i] + 1];
        while (i + k < N && j + k < N && s[i + k] == s[j + k]) k++;
        lcp[rnk[i]] = k;
        if (k) k--;
    }
    return lcp;
}

// ===== countDistinctSubstrings =====
// Every substring is a prefix of some suffix. Suffix sa[k] adds n - sa[k] prefixes, of which
// lcp[k-1] were already counted by the previous suffix.
ll countDistinctSubstrings(const string& s) {
    ll N = s.size(), total = N * (N + 1) / 2;
    for (int x : lcpArray(s, suffixArray(s))) total -= x;
    return total;
}

// ===== saFind =====
// Suffixes starting with p form one contiguous range of sa: binary search both ends. O(|p| log n)
pair<int, int> saFind(const string& s, const vector<int>& sa, const string& p) {
    int m = p.size();
    int lo = partition_point(sa.begin(), sa.end(), [&](int i) { return s.compare(i, m, p) < 0; }) - sa.begin();
    int hi = partition_point(sa.begin(), sa.end(), [&](int i) { return s.compare(i, m, p) <= 0; }) - sa.begin();
    return {lo, hi};
}

// ===== longestRepeated =====
string longestRepeated(const string& s) {
    vector<int> sa = suffixArray(s), lcp = lcpArray(s, sa);
    int best = 0, at = 0;
    for (int k = 0; k < (int)lcp.size(); k++) if (lcp[k] > best) { best = lcp[k]; at = sa[k]; }
    return s.substr(at, best);
}
// =====

#ifdef LOCAL
int main() {
    string s = "banana";
    vector<int> sa = suffixArray(s);
    for (int x : sa) cout << x << " ";                                      // 5 3 1 0 4 2
    cout << "\n";
    for (int x : lcpArray(s, sa)) cout << x << " ";                         // 1 3 0 0 2
    cout << "\n" << countDistinctSubstrings(s) << "\n";                      // 15
    auto [lo, hi] = saFind(s, sa, "ana");
    cout << hi - lo << ":"; for (int k = lo; k < hi; k++) cout << " " << sa[k]; cout << "\n";   // 2: 3 1
    cout << longestRepeated(s) << "\n";                                     // ana
    mt19937 rng(6);                                                         // brute-force check
    for (int it = 0; it < 2000; it++) {
        string t;
        for (int i = rng() % 25 + 1; i--;) t += 'a' + rng() % 3;
        vector<int> slow(t.size());
        iota(slow.begin(), slow.end(), 0);
        sort(slow.begin(), slow.end(), [&](int a, int b) { return t.substr(a) < t.substr(b); });
        set<string> subs;
        for (size_t i = 0; i < t.size(); i++) for (size_t l = 1; i + l <= t.size(); l++) subs.insert(t.substr(i, l));
        if (slow != suffixArray(t) || (ll)subs.size() != countDistinctSubstrings(t)) { cout << "BAD " << t << "\n"; return 0; }
    }
    cout << "brute OK\n";
}
#endif
