#include <bits/stdc++.h>

using namespace std;

int main()
{
	int t;

	cin >> t;

	while (t-- > 0)
	{
		int n;

		cin >> n;

		vector<int> a = vector<int>(n);

		bool possible = true;

		int minEven = INT_MAX;
		int maxOdd = 0;

		for (int i = 0; i < n; i++)
		{
			cin >> a[i];

			if (i % 2 == 0)
			{
				maxOdd = max(maxOdd, a[i]);
			}

			if (i % 2 == 1)
			{
				if (i > 1)
				{
					if (a[i] % 2 != a[1] % 2)
					{
						possible = false;
					}
				}

				minEven = min(minEven, a[i]);
			}
		}

		if (minEven < maxOdd)
		{
			possible = false;
		}

		if (possible)
		{
			cout << "YES" << endl;
		}
		else
		{
			cout << "NO" << endl;
		}
	}

	return 0;
}