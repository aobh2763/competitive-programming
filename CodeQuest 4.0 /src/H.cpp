#include <bits/stdc++.h>

using namespace std;

long long MOD = pow(10, 9) + 7;

long long orderedPossibilities(string s, string ch)
{
	if (ch == "" && s == "")
	{
		return 1;
	}

	if (ch == "")
	{
		return 1;
	}

	if (s == "")
	{
		return 0;
	}

	if (s.find(ch[0]) == s.npos)
	{
		return 0;
	}

	long long orderedPos = 0;

	cout << s << endl
		 << ch << endl
		 << endl;

	for (int i = 0; i < s.length(); i++)
	{
		orderedPos += orderedPossibilities(s.substr(i + 1, s.length()), ch.substr(1, ch.length())) % MOD;
	}

	return orderedPos;
}

int main()
{
	string s, ch;

	cin >> s;
	cin >> ch;

	set<char> charsInCh = set<char>();

	for (char c : ch)
	{
		charsInCh.insert(c);
	}

	map<char, int> sCharMap = map<char, int>();

	for (char c : s)
	{
		sCharMap[c]++;
	}

	long long possibilities = 1;

	for (char c : charsInCh)
	{
		possibilities *= sCharMap[c] % MOD;
	}

	if (possibilities == 0)
	{
		cout << 0 << endl;

		return 0;
	}

	cout << (possibilities - orderedPossibilities(s, ch)) % MOD << endl;

	return 0;
}