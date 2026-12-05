#include <bits/stdc++.h>

using namespace std;

long long knapsack(long long W, vector<long long> &val, vector<long long> &wt)
{
	// dp[i][j] = maximum value that can be attained with weight less than or equal to j using items up to i (0-based index)

	// Initializing dp vector
	vector<long long> dp(W + 1, 0);

	// Taking first i elements
	for (long long i = 1; i <= wt.size(); i++)
	{
		// Starting from back, so that we also have data of
		// previous computation of i-1 items
		for (long long j = W; j >= wt[i - 1]; j--)
		{
			dp[j] = max(dp[j], dp[j - wt[i - 1]] + val[i - 1]);
		}
	}

	return dp[W];
}

int main()
{
	long long N, W;

	cin >> N >> W;

	vector<long long> weights(N), values(N);

	for (long long i = 0; i < N; i++)
	{
		cin >> weights[i] >> values[i];
	}

	cout << knapsack(W, values, weights) << endl;

	return 0;
}