// =====================================================================
//  FAST I/O with fread / fwrite
//  Only needed for ~10^6+ numbers. Usually this is enough (and much safer):
//      ios::sync_with_stdio(false); cin.tie(nullptr);   +  '\n' instead of endl
//  Do NOT mix these functions with cin / scanf / cout in the same program.
//
//  HOW TO USE
//    ll x = readInt();            // next integer (may be negative)
//    string s = readWord();       // next whitespace-separated word
//    writeInt(x); writeChar('\n'); writeStr("YES\n");
//    Output is flushed automatically when the program ends (atexit).
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ======================= COPY FROM HERE =======================
char inBuf[1 << 16], outBuf[1 << 16];
int inLen = 0, inPos = 0, outPos = 0;

int readChar() {                               // next byte, -1 at end of input
    if (inPos == inLen) {
        inLen = fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return inBuf[inPos++];
}

ll readInt() {
    int c = readChar();
    while (c != '-' && (c < '0' || c > '9')) c = readChar();
    bool neg = c == '-';
    if (neg) c = readChar();
    ll x = 0;
    for (; c >= '0' && c <= '9'; c = readChar()) x = x * 10 + (c - '0');
    return neg ? -x : x;
}

string readWord() {
    int c = readChar();
    while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = readChar();
    string s;
    for (; c != -1 && c != ' ' && c != '\n' && c != '\r' && c != '\t'; c = readChar()) s += (char)c;
    return s;
}

void flushOut() { fwrite(outBuf, 1, outPos, stdout); outPos = 0; }

void writeChar(char c) {
    if (outPos == (int)sizeof(outBuf)) flushOut();
    outBuf[outPos++] = c;
}

void writeStr(const string& s) { for (char c : s) writeChar(c); }

void writeInt(ll x) {
    if (x < 0) { writeChar('-'); x = -x; }
    char tmp[24]; int k = 0;
    do { tmp[k++] = '0' + x % 10; x /= 10; } while (x);
    while (k) writeChar(tmp[--k]);
}

const int fastIoFlushAtExit = atexit(flushOut);    // flush when main returns
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    int N = readInt();
    ll s = 0;
    for (int i = 0; i < N; i++) s += readInt();
    writeInt(s); writeChar('\n');                  // input "3\n1 -2 10" prints 9
    writeStr(readWord() + "!\n");                  // then "hello" prints hello!
}
#endif
