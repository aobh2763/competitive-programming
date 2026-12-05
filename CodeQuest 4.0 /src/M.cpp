#include <bits/stdc++.h>

using namespace std;

int main()
{
	int n;

	cin >> n;

	vector<string> s = vector<string>(n);

	int longestLenIndex = -1;
	int longestLen = 0;

	for (int i = 0; i < n; i++)
	{
		cin >> s[i];

		int currLen = s[i].length();

		if (currLen > longestLen)
		{
			longestLen = currLen;
			longestLenIndex = i;
		}
	}

	string longestString = s[longestLenIndex];

	bool possible = true;

	for (int i = 0; i < n; i++)
	{
		if (longestString.find(s[i]) == longestString.npos)
		{
			possible = false;
		}
	}

	if (!possible)
	{
		cout << "NO" << endl;

		return 0;
	}

	cout << "YES" << endl;

	for (int i = 0; i < n; i++)
	{
		for (int j = i; j < n - 1; j++)
		{
			if (s[j].length() > s[j + 1].length())
			{
				string tmp = s[j];
				s[j] = s[j + 1];
				s[j + 1] = tmp;
			}
		}
	}

	for (int i = 0; i < n; i++)
	{
		cout << s[i] << endl;
	}

	return 0;
}