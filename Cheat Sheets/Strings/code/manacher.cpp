// =====================================================================
//  MANACHER — every palindrome of a string in O(n)
//
//  HOW TO USE
//    manacherInit(s);             // fills palOdd, palEven
//    isPalindrome(l, r);          // is s[l..r] (inclusive) a palindrome?  O(1)
//    countPalindromes();          // number of palindromic substrings (by position)
//    longestPalindrome();         // {start, length} of the longest one
//
//    palOdd[i]  = number of odd palindromes centred AT i     ("aba" around 'b': 2)
//                 = the longest one is s[i - palOdd[i] + 1 .. i + palOdd[i] - 1]
//    palEven[i] = number of even palindromes centred BETWEEN i-1 and i
//                 = the longest one is s[i - palEven[i] .. i + palEven[i] - 1]
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ======================= COPY FROM HERE =======================
vector<int> palOdd, palEven;

// Remember the palindrome [l, r] that reaches furthest right. A centre i inside it is the
// mirror of l + r - i, so it has at least the mirror's radius (cut at r). Then extend.  O(n)
void manacherInit(const string& s) {
    int N = s.size();
    palOdd.assign(N, 0); palEven.assign(N, 0);
    for (int i = 0, l = 0, r = -1; i < N; i++) {
        int k = i > r ? 1 : min(palOdd[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < N && s[i - k] == s[i + k]) k++;
        palOdd[i] = k;
        if (i + k - 1 > r) { l = i - k + 1; r = i + k - 1; }
    }
    for (int i = 0, l = 0, r = -1; i < N; i++) {
        int k = i > r ? 0 : min(palEven[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < N && s[i - k - 1] == s[i + k]) k++;
        palEven[i] = k;
        if (i + k - 1 > r) { l = i - k; r = i + k - 1; }
    }
}

bool isPalindrome(int l, int r) {
    int len = r - l + 1;
    if (len % 2) return palOdd[(l + r) / 2] >= (len + 1) / 2;
    return palEven[(l + r + 1) / 2] >= len / 2;
}

ll countPalindromes() {
    ll total = 0;
    for (int x : palOdd) total += x;
    for (int x : palEven) total += x;
    return total;
}

pair<int, int> longestPalindrome() {
    int best = 0, start = 0;
    for (int i = 0; i < (int)palOdd.size(); i++) {
        if (2 * palOdd[i] - 1 > best) { best = 2 * palOdd[i] - 1; start = i - palOdd[i] + 1; }
        if (2 * palEven[i] > best)    { best = 2 * palEven[i];    start = i - palEven[i]; }
    }
    return {start, best};
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    string s = "abacaba";
    manacherInit(s);
    auto [st, len] = longestPalindrome();
    cout << s.substr(st, len) << " " << countPalindromes() << "\n";              // abacaba 12
    cout << isPalindrome(0, 6) << isPalindrome(1, 3) << isPalindrome(0, 1) << "\n";   // 100
    mt19937 rng(3);                                                              // brute-force check
    for (int it = 0; it < 1000; it++) {
        string t;
        for (int i = rng() % 20 + 1; i--;) t += 'a' + rng() % 2;
        manacherInit(t);
        ll cnt = 0;
        for (int l = 0; l < (int)t.size(); l++) for (int r = l; r < (int)t.size(); r++) {
            string u = t.substr(l, r - l + 1);
            bool pal = u == string(u.rbegin(), u.rend());
            cnt += pal;
            if (pal != isPalindrome(l, r)) { cout << "BAD\n"; return 0; }
        }
        if (cnt != countPalindromes()) { cout << "BAD count\n"; return 0; }
    }
    cout << "brute OK\n";
}
#endif
