import sys
import os
import math
from collections import Counter, defaultdict, deque
from heapq import heappush, heappop, heapify
from bisect import bisect_left, bisect_right

input = sys.stdin.readline
sys.setrecursionlimit(300000)

# --- Python Stack Overflow Bypass (The Ultimate DFS Trick) ---
from types import GeneratorType
def bootstrap(f):
    stack = []
    def wrappedfunc(*args, **kwargs):
        if stack:
            return f(*args, **kwargs)
        to = f(*args, **kwargs)
        while True:
            if type(to) is GeneratorType:
                stack.append(to)
                to = next(to)
            else:
                stack.pop()
                if not stack:
                    return to
                to = stack[-1].send(to)
    return wrappedfunc

# --- Fast I/O Convenience Closures ---
def nxt(): return input().strip()
def mapi(d=0): return map(int, input().split() if not d else [int(x) - d for x in input().split()])
def listi(d=0): return list(mapi(d))

MOD = 998244353  # Change to 1000000007 if needed
INF = float('inf')

# ==========================================
#             SOLVE FUNCTION
# ==========================================
def solve():
    # Your beautiful logic goes here
    pass

def main():
    tc = 1
    t_str = input()
    if t_str:
        tc = int(t_str)
        
    for _ in range(tc):
        solve()

if __name__ == '__main__':
    main()