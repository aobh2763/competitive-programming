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

ll factoriel(ll n)
{
    ll P = 1;

    for (int i = 0; i < n; i++)
    {
        P *= (i + 1);
    }

    return P;
}

// ==========================================
//             SOLVE FUNCTION
// ==========================================
void generate(string s, string curr, vector<string> &poss)
{
    if (s == "")
    {
        if (find(poss.begin(), poss.end(), curr) == poss.end())
            poss.push_back(curr);
        return;
    }

    for (int i = 0; i < s.length(); i++)
    {
        generate(s.substr(0, i) + s.substr(i + 1, s.length()), curr + s.at(i), poss);
    }
}

bool checkOne(string s, string mask)
{
    for (int i = 0; i < s.length(); i++)
    {
        if (mask.at(i) == '?')
            continue;

        if (mask.at(i) != s.at(i))
        {
            return false;
        }
    }

    return true;
}

set<char> consonents = {'b', 'c', 'd', 'f', 'g', 'h', 'j', 'k', 'l', 'm', 'n', 'p', 'q', 'r', 's', 't', 'v', 'w', 'x', 'y', 'z'};
set<char> vowels = {'a', 'e', 'i', 'o', 'u'};

bool checkTwo(string s)
{
    ll vowSeq = 0;
    ll conSeq = 0;

    for (int i = 0; i < s.length(); i++)
    {
        if (find(consonents.begin(), consonents.end(), s.at(i)) != consonents.end())
        {
            conSeq++;
            vowSeq = 0;
        }
        else
        {
            conSeq = 0;
            vowSeq++;
        }

        if (conSeq > 3 || vowSeq > 3)
        {
            return false;
        }
    }

    return true;
}

void solve()
{
    string s, p;

    cin >> s;
    cin >> p;

    vector<string> poss = vector<string>();

    generate(s, "", poss);

    ll count = 0;

    for (int i = 0; i < poss.size(); i++)
    {
        if (checkOne(poss[i], p) && checkTwo(poss[i]))
            count++;
    }

    cout << count << endl;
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