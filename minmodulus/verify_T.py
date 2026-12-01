"""Independent re-derivation of T(n) = least N with a valid n-set, in Python.

Translation invariance and subset inheritance are used exactly as in minmod.c,
but the code path is separate (Python sets/recursion, criterion recomputed from
scratch with itertools).  Exhaustive: every N below the conjectured value and
every candidate set is considered.
"""
from itertools import combinations, combinations_with_replacement
from math import log2, floor

def valid(A, N):
    n = len(A)
    for t in range(1, n + 1):
        cnt = {}
        for P in combinations_with_replacement(A, t):
            s = sum(P) % N
            cnt[s] = cnt.get(s, 0) + 1
        for Q in combinations(A, t):
            if cnt.get(sum(Q) % N, 0) != 1:
                return False
    return None if n == 0 else True

def exists_valid(n, N):
    """is there a valid n-set mod N ?  WLOG 0 in A."""
    if n > N:
        return None
    for rest in combinations(range(1, N), n - 1):
        A = (0,) + rest
        if valid(list(A), N):
            return A
    return None

def minmod(n):
    return 2**n - 2**floor(log2(n))

print("n   T(n) computed          conjecture 2^n-2^floor(log2 n)")
for n in range(2, 7):
    bound = minmod(n)
    T = None
    for N in range(n, bound + 1):
        w = exists_valid(n, N)
        if w:
            T = (N, w)
            break
    print(f"{n}   {T}   {bound}   {'ok' if T and T[0]==bound else 'MISMATCH'}")
