// =====================================================================
//  CONVEX HULL TRICK with a LI CHAO TREE
//  Keep a set of lines y = m*x + b. Add lines in ANY order and ask
//  "what is the MINIMUM y over all lines at this x?" — both in O(log range).
//
//  It speeds up DPs that look like
//      dp[i] = min over j < i of ( dp[j] + something(j) * something(i) + ... )
//  Rewrite the inside as  m_j * x_i + b_j  : every j becomes a LINE, every i a QUERY.
//  O(n^2) -> O(n log range).
//
//  HOW TO USE
//    lcInit(lo, hi);          // queries will be at integer x in [lo, hi]
//    lcAddLine(m, b);         // add the line y = m*x + b
//    lcQuery(x);              // min over all lines at x  (LC_INF if no line yet)
//
//  Need the MAXIMUM? Add (-m, -b) and use -lcQuery(x).
//  Keep |m * x| + |b| below ~4e18 or it overflows.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ======================= COPY FROM HERE =======================
const ll LC_INF = 4e18;

ll lcLo, lcHi;
vector<ll> lcM, lcB;          // the line stored in each node
vector<int> lcLeft, lcRight;  // children (-1 = not created yet)

int lcNewNode() {
    lcM.push_back(0); lcB.push_back(LC_INF);        // "no line": y = LC_INF everywhere
    lcLeft.push_back(-1); lcRight.push_back(-1);
    return lcM.size() - 1;
}

void lcInit(ll lo, ll hi) {
    lcLo = lo; lcHi = hi;
    lcM.clear(); lcB.clear(); lcLeft.clear(); lcRight.clear();
    lcNewNode();                                     // node 0 = root, covers [lo, hi]
}

ll lcEval(ll m, ll b, ll x) { return m * x + b; }

// Walk down from the root. Each node keeps the line that is lower at its MIDDLE; the other
// line can only still win on one side, so it continues into that half only.
void lcAddLine(ll m, ll b) {
    int node = 0;
    ll l = lcLo, r = lcHi;
    while (true) {
        ll mid = l + (r - l) / 2;
        bool newWinsLeft = lcEval(m, b, l) < lcEval(lcM[node], lcB[node], l);
        bool newWinsMid  = lcEval(m, b, mid) < lcEval(lcM[node], lcB[node], mid);
        if (newWinsMid) { swap(m, lcM[node]); swap(b, lcB[node]); }   // keep the mid-winner here
        if (l == r) return;
        if (newWinsLeft != newWinsMid) {             // the loser can still win on the LEFT
            if (lcLeft[node] == -1) { int c = lcNewNode(); lcLeft[node] = c; }
            node = lcLeft[node]; r = mid;
        } else {                                     // ... or on the RIGHT
            if (lcRight[node] == -1) { int c = lcNewNode(); lcRight[node] = c; }
            node = lcRight[node]; l = mid + 1;
        }
    }
}

// The answer at x is the best line among the nodes on the path root -> x.
ll lcQuery(ll x) {
    ll best = LC_INF;
    int node = 0;
    ll l = lcLo, r = lcHi;
    while (node != -1) {
        best = min(best, lcEval(lcM[node], lcB[node], x));
        if (l == r) break;
        ll mid = l + (r - l) / 2;
        if (x <= mid) { node = lcLeft[node]; r = mid; }
        else          { node = lcRight[node]; l = mid + 1; }
    }
    return best;
}
// ======================= COPY UNTIL HERE ======================

// ----- Worked example (see the note) -----
// Sorted points x[0..n-1]; cut them into consecutive groups. A group x[j..i-1] costs
// (x[i-1] - x[j])^2 + C. Minimise the total.
//   dp[i] = min over j < i of  dp[j] + (x[i-1] - x[j])^2 + C
//         = min over j of  [ (-2 x[j]) * x[i-1] + (dp[j] + x[j]^2) ]  +  x[i-1]^2 + C
//                            \_ slope m_j _/        \_ intercept b_j _/
ll splitCost(const vector<ll>& x, ll C) {
    int cnt = x.size();
    lcInit(*min_element(x.begin(), x.end()), *max_element(x.begin(), x.end()));
    vector<ll> dp(cnt + 1, 0);
    lcAddLine(-2 * x[0], dp[0] + x[0] * x[0]);              // j = 0
    for (int i = 1; i <= cnt; i++) {
        dp[i] = lcQuery(x[i - 1]) + x[i - 1] * x[i - 1] + C;
        if (i < cnt) lcAddLine(-2 * x[i], dp[i] + x[i] * x[i]);   // j = i becomes a line
    }
    return dp[cnt];
}

#ifdef LOCAL
int main() {
    lcInit(-10, 10);
    lcAddLine(2, 1);     // y = 2x + 1
    lcAddLine(-1, 5);    // y = -x + 5
    lcAddLine(0, 3);     // y = 3
    cout << lcQuery(0) << " " << lcQuery(4) << " " << lcQuery(-5) << "\n";   // 1 1 -9
    cout << splitCost({1, 2, 3, 10, 11, 12}, 5) << "\n";                       // 18
}
#endif
