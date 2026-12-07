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

vector<ll> ext_gcd(ll a, ll b)
{
    ll x0 = 1;
    ll y0 = 0;
    ll x1 = 0;
    ll y1 = 1;
    ll q, tmp;
    while (b)
    {
        q = a / b;
        tmp = b;
        b = a - q * b;
        a = tmp;
        tmp = x1;
        x1 = x0 - q * x1;
        x0 = x1;
        tmp = y1;
        y1 = y0 - q * y1;
        y0 = tmp;
    }

    vector<ll> vec = vector<ll>(3);
    vec[0] = a;
    vec[1] = x0;
    vec[2] = y0;

    return vec;
}

pair<ll, ll> crt(ll r1, ll m1, ll r2, ll m2)
{
    vector<ll> tpl = ext_gcd(m1, m2);
    ll g = tpl[0];
    ll p = tpl[1];

    if ((r2 - r1) % g)
    {
        return pair<ll, ll>(NULL, NULL);
    }

    return pair<ll, ll>(1, 1);
}

void solve()
{
    ll n;

    cin >> n;

    vector<ll> m = vector<ll>(n);
    vector<ll> r = vector<ll>(n);

    for (ll i = 0; i < n; i++)
    {
        cin >> m[i] >> r[i];
    }

    ll rr = 0;
    ll mm = 1;

    if (n == 1)
    {
        cout << "GENIUNE" << endl;
        return;
    }

    for (ll i = 0; i < n; i++)
    {
        for (ll j = i + 1; j < n; j++)
        {
            pair<ll, ll> tpl2 = crt(r[i], m[i], r[j], m[j]);
            if (tpl2.first == NULL)
            {
                cout << "FORGED" << endl;
                return;
            }
        }
    }

    cout << "GENUINE" << endl;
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