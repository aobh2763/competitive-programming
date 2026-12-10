#include <bits/stdc++.h>

using namespace std;

// --- Speed Optimization ---
#define FAST_IO                       \
    ios_base::sync_with_stdio(false); \
    cin.tie(NULL);

// --- Type Aliases ---
using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
using vll = vector<ll>;

// --- Macros ---
#define pb push_back
#define all(v) (v).begin(), (v).end()
#define sz(x) ((int)(x).size())

template <typename T>
ostream &operator<<(ostream &os, const vector<T> &v)
{
    os << "[";
    for (size_t i = 0; i < v.size(); ++i)
    {
        os << v[i];
        if (i != v.size() - 1)
            os << ", ";
    }
    return os << "]";
}

// ==========================================
//             SOLVE FUNCTION
// ==========================================
void solve()
{
    int N, W;

    cin >> N >> W;

    vector<int> w(N);
    vector<ll> v(N);

    ll sum = 0;

    for (int i = 0; i < N; i++)
    {
        cin >> w[i] >> v[i];

        sum += v[i];
    }

    vector<ll> dp(sum + 1, 1e18);
    dp[0] = 0;

    for (int i = 0; i < N; i++)
    {
        for (int c = sum; c >= v[i]; c--)
        {
            dp[c] = min(dp[c], w[i] + dp[c - v[i]]);
        }
    }

    for (int val = sum; val >= 0; val--)
    {
        if (dp[val] <= W)
        {
            cout << val << endl;
            return;
        }
    }
}

int main()
{
    FAST_IO

    int t = 1;
    // cin >> t; // Comment this out if the problem has only 1 test case
    while (t--)
    {
        solve();
    }

    return 0;
}