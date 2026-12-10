// =====================================================================
//  DIGIT DP — "how many numbers in [L, R] have property P (about their digits)?"
//  Build the number digit by digit from the left, remembering only a small STATE.
//  O(digits * STATES * 10).
//
//  HOW TO USE
//    1. Set DIGIT_STATES = how many different states there are.
//    2. Write the 3 parts marked "<-- EDIT":
//         DIGIT_START               the state before any digit is placed
//         digitStep(state, d)       the new state after appending digit d
//                                   (return -1 to throw the number away)
//         digitGood(state)          does a finished number with this state count?
//    3. digitCountUpTo(N);          // how many x in [0, N] are good
//       digitCountRange(L, R);      // how many x in [L, R] are good
//
//  Leading zeros are skipped automatically ("007" is treated as "7"), so digitStep only
//  sees real digits. The number 0 has no real digits: it is good iff digitGood(DIGIT_START).
//
//  The example below counts numbers whose DIGIT SUM is divisible by K.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ======================= COPY FROM HERE =======================
const int K = 5;                                        // (used by the example rules)
const int DIGIT_STATES = K;                             // <-- EDIT: number of states
const int DIGIT_START = 0;                              // <-- EDIT: state of "no digits yet"
int digitStep(int state, int d) { return (state + d) % K; }   // <-- EDIT: append digit d
bool digitGood(int state) { return state == 0; }               // <-- EDIT: accepted at the end?

string digitN;                         // the upper bound, as a string of digits
ll digitMemo[20][DIGIT_STATES][2];     // [position][state][started], only for tight == false

// Count good ways to fill positions pos.. of digitN.
//   tight   = every digit so far equals digitN's digit (so the next one is capped)
//   started = a non-zero digit has been placed (otherwise we are still in leading zeros)
ll digitGo(int pos, int state, bool tight, bool started) {
    if (pos == (int)digitN.size()) return digitGood(state) ? 1 : 0;
    ll& memo = digitMemo[pos][state][started];
    if (!tight && memo != -1) return memo;
    int limit = tight ? digitN[pos] - '0' : 9;
    ll res = 0;
    for (int d = 0; d <= limit; d++) {
        bool nowStarted = started || d != 0;
        int next = nowStarted ? digitStep(state, d) : state;   // leading zero: state unchanged
        if (next < 0) continue;                                // number rejected
        res += digitGo(pos + 1, next, tight && d == limit, nowStarted);
    }
    if (!tight) memo = res;
    return res;
}

ll digitCountUpTo(ll N) {
    if (N < 0) return 0;
    digitN = to_string(N);
    memset(digitMemo, -1, sizeof digitMemo);
    return digitGo(0, DIGIT_START, true, false);
}

ll digitCountRange(ll L, ll R) { return digitCountUpTo(R) - digitCountUpTo(L - 1); }
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    cout << digitCountUpTo(100) << "\n";        // 20: 0, 5, 14, 19, 23, 28, ..., 91, 96
    cout << digitCountRange(10, 99) << "\n";    // 18: two-digit numbers with digit sum 5, 10 or 15
    cout << digitCountUpTo(1e18) << "\n";       // 200000000000000000 (exactly 1/5 of 0..10^18-1, +0 for 10^18)

    // Brute-force check
    ll brute = 0;
    for (int x = 0; x <= 12345; x++) { int s = 0; for (int y = x; y; y /= 10) s += y % 10; brute += s % K == 0; }
    cout << (brute == digitCountUpTo(12345) ? "brute OK" : "brute MISMATCH") << "\n";
}
#endif
