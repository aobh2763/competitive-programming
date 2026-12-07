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
	int N;

	cin >> N;

	vector<int> h(N);

	for (int i = 0; i < N; i++)
	{
		cin >> h[i];
	}

	vector<int> dp(N, -1);

	dp[0] = 0;
	dp[1] = abs(h[1] - h[0]);

	for (int i = 2; i < N; i++)
	{
		dp[i] = min(
			dp[i - 2] + abs(h[i - 2] - h[i]),
			dp[i - 1] + abs(h[i - 1] - h[i]));
	}

	cout << dp[N - 1] << endl;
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