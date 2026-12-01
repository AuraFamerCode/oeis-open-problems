# Two more OEIS targets: A024356 (only zero of a prime Hankel determinant) and
# A109905 (vanishing of the greatest prime k(n-k)+1).  Python 3, numpy + gmpy2.
import numpy as np, gmpy2

def det_bareiss(M):                      # exact fraction-free determinant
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

zeros=[n for n in range(4,151)
       if det_bareiss([[int(pr[i+j]) for j in range(n)] for i in range(n)])==0]
print("A024356 zeros for 4 <= n <= 150 :", zeros, " (conjecture: only 4)")

zeros=[]
for n in range(1,200001):
    hit=None
    for k in range(n//2,0,-1):
        v=k*(n-k)+1
        if v>1 and gmpy2.is_prime(v): hit=v; break
    if hit is None: zeros.append(n)
print("A109905 n <= 200000 with a(n) = 0 :", zeros, " (conjecture: 1, 6, 30, 54)")
