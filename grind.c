// Three falsification attempts from Open OEIS formalizations.  ./grind A|B|C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned long long u64; typedef unsigned int u32;

// ---------- A: OEIS A114216  "is a(33900) the last term equal to 1?"
// a(0)=0 ; a(n) = odd part of (a(n-1) + p_n),  p_n = n-th prime, 1-indexed.
static int modA(u64 NMAX){
  u64 SQ=(u64)sqrtl((long double)NMAX)+2;
  char *isc=calloc(SQ+1,1); u64 *sp=malloc(sizeof(u64)*(SQ/2+16)); int nsp=0;
  for(u64 i=2;i<=SQ;i++){ if(!isc[i]){ sp[nsp++]=i; for(u64 j=i*i;j<=SQ;j+=i) isc[j]=1; } }
  const u64 SEG=1u<<22;
  char *seg=malloc(SEG);
  u64 a=0, maxa=0, lastone=0, cntone_after=0, cntone_all=0;
  int overflow=0;
  // p_1 = 2 is consumed before the segmented loop: a(1) = oddpart(0+2) = 1
  u64 n=1; a=1; lastone=1; cntone_all=1; maxa=1; u64 prev_a_printed=0;
  for(u64 lo=3; lo<=NMAX && !overflow; lo+=2*SEG){
    u64 hi=lo+2*SEG-2; if(hi>NMAX) hi=NMAX;
    u64 cnt=(hi-lo)/2+1;
    memset(seg,1,cnt);
    for(int i=1;i<nsp;i++){ u64 q=sp[i]; if(q*q>hi) break;
      u64 s=(lo+q-1)/q*q; if((s&1)==0) s+=q;
      if(s<q*q){ s=(q*q)&1 ? q*q : q*q+q; }
      for(u64 j=s;j<=hi;j+=2*q) seg[(j-lo)/2]=0; }
    // prime 2 is handled explicitly before this loop: n counts primes consumed
    for(u64 j=0;j<cnt;j++){
      if(!seg[j]) continue;
      u64 p=lo+2*j;
      // consume p: n-th prime with index n+1 (1-indexed n = n+1)
      n++;                                   // this is p_n
      prev_a_printed=a;
      u64 sum=a+p;
      if(sum< a) { overflow=1; break; }       // wrap check
      u64 k=0; while((sum&1)==0 && sum) { sum>>=1; k++; }
      a=sum;
      if(a>maxa) maxa=a;
      if(a==1){ cntone_all++; lastone=n; if(n>33900) cntone_after++;
        printf("   a(%llu) = 1 : p_n = %llu, a(n-1) = %llu, sum = a(n-1)+p_n, 2-adic valuation ok\n", n, p, prev_a_printed); }
    }
  }
  printf("[A114216] tested n = 1..%llu\n", n);
  printf("   max a(n) = %llu ; last n with a(n)=1 : %llu ; count a(n)=1 : %llu ; of those n>33900 : %llu\n",
         maxa,lastone,cntone_all,cntone_after);
  printf("   overflow flag: %d\n",overflow);
  return 0;
}

// ---------- B: OEIS A108569 "except the first, all k with phi(k)=phi(k+phi(k)) are even"
static int modB(u64 N){
  u64 M=2*N+2;
  u32 *phi=malloc((M+2)*sizeof(u32));
  if(!phi){ printf("[B] alloc failed\n"); return 1; }
  for(u64 i=1;i<=M;i++) phi[i]=(u32)i;
  u64 SQ=(u64)sqrtl((long double)M)+2;
  for(u64 p=2;p<=SQ;p++){                 // all primes p <= sqrt(M)
    // primality of p by trial division over the small table
    int isp=1; for(u64 d=2;d*d<=p;d++) if(p%d==0){isp=0;break;}
    if(!isp) continue;
    for(u64 m=p;m<=M;m+=p) phi[m] -= phi[m]/p;
  }
  for(u64 m=2;m<=M;m++) if(phi[m]==m) phi[m]=m-1;   // m prime
  phi[1]=1;
  u64 odd_solutions=0;
  for(u64 k=3;k<=N;k+=2){
    u64 ph=phi[k]; if(ph==0) continue;
    u64 m=k+ph;
    if(m<=M && phi[m]==ph){ odd_solutions++; printf("[B] ODD solution k = %llu (phi=%llu, k+phi(k)=%llu)\n",k,ph,m); }
  }
  printf("[B] odd k in [3,%llu] with phi(k)=phi(k+phi(k)): %llu\n",N,odd_solutions);
  free(phi); return 0;
}

// ---------- C: OEIS A108864 "is 1155 the last odd number whose perfect deficiency is <= 10?"
static int cmpull(const void*x,const void*y){ u64 a=*(const u64*)x,b=*(const u64*)y; return a<b?-1:(a>b); }
static int modC(u64 N){
  u64 found=0, lastodd=0;
  for(u64 n=1;n<=N;n+=2){
    u64 divs[64]; int nd=0; divs[nd++]=1;
    for(u64 d=3;d*d<=n;d+=2) if(n%d==0){ divs[nd++]=d; if(d!=n/d) divs[nd++]=n/d; if(nd>60) break; }
    if(n>1) divs[nd++]=n;
    qsort(divs,nd,sizeof(u64),cmpull);
    u64 m=n;
    for(int i=0;i<nd;i++) if(divs[i]<=m) m-=divs[i];
    if(m<=10){ found++; lastodd=n;
      if(n>1155) printf("[C] odd n = %llu has perfect deficiency %llu (<=10)\n",n,m); }
  }
  printf("[C] odd n <= %llu with perfect deficiency <= 10 : %llu ; largest such odd n = %llu\n",N,found,lastodd);
  return 0;
}

int main(int argc,char**argv){
  char which = argc>1?argv[1][0]:'A';
  u64 N = argc>2?strtoull(argv[2],0,10):0;
  if(which=='A') return modA(N?N:180000000ULL);
  if(which=='B') return modB(N?N:20000000ULL);
  if(which=='C') return modC(N?N:10000000ULL);
  return 1;
}
