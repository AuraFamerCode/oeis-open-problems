// INDEPENDENT recomputation of OEIS A114216 with a different sieve:
// one flat bit-array over odd numbers (no segments, no squarefree start tricks),
// plus a prime-counting mode to validate against known pi(x) values.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned long long u64;
static unsigned char *s;   // bit j <-> odd number 2j+1
static u64 NB;
static inline void clr(u64 j){ s[j>>3] &= (unsigned char)~(1u<<(j&7)); }
static inline int  tst(u64 j){ return (s[j>>3]>>(j&7))&1u; }

static void sieveTo(u64 X){
  NB = X/2+2;
  s = malloc((NB>>3)+2);
  memset(s,0xFF,(NB>>3)+2);
  clr(0);                                   // 1 is not prime
  for(u64 q=3; q*q<=X; q+=2)
    if(tst(q>>1))
      for(u64 m=q*q; m<=X; m+=2*q) clr(m>>1);
}
static u64 countPrimes(u64 X){ u64 c=0; for(u64 j=1;2*j+1<=X;j++) if(tst(j)) c++; return c+1; } // +1 for 2

int main(int argc,char**argv){
  if(argc>2 && argv[1][0]=='p'){        // print count of primes <= X
    u64 X=strtoull(argv[2],0,10); sieveTo(X);
    printf("pi(%llu) = %llu\n",X,countPrimes(X)); return 0;
  }
  u64 X = argc>1? strtoull(argv[1],0,10) : 1600000000ULL;
  sieveTo(X);
  u64 a=1, n=1, ones[64]; int nOnes=0;    // a(0)=0, a(1)=oddpart(0+2)=1
  ones[nOnes++]=1;
  if(n<10001) ;                            // first-term dump below
  FILE *f=fopen("a114216_terms.txt","w");
  fprintf(f,"0 0\n1 %llu\n",a);
  u64 lastprime=2;
  for(u64 j=1; ; j++){
    u64 p=2*j+1; if(p>X) break;
    if(!tst(j)) continue;
    lastprime=p; n++;
    u64 sum=a+p; while((sum&1)==0) sum>>=1; a=sum;
    if(n<10001) fprintf(f,"%llu %llu\n",n,a);
    if(a==1){ if(nOnes<64) ones[nOnes++]=n; }
    if(n==10000000) printf("   check a(10^7) = %llu\n",a);
    if(n==50000000) printf("   check a(5*10^7) = %llu\n",a);
    if(n==100000000) printf("   check a(10^8) = %llu\n",a);
  }
  fclose(f);
  printf("[grind2] primes <= %llu : n = %llu (last prime %llu)\n",X,n,lastprime);
  printf("[grind2] indices n with a(n)=1 :");
  for(int i=0;i<nOnes;i++) printf(" %llu",ones[i]);
  printf("\n");
  return 0;
}
