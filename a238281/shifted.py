# Does the k-existence claim hold if the intervals are shifted by one -- i.e. if the
# pairs are the ones a(n) itself counts: (kn,(k+1)n) and ((k+1)n,(k+2)n)?
N = 6000
LIM = (N + 2) * N + 4
sieve = bytearray([1])*(LIM+1); sieve[0]=sieve[1]=0
p=2
while p*p<=LIM:
    if sieve[p]: sieve[p*p::p]=bytearray(len(sieve[p*p::p]))
    p+=1
pi=[0]*(LIM+1); c=0
for i in range(LIM+1):
    c+=sieve[i]; pi[i]=c
def isprime(v): return 2<=v<=LIM and bool(sieve[v])

unshifted=[]; shifted=[]
for n in range(2, N+1):
    f=[0]*(n+3)
    for j in range(1,n+3): f[j]=pi[j*n]-pi[(j-1)*n]
    ok_u=ok_s=False
    for k in range(1,n):
        if isprime(2*k+1):
            if f[k]==f[k+1]: ok_u=True
            if f[k+1]==f[k+2]: ok_s=True
    if not ok_u: unshifted.append(n)
    if not ok_s: shifted.append(n)
print(f"n = 2..{N}")
print("unshifted pairs ((k-1)n,kn),(kn,(k+1)n)  -- literal OEIS wording and the Lean statement")
print("   failures:", unshifted)
print("shifted pairs (kn,(k+1)n),((k+1)n,(k+2)n)  -- the pairs a(n) counts")
print("   failures:", shifted)
