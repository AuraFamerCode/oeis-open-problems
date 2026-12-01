// Prime-gap "tug of war" (OEIS A092243, Joseph L. Pe 2002/2004).
// p_0 = 2, gap(n) = p_n - p_{n-1} (n >= 1),
// a(0) = a(1) = 0,  a(n) = sum_{k=2..n} sign(gap(k) - gap(k-1)).
// This is exactly the Lean definition in FormalConjectures/OEIS/92243.lean.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned long long u64; typedef long long i64;

int main(int argc, char **argv){
  u64 NMAX = argc>1 ? strtoull(argv[1],0,10) : 100000000ULL;
  u64 SQ = (u64)sqrtl((long double)NMAX) + 2;
  char *isc = calloc(SQ+1,1);
  u64 *sp = malloc(sizeof(u64)*(SQ/2+16)); int nsp=0;
  for(u64 i=2;i<=SQ;i++){ if(!isc[i]){ sp[nsp++]=i; for(u64 j=i*i;j<=SQ;j+=i) isc[j]=1; } }

  // OEIS A092243 first 105 terms (offset 1: a(1)=0), used as a self-check.
  static const int want[105] = {0,1,1,2,1,2,1,2,3,2,3,2,1,2,3,3,2,3,2,1,2,1,2,3,2,1,2,1,2,3,
    2,3,2,3,2,3,3,2,3,3,2,3,2,3,2,3,3,2,1,2,3,2,3,2,2,2,1,2,1,0,1,2,1,0,1,2,1,2,1,2,3,4,3,3,2,3,4,3,4,
    5,4,5,4,5,4,5,6,5,4,5,6,5,4,5,4,5,6,5,6,5,6,5,5,4,5};
  int ok=1, mismatch=-1;

  const u64 SEG = 1u<<22;
  char *seg = malloc(SEG+64);
  u64 n=1, pprev=2, pcur=2, gap_prev=1;     // after reading prime 2 (index 0)
  i64 a=0, amin=0, amax=0; u64 nmin=0, nmax=0;
  u64 ninc=0, ndec=0, neq=0, first_pos_after=0, count_pos_after=0, nlast_neg=0;
  for(u64 lo=3; lo<=NMAX; lo+=SEG){
    u64 hi = lo+SEG-1; if(hi>NMAX) hi=NMAX;
    memset(seg,1,hi-lo+1);
    for(int i=0;i<nsp;i++){
      u64 q=sp[i]; if(q*q>hi) break;
      u64 s=(lo+q-1)/q*q; if(s<q*q) s=q*q;
      for(u64 j=s;j<=hi;j+=q) seg[j-lo]=0;
    }
    for(u64 v=lo; v<=hi; v++){
      if(!seg[v-lo]) continue;
      u64 gap = v - pprev;                 // gap(n)
      i64 st = (gap>gap_prev) - (gap<gap_prev);
      a += st;                              // a(n)
      if(st>0) ninc++; else if(st<0) ndec++; else neq++;
      if(n>=1 && n<=105 && a!=(i64)want[n-1]){ if(ok){ok=0;mismatch=(int)n;} }
      if(a<amin){amin=a;nmin=n;} if(a>amax){amax=a;nmax=n;}
      if(n>250000 && a>0){ if(!first_pos_after) first_pos_after=n; count_pos_after++; }
      if(a<0) nlast_neg=n;
      static const u64 marks[9]={100000,1000000,10000000,100000000,1000000000ULL,10000000000ULL,0,0,0};
      static int mi=0;
      while(mi<9 && marks[mi] && n>=marks[mi]){
        printf("[milestone] n=%llu : a=%lld  running min=%lld (at %llu)  running max=%lld (at %llu)\n",
               marks[mi],a,amin,nmin,amax,nmax); mi++; }
      gap_prev=gap; pprev=v; n++;
    }
  }
  printf("primes sieved to %llu ; last index n = %llu ; last prime = %llu\n",NMAX,n-1,pprev);
  printf("first 105 terms match OEIS A092243: %s%s\n", ok?"YES":"NO",
         ok?"":" (first mismatch at n=...)"); if(!ok) printf("  mismatch index: %d\n",mismatch);
  printf("a(n) at last index      : %lld\n",a);
  printf("min a(n) = %lld at n = %llu\n",amin,nmin);
  printf("max a(n) = %lld at n = %llu\n",amax,nmax);
  printf("increases %llu  decreases %llu  ties %llu  (inc-dec = %lld)\n",ninc,ndec,neq,(i64)(ninc-ndec));
  printf("first n > 250000 with a(n) > 0 : %llu\n",first_pos_after);
  if(n>250001) printf("count of n > 250000 with a(n) > 0 : %llu of %llu\n",count_pos_after,n-1-250000);
  printf("last n with a(n) < 0    : %llu\n",nlast_neg);
  return 0;
}
