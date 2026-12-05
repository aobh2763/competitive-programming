#include <bits/stdc++.h>

using namespace std;

int main()
{
	int t;

	cin >> t;

	while (t-- > 0)
	{
		int n, x, s;

		cin >> n >> x >> s;

		string u;

		cin >> u;

		vector<int> emptySeats = vector<int>(x, s);

		int firstEmptyTable = 0;
		int firstUnemptyTable = -1;

		int friends = 0;

		for (char c : u)
		{
			cout << firstEmptyTable << " " << firstUnemptyTable << endl;

			if (c == 'E')
			{
				if (firstUnemptyTable == -1)
					continue;

				friends++;
				emptySeats[firstUnemptyTable]--;

				if (emptySeats[firstUnemptyTable] == 0)
					firstUnemptyTable++;

				if (emptySeats[firstUnemptyTable] == 1)
					firstEmptyTable++;

				if (firstUnemptyTable >= x)
					break;
			}

			if (c == 'I')
			{
				if (firstEmptyTable < x)
				{
					emptySeats[firstEmptyTable]--;

					friends++;

					firstEmptyTable++;

					if (firstUnemptyTable == -1)
					{
						firstUnemptyTable++;

						while (emptySeats[firstUnemptyTable] == 0)
							firstUnemptyTable++;
					}
				}
			}

			if (c == 'A')
			{
				if (firstUnemptyTable == -1)
				{
					friends++;

					firstUnemptyTable++;
					firstEmptyTable++;

					emptySeats[firstUnemptyTable]--;

					continue;
				}

				friends++;
				emptySeats[firstUnemptyTable]--;

				if (emptySeats[firstUnemptyTable] == 0)
					firstUnemptyTable++;

				if (emptySeats[firstUnemptyTable] == 1)
					firstEmptyTable++;

				if (firstUnemptyTable >= x)
					break;
			}
		}

		cout << friends << endl;
	}

	return 0;
}