// =====================================================================
//  DSU  (Disjoint Set Union, a.k.a. Union-Find)
//  Keeps groups of items. Merge two groups / "same group?" in ~O(1).
//  Nodes are 0..n-1.
//
//  HOW TO USE
//    dsuInit(n);              // every node alone in its own group
//    dsuUnite(a, b);          // merge the groups of a and b
//                             //   returns false if they were already together
//    dsuSame(a, b);           // true if a and b are in the same group
//    dsuGroupSize(v);         // how many nodes are in v's group
//    dsuGroups                // current number of groups (a variable)
// =====================================================================
#include <bits/stdc++.h>
using namespace std;

// ======================= COPY FROM HERE =======================
vector<int> dsuParent, dsuSize;
int dsuGroups;

void dsuInit(int cnt) {
    dsuParent.resize(cnt);
    for (int i = 0; i < cnt; i++) dsuParent[i] = i;   // everyone is their own boss
    dsuSize.assign(cnt, 1);
    dsuGroups = cnt;
}

// The "boss" (root) of v's group. Also flattens the path (path compression).
int dsuFind(int v) {
    while (dsuParent[v] != v) {
        dsuParent[v] = dsuParent[dsuParent[v]];   // skip a level
        v = dsuParent[v];
    }
    return v;
}

bool dsuUnite(int a, int b) {
    a = dsuFind(a);
    b = dsuFind(b);
    if (a == b) return false;                     // already together
    if (dsuSize[a] < dsuSize[b]) swap(a, b);      // small group joins big group
    dsuParent[b] = a;
    dsuSize[a] += dsuSize[b];
    dsuGroups--;
    return true;
}

bool dsuSame(int a, int b) { return dsuFind(a) == dsuFind(b); }

int dsuGroupSize(int v) { return dsuSize[dsuFind(v)]; }
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    dsuInit(6);
    dsuUnite(0, 1); dsuUnite(1, 2); dsuUnite(3, 4);
    cout << dsuSame(0, 2) << "\n";      // 1
    cout << dsuSame(0, 3) << "\n";      // 0
    cout << dsuGroupSize(1) << "\n";    // 3
    cout << dsuGroups << "\n";          // 3   ({0,1,2} {3,4} {5})
}
#endif
