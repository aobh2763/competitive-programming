// =====================================================================
//  STRING HELPERS — split, trim, case, run-length, bases, subsequence
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE
//    split(s, ',');               // "a,,b" -> {"a", "", "b"}
//    splitWords(s);               // "  a  b " -> {"a", "b"}
//    join(parts, ", ");  trim(s);  toLower(s);  toUpper(s);
//    runLength(s);                // "aaabcc" -> {('a',3), ('b',1), ('c',2)}
//    toBase(n, b); fromBase(s, b);    // bases 2..36, digits 0-9 a-z
//    isSubsequence(t, s);         // can t be obtained by deleting letters of s?
//    isPalindromeStr(s);
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== split, splitWords, join, trim, toLower, toUpper =====
vector<string> split(const string& s, char sep) {
    vector<string> res(1);
    for (char c : s) { if (c == sep) res.push_back(""); else res.back() += c; }
    return res;
}

vector<string> splitWords(const string& s) {
    vector<string> res;
    stringstream in(s);
    for (string w; in >> w;) res.push_back(w);
    return res;
}

string join(const vector<string>& parts, const string& sep) {
    string r;
    for (size_t i = 0; i < parts.size(); i++) { if (i) r += sep; r += parts[i]; }
    return r;
}

string trim(const string& s) {
    size_t l = s.find_first_not_of(" \t\r\n");
    if (l == string::npos) return "";
    size_t r = s.find_last_not_of(" \t\r\n");
    return s.substr(l, r - l + 1);
}

string toLower(string s) { for (char& c : s) c = tolower((unsigned char)c); return s; }
string toUpper(string s) { for (char& c : s) c = toupper((unsigned char)c); return s; }

// ===== runLength =====
vector<pair<char, int>> runLength(const string& s) {
    vector<pair<char, int>> res;
    for (char c : s) {
        if (!res.empty() && res.back().first == c) res.back().second++;
        else res.push_back({c, 1});
    }
    return res;
}

// ===== toBase + fromBase =====
string toBase(ll n, int b) {                   // n >= 0
    if (n == 0) return "0";
    string r;
    for (; n > 0; n /= b) r += "0123456789abcdefghijklmnopqrstuvwxyz"[n % b];
    reverse(r.begin(), r.end());
    return r;
}

ll fromBase(const string& s, int b) {
    ll r = 0;
    for (char c : s) r = r * b + (isdigit((unsigned char)c) ? c - '0' : tolower((unsigned char)c) - 'a' + 10);
    return r;
}

// ===== isSubsequence + isPalindromeStr =====
// Greedy: match each letter of t with the earliest possible letter of s.            O(|s|)
bool isSubsequence(const string& t, const string& s) {
    size_t j = 0;
    for (size_t i = 0; i < s.size() && j < t.size(); i++) if (s[i] == t[j]) j++;
    return j == t.size();
}

bool isPalindromeStr(const string& s) { return equal(s.begin(), s.end(), s.rbegin()); }
// =====

#ifdef LOCAL
int main() {
    cout << join(split("a,,b", ','), "|") << "\n";                  // a||b
    cout << splitWords("  x   y ").size() << "[" << trim("  hi \n") << "]\n";   // 2[hi]
    cout << toUpper("abC") << toLower("ABc") << "\n";               // ABCabc
    for (auto [c, k] : runLength("aaabcc")) cout << c << k;         // a3b1c2
    cout << "\n" << toBase(255, 16) << " " << fromBase("ff", 16) << " " << toBase(5, 2) << "\n";   // ff 255 101
    cout << isSubsequence("ace", "abcde") << isPalindromeStr("level") << isPalindromeStr("ab") << "\n";   // 110
}
#endif
