// Base-2 Wieferich primes (p^2 | 2^(p-1)-1) for p < N ; then p^3 case handled separately.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned long long u64;
typedef unsigned __int128 u128;

static u64 mulmod(u64 a, u64 b, u64 m){ return (u64)((u128)a*b % m); }
static u64 powmod(u64 b, u64 e, u64 m){ u64 r=1%m; b%=m; while(e){ if(e&1) r=mulmod(r,b,m); b=mulmod(b,b,m); e>>=1;} return r; }

int main(int argc,char**argv){
  u64 N = argc>1? strtoull(argv[1],0,10) : 1000000000ULL;
  u64 SQ = (u64)sqrtl((long double)N)+2;
  char *isc=calloc(SQ+1,1); u64 *sp=malloc(sizeof(u64)*(SQ/2+16)); int nsp=0;
  for(u64 i=2;i<=SQ;i++){ if(!isc[i]){ sp[nsp++]=i; for(u64 j=i*i;j<=SQ;j+=i) isc[j]=1; } }
  const u64 SEG=1u<<20;              // odd numbers per segment
  unsigned char *seg=malloc(SEG);
  u64 nprimes=0, nhits=0, lastp=0;
  for(u64 lo=3; lo<=N; lo+=2*SEG){
    u64 hi = lo+2*SEG-2; if(hi>N) hi=N;
    u64 cnt=(hi-lo)/2+1;
    memset(seg,1,cnt);
    for(int i=1;i<nsp;i++){                       // skip 2
      u64 q=sp[i]; if(q*q>hi) break;
      u64 s=(lo+q-1)/q*q; if(s%2==0) s+=q;        // first odd multiple of q >= lo
      if(s<q*q) s = (q*q%2)? q*q : q*q+q;
      for(u64 j=s;j<=hi;j+=2*q) seg[(j-lo)/2]=0;
    }
    for(u64 j=0;j<cnt;j++){
      if(!seg[j]) continue;
      u64 p=lo+2*j; if(p<3) continue;
      nprimes++; lastp=p;
      u64 m=p*p;
      if(powmod(2,p-1,m)==1){ nhits++; printf("WEFERICH p^2 | 2^(p-1)-1 : p = %llu\n",p); }
    }
  }
  printf("searched primes p < %llu : %llu primes, %llu Wieferich hits (last prime %llu)\n",N,nprimes,nhits,lastp);
  return 0;
}
