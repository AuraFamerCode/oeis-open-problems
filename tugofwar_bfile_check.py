# External validation: compare our walk against 10 exact (n, a(n)) pairs read
# directly from the OEIS b-file https://oeis.org/A092243/a092243_1.txt (n=1..965562)
import numpy as np, sympy
pairs = [(271117,40),(271300,34),(272000,30),(273000,59),(274000,63),
         (274500,42),(275000,37),(276000,38),(277000,27),(277115,34)]
pr = np.fromiter(sympy.primerange(2, 4000000), dtype=np.int64)
g  = np.diff(pr)
walk = np.cumsum(np.sign(np.diff(g)));  n0 = 2
def a(n): return int(walk[n-2])
ok = all(a(n)==v for n,v in pairs)
for n,v in pairs: print(f"  a({n}) = {a(n):5d}   OEIS: {v:5d}   {'ok' if a(n)==v else 'MISMATCH'}")
print("all 10 b-file values reproduced:", ok)
print("a(261100..261160) =", [a(n) for n in range(261145,261156)])
