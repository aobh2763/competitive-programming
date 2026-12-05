#include <bits/stdc++.h>

using namespace std;

int main()
{
	int t;

	cin >> t;

	while (t-- > 0)
	{
		long long n;

		cin >> n;

		long long a, b;

		a = ((n * n) + n) / 2;
		b = ((n * n) - n) / 2;

		cout << a << " " << b << endl;
	}

	return 0;
}