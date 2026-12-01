# Independent re-derivation of A092243 (different algorithm: sympy's prime generator,
# list-based gaps, numpy cumsum) - shares no code with tugofwar.c
import numpy as np, sympy, sys
NM = int(sys.argv[1]) if len(sys.argv)>1 else 3800000   # primes below NM
pr = np.fromiter(sympy.primerange(2, NM), dtype=np.int64)
g  = np.diff(pr)                       # g[i] = gap(i+1) = p_{i+1} - p_i
walk = np.cumsum(np.sign(np.diff(g)))  # walk[j] = a(n) with n = j+2
n = np.arange(2, 2+len(walk))
print("primes used:", len(pr), " indices n = 2 ..", n[-1])
for m in (10**5, 10**6):
    if m <= n[-1]:
        print(f"  a({m}) = {walk[n==m][0]}   [C program: see milestone line]")
sel = n > 250000
print("  first n>250000 with a(n)>0 :", int(n[sel][np.argmax(walk[sel]>0)]))
print("  a(261150) =", int(walk[n==261150][0]))
print("  min over range:", int(walk.min()), "at n =", int(n[walk.argmin()]))
print("  max over range:", int(walk.max()), "at n =", int(n[walk.argmax()]))
print("  count n>250000 with a(n)>0:", int((walk[sel]>0).sum()), "of", int(sel.sum()))
