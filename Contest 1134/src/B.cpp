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

		string sequence;

		cin >> sequence;

		int swaps = 0;

		if (sequence.at(0) == 'B')
		{
			swaps++;
		}

		if (n == 1)
		{
			cout << swaps << endl;
			continue;
		}

		int ptr1 = 0, ptr2 = 1;

		while (ptr1 < n - 1)
		{
			if (sequence.at(ptr1) == sequence.at(ptr2))
			{
				swaps++;
			}

			ptr1++;
			ptr2++;
		}

		cout << swaps << endl;
	}

	return 0;
}