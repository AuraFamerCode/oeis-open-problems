# A238281 exactly as formalised in FormalConjectures/OEIS/238281.lean,
# validated against the OEIS data line (80 terms).
oeis80 = [0,1,2,1,2,3,3,1,5,2,4,4,8,3,7,4,4,4,2,3,7,3,10,4,12,7,7,15,7,9,8,5,8,9,11,8,8,10,
          8,4,10,10,10,11,7,10,8,11,8,8,9,9,8,11,7,8,13,10,8,14,13,4,14,8,11,12,14,12,8,10,16,12,
          16,12,14,19,11,14,8,9]

N=int(__import__('sys').argv[1]) if len(__import__('sys').argv)>1 else 2000
LIM = (N + 2) * N + 8          # pi is needed up to (n+2)*n
sieve = bytearray([1])*(LIM+1); sieve[0]=sieve[1]=0
p=2
while p*p<=LIM:
    if sieve[p]: sieve[p*p::p]=bytearray(len(sieve[p*p::p]))
    p+=1
pi=[0]*(LIM+1); c=0
for i in range(LIM+1):
    c+=sieve[i]; pi[i]=c
def isprime(v): return 2<=v<=LIM and bool(sieve[v])

def dvals(n):
    """f(j) = pi(j*n) - pi((j-1)*n) for j = 1..n+2, and f(0) = 0."""
    f=[0]*(n+3)
    for j in range(1,n+3):
        f[j]=pi[j*n]-pi[(j-1)*n]
    return f

def a(n):
    f=dvals(n)
    return sum(1 for k in range(1,n) if f[k+1]==f[k+2])   # the pairs a(n) counts

got=[a(n) for n in range(1,81)]
print("a(1..80) matches OEIS data:", got==oeis80)
if got!=oeis80:
    for i,(x,y) in enumerate(zip(got,oeis80),1):
        if x!=y: print("  mismatch n=",i,x,y)
print("a(1..15):", got[:15])

bad1=[]; bad2=[]
for n in range(2,N+1):
    f=dvals(n)
    if not any(f[k+1]==f[k+2] for k in range(1,n)): bad1.append(n)
    ok=False
    for k in range(1,n):
        if isprime(2*k+1) and f[k]==f[k+1]: ok=True; break
    if not ok: bad2.append(n)
print(f"n = 2..{N}")
print("conj_1 (a(n)>0) failures:", bad1)
print("conj_2 (half-open, 2k+1 prime) failures:", bad2)
