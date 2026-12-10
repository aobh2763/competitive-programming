// =====================================================================
//  SMALLEST ROTATION & LYNDON FACTORIZATION (Duval) in O(n)
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE
//    minRotationIndex(s);         // start of the lexicographically smallest rotation
//    minRotation(s);              // that rotation itself ("cabab" -> "ababc")
//    sameNecklace(a, b);          // is b a rotation of a?
//    duval(s);                    // s split into Lyndon words w1 >= w2 >= ... >= wk
//
//  A rotation moves a prefix to the end: rotations of "abc" are abc, bca, cab.
//  A Lyndon word is strictly smaller than every one of its rotations ("aab", "ab", "b").
// =====================================================================
#include <bits/stdc++.h>
using namespace std;

// ===== minRotationIndex + minRotation + sameNecklace =====
// Duval's algorithm run on s + s; the last Lyndon word that starts before n begins
// at the smallest rotation.                                                         O(n)
int minRotationIndex(const string& s) {
    int N = s.size();
    if (N == 0) return 0;
    string d = s + s;
    int i = 0, ans = 0;
    while (i < N) {
        ans = i;
        int j = i + 1, k = i;
        while (j < 2 * N && d[k] <= d[j]) {
            if (d[k] < d[j]) k = i; else k++;
            j++;
        }
        while (i <= k) i += j - k;
    }
    return ans;
}

string minRotation(const string& s) {
    int i = minRotationIndex(s);
    return s.substr(i) + s.substr(0, i);
}

bool sameNecklace(const string& a, const string& b) {
    return a.size() == b.size() && minRotation(a) == minRotation(b);
}

// ===== duval =====
// Grow the current piece while it stays "a Lyndon word repeated, plus a prefix of it";
// when a smaller character breaks that, cut off the full repeats.                    O(n)
vector<string> duval(const string& s) {
    int N = s.size();
    vector<string> res;
    for (int i = 0; i < N;) {
        int j = i + 1, k = i;
        while (j < N && s[k] <= s[j]) {
            if (s[k] < s[j]) k = i; else k++;
            j++;
        }
        while (i <= k) { res.push_back(s.substr(i, j - k)); i += j - k; }
    }
    return res;
}
// =====

#ifdef LOCAL
int main() {
    for (auto& w : duval("banana")) cout << w << " ";                     // b an an a
    cout << "\n" << minRotation("cabab") << " " << minRotationIndex("cabab") << "\n";   // ababc 1
    cout << sameNecklace("abcde", "cdeab") << sameNecklace("abc", "acb") << "\n";      // 10
    mt19937 rng(4);                                                       // brute-force check
    for (int it = 0; it < 3000; it++) {
        string s;
        for (int i = rng() % 12 + 1; i--;) s += 'a' + rng() % 2;
        int best = 0; string bs = s;
        for (int i = 1; i < (int)s.size(); i++) {
            string r = s.substr(i) + s.substr(0, i);
            if (r < bs) { bs = r; best = i; }
        }
        if (best != minRotationIndex(s)) { cout << "BAD " << s << "\n"; return 0; }
    }
    cout << "brute OK\n";
}
#endif
