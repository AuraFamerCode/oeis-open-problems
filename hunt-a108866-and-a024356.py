import numpy as np, gmpy2
from math import gcd
# T8: OEIS A108866 (Amiram Eldar / Thomas Ordowski).  Conjecture: for n > 3,
# n^2 | numerator( -2/n + sum_{k=1..n} 2^k/k )  IFF  n is prime.
N=6000
s=np.ones(N+1,bool); s[:2]=False
for i in range(2,int(N**0.5)+1):
    if s[i]: s[i*i::i]=False
p,q=0,1                    # running sum p/q
bad=[]
for n in range(1,N+1):
    p=p*n+(1<<n)*q; q=q*n
    g=gcd(p,q); p//=g; q//=g
    if n>3:
        num=p*n-2*q; den=q*n
        g2=gcd(num,den); num//=g2
        hits=(num%(n*n)==0)
        if hits != bool(s[n]): bad.append((n,int(s[n]),hits))
print("T8 [A108866] n <= %d contradicting 'n^2 | num(...) iff n prime' : %s" % (N,bad[:10]))
print("    count:", len(bad))
# T5 extension: A024356 zeros for n <= 150
def det_bareiss(M):
    m=len(M)
    if m==0: return 1
    A=[r[:] for r in M]; sg=1; prev=1
    for k in range(m-1):
        if A[k][k]==0:
            for i in range(k+1,m):
                if A[i][k]!=0: A[k],A[i]=A[i],A[k]; sg=-sg; break
            else: return 0
        for i in range(k+1,m):
            for j in range(k+1,m):
                A[i][j]=(A[i][j]*A[k][k]-A[i][k]*A[k][j])//prev
        prev=A[k][k]
        for i in range(k+1,m): A[i][k]=0
    return sg*A[m-1][m-1]
L=2000
sp=np.ones(L,bool); sp[:2]=False
for i in range(2,int(L**0.5)+1):
    if sp[i]: sp[i*i::i]=False
pr=np.flatnonzero(sp)
zeros=[n for n in range(4,151) if det_bareiss([[int(pr[i+j]) for j in range(n)] for i in range(n)])==0]
print("T5 [A024356] zeros for 4 <= n <= 150 :", zeros)
