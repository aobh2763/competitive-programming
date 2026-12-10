// =====================================================================
//  AHO-CORASICK — search MANY patterns in a text in one pass
//  (lowercase a-z; change the 26 and the 'a' otherwise)
//
//  HOW TO USE
//    acInit();                    // once per test case
//    int id = acAdd(p);           // for every pattern; ids are 0, 1, 2, ...
//    acBuild();                   // after all acAdd calls
//    acCount(text);               // occ[id] = occurrences of pattern id in text (overlaps too)
//    acContainsAny(text);         // does text contain at least one pattern?
//
//    Your own DP over the automaton: from node v reading letter c go to acGo[v][c]
//    (always valid after acBuild); acHit[v] says "some pattern ends here".
//
//  Build O(26 * total pattern length), each text O(|text| + nodes).
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ======================= COPY FROM HERE =======================
vector<array<int, 26>> acGo;     // trie edges; after acBuild a full automaton
vector<int> acLink;              // longest proper suffix of this node that is also a trie node
vector<int> acEnd;               // acEnd[id] = node where pattern id ends
vector<int> acOrder;             // nodes in BFS order (shorter first)
vector<char> acHit;              // a pattern ends at this node or at one of its suffix links

void acInit() {
    acGo.assign(1, {}); acGo[0].fill(-1);
    acLink.assign(1, 0); acEnd.clear(); acOrder.clear();
}

int acAdd(const string& p) {
    int v = 0;
    for (char ch : p) {
        int c = ch - 'a';
        if (acGo[v][c] == -1) {
            acGo[v][c] = acGo.size();
            acGo.push_back({}); acGo.back().fill(-1); acLink.push_back(0);
        }
        v = acGo[v][c];
    }
    acEnd.push_back(v);
    return acEnd.size() - 1;
}

// BFS: the link of child u (by letter c) of v is go[link(v)][c]. A missing edge copies the
// edge of the link: "if I can't extend, fall back to the longest suffix that can".
void acBuild() {
    int sz = acGo.size();
    acHit.assign(sz, 0);
    for (int e : acEnd) acHit[e] = 1;
    queue<int> q;
    for (int c = 0; c < 26; c++) {
        if (acGo[0][c] == -1) acGo[0][c] = 0;
        else { acLink[acGo[0][c]] = 0; q.push(acGo[0][c]); }
    }
    while (!q.empty()) {
        int v = q.front(); q.pop();
        acOrder.push_back(v);
        acHit[v] |= acHit[acLink[v]];
        for (int c = 0; c < 26; c++) {
            int u = acGo[v][c];
            if (u == -1) acGo[v][c] = acGo[acLink[v]][c];
            else { acLink[u] = acGo[acLink[v]][c]; q.push(u); }
        }
    }
}

// Count visits per node, then pass each count to the suffix link (longest nodes first):
// standing at v also means standing at every suffix of v.
vector<ll> acCount(const string& text) {
    vector<ll> visits(acGo.size(), 0);
    int v = 0;
    for (char ch : text) { v = acGo[v][ch - 'a']; visits[v]++; }
    for (int i = (int)acOrder.size() - 1; i >= 0; i--) visits[acLink[acOrder[i]]] += visits[acOrder[i]];
    vector<ll> occ(acEnd.size());
    for (size_t id = 0; id < acEnd.size(); id++) occ[id] = visits[acEnd[id]];
    return occ;
}

bool acContainsAny(const string& text) {
    int v = 0;
    for (char ch : text) { v = acGo[v][ch - 'a']; if (acHit[v]) return true; }
    return false;
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    acInit();
    for (string p : {"he", "she", "his", "hers"}) acAdd(p);
    acBuild();
    for (ll x : acCount("ushers")) cout << x << " ";                              // 1 1 0 1
    cout << "\n" << acContainsAny("xyz") << acContainsAny("ahistory") << "\n";     // 01
    mt19937 rng(5);                                                               // brute-force check
    for (int it = 0; it < 500; it++) {
        acInit();
        vector<string> ps(rng() % 5 + 1);
        for (auto& p : ps) { for (int i = rng() % 3 + 1; i--;) p += 'a' + rng() % 2; acAdd(p); }
        acBuild();
        string t;
        for (int i = rng() % 30; i--;) t += 'a' + rng() % 2;
        vector<ll> occ = acCount(t);
        bool any = false;
        for (size_t id = 0; id < ps.size(); id++) {
            ll c = 0;
            for (size_t i = 0; i + ps[id].size() <= t.size(); i++) c += t.compare(i, ps[id].size(), ps[id]) == 0;
            if (c != occ[id]) { cout << "BAD\n"; return 0; }
            any |= c > 0;
        }
        if (any != acContainsAny(t)) { cout << "BAD any\n"; return 0; }
    }
    cout << "brute OK\n";
}
#endif
