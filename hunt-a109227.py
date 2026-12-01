import numpy as np, gmpy2, sys, time
NMAX=int(sys.argv[1])
LIM=60000
s=np.ones(LIM+1,bool); s[:2]=False
for p in range(2,int(LIM**0.5)+1):
    if s[p]: s[p*p::p]=False
pr=np.flatnonzero(s)
assert len(pr)>=NMAX, len(pr)
bits=np.where(s[:LIM+1], np.uint8(49), np.uint8(48))
found=[]; t0=time.time()
for n in range(1,NMAX+1):
    pn=int(pr[n-1])
    v=gmpy2.mpz(bits[2:pn+1].tobytes().decode())   # forward: i = 2,3,...,p_n
    if gmpy2.is_prime(v):
        found.append(n)
        print("   a(%d) IS PRIME  (%d digits)  [%.0fs]" % (n,pn-1,time.time()-t0), flush=True)
print("T6 [A109227] n <= %d, prime terms at n = %s   (OEIS comment: 2 and 121)" % (NMAX, found))
