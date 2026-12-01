# Third code path: NO sieve at all. Prime counts by trial division, on the fly.
from math import isqrt
def isprime(v):
    if v < 2: return False
    if v % 2 == 0: return v == 2
    d = 3
    while d*d <= v:
        if v % d == 0: return False
        d += 2
    return True
def pi(x):
    return sum(1 for v in range(2, x+1) if isprime(v))
print("pi(196) =", pi(196), "(expect 45)")
def table(n):
    return [pi(j*n) - pi((j-1)*n) for j in range(1, n+2)]
for n in (14, 286):
    f = {j: pi(j*n) - pi((j-1)*n) for j in range(1, n+2)}
    eq = [k for k in range(1, n) if f[k] == f[k+1]]
    good = [k for k in eq if isprime(2*k+1)]
    print(f"n = {n}: equalities at k = {eq}; 2k+1 = {[2*k+1 for k in eq]}; "
          f"qualifying k = {good}")
    if n == 14:
        print("  f(1..15) =", [f[j] for j in range(1, 16)])
