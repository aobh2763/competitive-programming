// =====================================================================
//  TRIES — a tree of prefixes
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE (words, lowercase a-z)
//    trieInit();                  // empty trie; call once per test case
//    trieInsert(w);               // add w (duplicates counted)
//    trieErase(w);                // remove one copy of w (false if absent)
//    trieCount(w);                // how many times exactly w was inserted
//    trieCountPrefix(p);          // how many inserted words start with p
//    trieLongestPrefix(w);        // longest prefix of w that starts some stored word
//
//  HOW TO USE (numbers, "maximum XOR")
//    xtInit();  xtInsert(x);  xtErase(x);
//    xtMaxXor(x);                 // max over stored y of x ^ y (trie must not be empty)
// =====================================================================
#include <bits/stdc++.h>
using namespace std;

// ===== word trie =====
// Node 0 is the root. trieNext[v][c] = child of v by letter c (-1 = none).
// triePass[v] = words going through v, trieEnd[v] = words ending exactly at v.     O(|w|) each
vector<array<int, 26>> trieNext;
vector<int> triePass, trieEnd;

void trieInit() {
    trieNext.assign(1, {});
    trieNext[0].fill(-1);
    triePass.assign(1, 0); trieEnd.assign(1, 0);
}

void trieInsert(const string& w) {
    int v = 0;
    triePass[0]++;
    for (char ch : w) {
        int c = ch - 'a';
        if (trieNext[v][c] == -1) {
            trieNext[v][c] = trieNext.size();
            trieNext.push_back({}); trieNext.back().fill(-1);
            triePass.push_back(0); trieEnd.push_back(0);
        }
        v = trieNext[v][c];
        triePass[v]++;
    }
    trieEnd[v]++;
}

int trieFind(const string& w) {                // node reached by w, or -1
    int v = 0;
    for (char ch : w) { v = trieNext[v][ch - 'a']; if (v == -1) return -1; }
    return v;
}

int trieCount(const string& w)       { int v = trieFind(w); return v == -1 ? 0 : trieEnd[v]; }
int trieCountPrefix(const string& p) { int v = trieFind(p); return v == -1 ? 0 : triePass[v]; }

bool trieErase(const string& w) {
    if (trieCount(w) == 0) return false;
    int v = 0;
    triePass[0]--;
    for (char ch : w) { v = trieNext[v][ch - 'a']; triePass[v]--; }
    trieEnd[v]--;
    return true;
}

int trieLongestPrefix(const string& w) {
    int v = 0, len = 0;
    for (char ch : w) {
        int nx = trieNext[v][ch - 'a'];
        if (nx == -1 || triePass[nx] == 0) break;
        v = nx; len++;
    }
    return len;
}

// ===== xor trie =====
// Numbers as XT_BITS-bit strings, highest bit first. To maximise x ^ y, at every bit go to
// the child with the OPPOSITE bit if any stored number is there.                        O(bits)
const int XT_BITS = 30;                        // values below 2^30; use 60 (and ll) for 1e18
vector<array<int, 2>> xtNext;
vector<int> xtCnt;

void xtInit() { xtNext.assign(1, {-1, -1}); xtCnt.assign(1, 0); }

void xtInsert(int x) {
    int v = 0;
    for (int b = XT_BITS - 1; b >= 0; b--) {
        int bit = x >> b & 1;
        if (xtNext[v][bit] == -1) { xtNext[v][bit] = xtNext.size(); xtNext.push_back({-1, -1}); xtCnt.push_back(0); }
        v = xtNext[v][bit];
        xtCnt[v]++;
    }
}

void xtErase(int x) {                          // x must be stored
    int v = 0;
    for (int b = XT_BITS - 1; b >= 0; b--) { v = xtNext[v][x >> b & 1]; xtCnt[v]--; }
}

int xtMaxXor(int x) {
    int v = 0, res = 0;
    for (int b = XT_BITS - 1; b >= 0; b--) {
        int want = (x >> b & 1) ^ 1, nx = xtNext[v][want];
        if (nx != -1 && xtCnt[nx] > 0) { res |= 1 << b; v = nx; }
        else v = xtNext[v][want ^ 1];
    }
    return res;
}
// =====

#ifdef LOCAL
int main() {
    trieInit();
    for (string w : {"apple", "app", "apple", "bat"}) trieInsert(w);
    cout << trieCount("apple") << trieCount("app") << trieCount("ap") << "\n";              // 210
    cout << trieCountPrefix("ap") << trieCountPrefix("b") << trieCountPrefix("") << "\n";  // 314
    trieErase("apple");
    cout << trieCount("apple") << " " << trieLongestPrefix("applesauce") << "\n";          // 1 5
    xtInit();
    for (int v : {3, 10, 5, 25, 2, 8}) xtInsert(v);
    cout << xtMaxXor(5) << "\n";                                                            // 28 (5 ^ 25)
    xtErase(25);
    cout << xtMaxXor(5) << "\n";                                                            // 15 (5 ^ 10)
}
#endif
