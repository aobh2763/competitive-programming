#include <bits/stdc++.h>

using namespace std;

int main()
{
	int t;

	cin >> t;

	while (t-- > 0)
	{
		int n, q;

		cin >> n >> q;

		vector<int> a = vector<int>(n);
		vector<int> k = vector<int>(q);

		for (int i = 0; i < n; i++)
		{
			cin >> a[i];
		}

		for (int i = 0; i < q; i++)
		{
			cin >> k[i];
		}

		map<int, int> currSums;
		map<int, int> counters;
		map<int, int> maxSums;

		for (int i = 0; i < n; i++)
		{
			for (int q : k)
			{
				currSums[q] += a[i];

				counters[q]++;

				if (counters[q] == q)
				{
					maxSums[q] = max(maxSums[q], currSums[q]);
					currSums[q] = 0;
					counters[q] = 0;
				}
			}
		}

		for (int q : k)
			maxSums[q] = max(maxSums[q], currSums[q]);

		int allSum = 0;

		for (int q : k)
		{
			allSum += maxSums[q];
		}

		cout << allSum << endl;
	}

	return 0;
}