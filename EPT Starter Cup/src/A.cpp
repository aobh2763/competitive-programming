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
    ll a, b;

    cin >> a >> b;

    ll nb;

    if (a <= b)
    {
        nb = (a / 3) * 2;

        ll resta = a - ((a / 3) * 3);
        ll restb = b - ((a / 3) * 3);

        if ((resta >= 1 && restb >= 2) || (resta) >= 2 && restb >= 1)
        {
            nb++;
        }
    }
    else
    {
        nb = (b / 3) * 2;

        ll resta = a - ((b / 3) * 3);
        ll restb = b - ((b / 3) * 3);

        if ((resta >= 1 && restb >= 2) || (resta) >= 2 && restb >= 1)
        {
            nb++;
        }
    }

    cout << nb << endl;
}

int main()
{
    FAST_IO

    int t = 1;
    cin >> t; // Comment this out if the problem has only 1 test case
    while (t--)
    {
        solve();
    }

    return 0;
}