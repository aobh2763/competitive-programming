#include <bits/stdc++.h>

using namespace std;

int main()
{
	long long n, C;

	cin >> n >> C;

	set<long long> fs;
	map<long long, long long> endsToStarts;

	long long s, f;

	long long maxi = 0;

	for (long long i = 0; i < n; i++)
	{
		cin >> s >> f;
		fs.insert(f);

		endsToStarts[f] = max(endsToStarts[f], s);

		maxi = max(maxi, f);
	}

	long long lastClosure = -1;
	long long closed = 0;

	for (auto [f, start] : endsToStarts)
	{
		if (lastClosure == -1)
		{
			lastClosure = f;
			closed++;
		}
		else
		{
			if (start >= lastClosure + C)
			{
				lastClosure = f;
				closed++;
			}
		}
	}

	cout << closed << endl;

	return 0;
}