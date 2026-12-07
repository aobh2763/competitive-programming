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
void dfs(ll current, map<ll, vector<ll>> connectsTo, vector<bool> &visited)
{
    visited[current] = true;

    for (int i = 0; i < connectsTo[current].size(); i++)
    {
        if (!visited[connectsTo[current][i]])
            dfs(connectsTo[current][i], connectsTo, visited);
    }
}

void solve()
{
    ll n, r;

    cin >> n >> r;

    vector<ll> x = vector<ll>(n);
    vector<ll> y = vector<ll>(n);

    for (int i = 0; i < n; i++)
    {
        cin >> x[i] >> y[i];
    }

    if (n == 1)
    {
        cout << "YES" << endl;
        return;
    }

    map<ll, vector<ll>> connectsTo;

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (((x[i] - x[j]) * (x[i] - x[j])) + ((y[i] - y[j]) * (y[i] - y[j])) <= r * r)
            {
                connectsTo[i].push_back(j);
                connectsTo[j].push_back(i);
            }
        }
    }

    vector<bool> visited = vector<bool>(n, false);

    dfs(0, connectsTo, visited);

    if (visited[n - 1])
    {
        cout << "YES" << endl;
    }
    else
    {
        cout << "NO" << endl;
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