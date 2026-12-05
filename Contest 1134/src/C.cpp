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

		vector<int> v(n);

		for (int i = 0; i < n; i++)
		{
			cin >> v[i];
		}

		if (n == 1)
		{
			cout << 1 << endl;
			cout << v[0] << endl;

			continue;
		}

		sort(v.begin(), v.end());

		vector<int> shelf(n, -1);

		int seen = 2;

		for (int i = 0; i < n / 2; i++)
		{
			shelf[i] = v[2 * i];
			shelf[n - (i + 1)] = v[2 * i + 1];

			if (i > 0)
			{
				if (shelf[i] != shelf[i - 1])
				{
					seen++;
				}
				if (shelf[n - (i + 1)] != shelf[n - i])
				{
					seen++;
				}
			}
		}

		if (n % 2 == 1)
		{
			shelf[(n / 2)] = v[n - 1];

			if (shelf[(n / 2)] != shelf[(n / 2) - 1] || shelf[(n / 2)] != shelf[(n / 2) + 1])
			{
				seen++;
			}
		}

		cout << seen << endl;

		for (int i = 0; i < n; i++)
		{
			cout << shelf[i] << " ";
		}

		cout << endl;
	}

	return 0;
}