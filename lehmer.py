# Independent prime-counting (Lehmer) - uses primes only up to 2*10^6,
# so it shares nothing with the sieve-to-1.6e9 used by grind.c/grind2.c
from math import isqrt
LIM = 2000000
s = bytearray([1])*(LIM+1); s[0]=s[1]=0
i=2
while i*i<=LIM:
    if s[i]: s[i*i::i]=bytearray(len(range(i*i,LIM+1,i)))
    i+=1
primes=[i for i in range(LIM+1) if s[i]]
pi_small=[0]*(LIM+1); c=0
for i in range(LIM+1):
    c+=s[i]; pi_small[i]=c

XS, SS = 100000, 101
phi_t=[]
row=list(range(XS)); phi_t.append(row)
for k in range(1,SS):
    prev=phi_t[k-1]; p=primes[k-1]; row=[0]*XS
    for x in range(XS): row[x]=prev[x]-prev[x//p]
    phi_t.append(row)

def phi(x,a):
    if a==0: return x
    if a<SS and x<XS: return phi_t[a][x]
    return phi(x,a-1)-phi(x//primes[a-1], a-1)

def icbrt(x):
    r=int(round(x**(1/3)))
    while (r+1)**3<=x: r+=1
    while r**3>x: r-=1
    return r

def lpi(x):
    if x<LIM: return pi_small[x]
    a=lpi(isqrt(isqrt(x)))       # x^(1/4)
    b=lpi(isqrt(x))
    cc=lpi(icbrt(x))
    res=phi(x,a)+((b+a-2)*(b-a+1))//2
    for i in range(a,b):
        w=x//primes[i]
        res-=lpi(w)
        if i<cc:
            lim=lpi(isqrt(w))
            for j in range(i,lim):
                res-=lpi(w//primes[j])-j
    return res

if __name__=="__main__":
    print("validation against known pi values:")
    for x,want in [(10**6,78498),(10**7,664579),(10**8,5761455),(10**9,50847534),(10**10,455052511)]:
        got=lpi(x); print(f"   pi({x}) = {got}  expected {want}  {'ok' if got==want else 'MISMATCH'}")
    p=1579691809
    print("pi(%d) = %d" % (p, lpi(p)))
    print("is p prime? (sympy)", __import__('sympy').isprime(p))
    print("a(78493251) + p = %d + %d = %d ; 2**31 = %d ; equal: %s" % (567791839,p,567791839+p,2**31,567791839+p==2**31))
