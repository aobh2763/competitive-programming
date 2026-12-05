#include <bits/stdc++.h>

using namespace std;

int main()
{
	int t;

	cin >> t;

	while (t-- > 0)
	{
		int a, b, c;

		cin >> a >> b >> c;

		if ((a != b) && (a != c) && (b != c))
		{
			int maxi = max(a, max(b, c));
			int mini = min(a, min(b, c));

			if ((maxi - mini) == 2)
			{
				cout << "YES" << endl;
			}
			else
			{
				cout << "NO" << endl;
			}
		}
		else
		{
			cout << "NO" << endl;
		}
	}

	return 0;
}