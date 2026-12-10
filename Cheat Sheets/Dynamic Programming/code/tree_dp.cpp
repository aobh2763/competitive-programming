// =====================================================================
//  TREE DP & REROOTING
//  dp[v] is built from the dp of v's CHILDREN, so we process children before parents.
//  Nodes 0..n-1, uses the usual global `adj`.
//
//  HOW TO USE  (after filling adj)
//    tdpRoot(root);                 // fills tdpParent, tdpOrder (BFS order), tdpSize
//    maxIndependentSet(w);          // max weight of chosen nodes, no two adjacent
//    treeDiameterDP();              // longest path, in edges
//    sumOfDistances();              // ans[v] = sum of distances from v to all nodes,
//                                   //   for EVERY v (rerooting), O(n)
//
//  The trick for "children before parents" without recursion:
//    tdpOrder is the BFS order (parents before children), so walking it BACKWARDS
//    visits every child before its parent.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// --- your solution already has these (don't copy twice) ---
int n;
vector<vector<int>> adj;

// ======================= COPY FROM HERE =======================
vector<int> tdpParent, tdpOrder, tdpSize;

void tdpRoot(int root) {
    int N = adj.size();
    tdpParent.assign(N, -1); tdpSize.assign(N, 1); tdpOrder.clear();
    tdpOrder.push_back(root);
    for (int i = 0; i < (int)tdpOrder.size(); i++) {      // BFS
        int v = tdpOrder[i];
        for (int u : adj[v])
            if (u != tdpParent[v]) { tdpParent[u] = v; tdpOrder.push_back(u); }
    }
    for (int i = N - 1; i > 0; i--)                       // backwards: children first
        tdpSize[tdpParent[tdpOrder[i]]] += tdpSize[tdpOrder[i]];
}

// state:      no[v]  = best in v's subtree if v is NOT chosen
//             yes[v] = best in v's subtree if v IS chosen
// transition: no[v]  = sum over children c of max(no[c], yes[c])   (children are free)
//             yes[v] = w[v] + sum over children c of no[c]         (children must not be chosen)
// answer:     max(no[root], yes[root])                             O(n)
ll maxIndependentSet(const vector<ll>& w) {
    int N = adj.size();
    vector<ll> no(N, 0), yes(N, 0);
    for (int i = N - 1; i >= 0; i--) {
        int v = tdpOrder[i];
        yes[v] += w[v];
        int p = tdpParent[v];
        if (p != -1) {                       // give my answer to my parent
            no[p] += max(no[v], yes[v]);
            yes[p] += no[v];
        }
    }
    int r = tdpOrder[0];
    return max(no[r], yes[r]);
}

// down[v] = longest path going DOWN from v. The longest path whose highest node is v uses
// v's two best children: best1 + best2.                              O(n)
int treeDiameterDP() {
    int N = adj.size(), best = 0;
    vector<int> down(N, 0);
    for (int i = N - 1; i >= 0; i--) {
        int v = tdpOrder[i], best1 = 0, best2 = 0;
        for (int u : adj[v]) {
            if (u == tdpParent[v]) continue;
            int d = down[u] + 1;
            if (d > best1) { best2 = best1; best1 = d; }
            else if (d > best2) best2 = d;
        }
        down[v] = best1;
        best = max(best, best1 + best2);
    }
    return best;
}

// REROOTING.
// Pass 1 (children first): down[v] = sum of distances from v to the nodes of its subtree
//                          = sum over children c of (down[c] + size[c])
// Pass 2 (parents first):  moving the root from p to its child v makes size[v] nodes one step
//                          CLOSER and the other N - size[v] nodes one step FARTHER:
//                          ans[v] = ans[p] - size[v] + (N - size[v])              O(n)
vector<ll> sumOfDistances() {
    int N = adj.size();
    vector<ll> down(N, 0), ans(N, 0);
    for (int i = N - 1; i > 0; i--) {
        int v = tdpOrder[i];
        down[tdpParent[v]] += down[v] + tdpSize[v];
    }
    ans[tdpOrder[0]] = down[tdpOrder[0]];
    for (int i = 1; i < N; i++) {
        int v = tdpOrder[i];
        ans[v] = ans[tdpParent[v]] - tdpSize[v] + (N - tdpSize[v]);
    }
    return ans;
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    //  The tree used in this example (root 0):
    //    0 ── 1 ── 3
    //    │    └─── 4
    //    └── 2
    n = 5;
    adj.assign(n, {});
    int edges[4][2] = {{0, 1}, {0, 2}, {1, 3}, {1, 4}};
    for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }

    tdpRoot(0);
    cout << tdpSize[1] << " " << treeDiameterDP() << "\n";          // 3 3
    cout << maxIndependentSet({1, 2, 3, 4, 5}) << "\n";             // 12 (nodes 2, 3, 4)
    vector<ll> d = sumOfDistances();
    cout << d[0] << " " << d[1] << " " << d[3] << "\n";             // 6 5 8
}
#endif
