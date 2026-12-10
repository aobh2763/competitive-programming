// Random test generator for stress.sh. Prints ONE input. Keep it SMALL (n <= 10, small values):
// a small failing test is easy to debug by hand.
// The test number comes in argv[1] and is used as the seed, so a failing test can be reproduced:
//     ./gen 37 > in.txt
// Example problem: "given n numbers, print the maximum sum of a non-empty subarray".
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char* argv[]) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) { return (int)(rng() % (r - l + 1)) + l; };
    int n = rnd(1, 6);
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << rnd(-5, 5) << " ";
    cout << "\n";
}
