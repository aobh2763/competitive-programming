#include <bits/stdc++.h>

using namespace std;

long MOD = pow(10, 9) + 7;
vector<long> memo;

long getWays(long n)
{
	long tmp = memo[n];

	if (tmp != -1)
	{
		return tmp;
	}

	memo[n] = (getWays(n - 1) +
			   getWays(n - 2) +
			   getWays(n - 3) +
			   getWays(n - 4) +
			   getWays(n - 5) +
			   getWays(n - 6)) %
			  MOD;

	return memo[n];
}

int main()
{
	long n;

	cin >> n;

	memo = vector<long>(max((long)7, n + 1), -1);

	memo[1] = 1;
	memo[2] = 2;
	memo[3] = 4;
	memo[4] = 8;
	memo[5] = 16;
	memo[6] = 32;

	cout << getWays(n) << endl;

	return 0;
}