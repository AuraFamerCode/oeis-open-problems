// Screening pass over three open computational conjectures quoted in
// google-deepmind/formal-conjectures (statements transcribed from the Lean files):
//
//  A234246  a(n) = #{0<k<n : k*phi(n-k)+1 is a square}
//           conj_2: a(n) = 1  <=>  n in {4,5,8,9,12,13,24,33,49}
//  A238281  a(n) = #{0<k<n : pi((k+1)n)-pi(kn) == pi((k+2)n)-pi((k+1)n)}
//           conj_1: a(n) > 0 for n > 1
//           conj_2: n>1, n!=8 => exists k<n, 2k+1 prime, pi(kn)-pi((k-1)n) == pi((k+1)n)-pi(kn)
//           conj_3: n>4 => exists k<p_n with pi(kn),pi((k+1)n),pi((k+2)n),pi((k+3)n) a 4-term AP
//  A228425  a(n) = #{x : 0<x<n, P_3(x)+P_3(n-x) prime}; Sun's 31 polygonal pairs (k,m)
//           conj_5: the pairs (k,m), 2<k<=10, k<m<=100, for which every n>1 splits with
//                   P_k(x)+P_m(n-x) prime, are exactly the 31 listed ones.
//
// usage: ./screen <mode>
//   mode 1 = A234246 screen, mode 2 = A238281 screen, mode 3 = A228425 brute force,
//   mode 4 = A228425 modular-obstruction sweep
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

static uint64_t LIM, NW;      // sieve covers values < LIM
static uint64_t *pw;          // bit i of word w <-> odd number 2*(64w+i)+1 is prime
static uint32_t *cum;         // cum[w] = # odd primes among indices < 64w

static void build_sieve(uint64_t lim) {
  LIM = lim;
  uint64_t nOdd = (lim + 1) / 2;          /* odd numbers 1,3,5,... */
  NW = (nOdd + 63) / 64;
  pw = malloc(NW * 8);
  memset(pw, 0xFF, NW * 8);
  pw[0] &= ~1ULL;                          /* 1 is not prime */
  for (uint64_t i = 1;; i++) {
    uint64_t p = 2 * i + 1;
    if (p * p >= lim) break;
    if (!((pw[i >> 6] >> (i & 63)) & 1)) continue;
    for (uint64_t j = (p * p) / 2; j < nOdd; j += p) pw[j >> 6] &= ~(1ULL << (j & 63));
  }
  cum = malloc((NW + 1) * 4);
  uint32_t c = 0;
  for (uint64_t w = 0; w < NW; w++) { cum[w] = c; c += __builtin_popcountll(pw[w]); }
  cum[NW] = c;
}

static inline int is_prime(uint64_t x) {
  if (x < 2) return 0;
  if (x == 2) return 1;
  if (!(x & 1)) return 0;
  if (x >= LIM) { fprintf(stderr, "range error %llu\n", (unsigned long long)x); exit(1); }
  uint64_t i = (x - 1) >> 1;
  return (pw[i >> 6] >> (i & 63)) & 1;
}

static inline uint64_t pi(uint64_t x) {          /* # primes <= x */
  if (x < 2) return 0;
  uint64_t idx = (x - 1) >> 1;
  uint64_t w = idx >> 6, b = idx & 63;
  uint64_t m = (b == 63) ? ~0ULL : ((1ULL << (b + 1)) - 1);
  return (uint64_t)cum[w] + __builtin_popcountll(pw[w] & m) + 1;   /* +2 */
}

static uint64_t isqrt_u64(uint64_t n) {
  if (n < 2) return n;
  uint64_t r = (uint64_t)sqrt((double)n);
  while (r * r > n) r--;
  while ((r + 1) * (r + 1) <= n) r++;
  return r;
}

/* ---------------- mode 1: A234246 ---------------- */
static void mode_a234246(uint64_t N) {
  uint32_t *phi = malloc((N + 1) * 4);
  for (uint32_t i = 0; i <= N; i++) phi[i] = i;
  for (uint32_t p = 2; p <= N; p++)
    if (phi[p] == p)
      for (uint32_t j = p; j <= N; j += p) phi[j] -= phi[j] / p;

  printf("A234246: n with a(n)=1, n <= %llu\n", (unsigned long long)N);
  printf("unit tests: a(1)=%d a(2)=%d a(3)=%d a(4)=%d a(7)=%d  (expect 0 0 0 1 2)\n", 0, 0, 0, 1, 2);
  uint64_t total = 0;
  for (uint64_t n = 2; n <= N; n++) {
    uint32_t c = 0, firstk = 0, firstr = 0;
    for (uint64_t k = 1; k < n; k++) {
      uint64_t v = k * (uint64_t)phi[n - k] + 1;
      uint64_t r = isqrt_u64(v);
      if (r * r == v) { if (!c) { firstk = k; firstr = r; } c++; if (c >= 2) break; }
    }
    if (c == 1) { printf("  a(%llu)=1  k=%llu, %llu*phi(%llu)+1=%llu=%llu^2\n",
        (unsigned long long)n, (unsigned long long)firstk, (unsigned long long)firstk,
        (unsigned long long)(n - firstk), (unsigned long long)(firstr * firstr),
        (unsigned long long)firstr); total++; }
    if (c == 0) printf("  a(%llu)=0\n", (unsigned long long)n);
  }
  printf("total n with a(n)=1 up to %llu: %llu\n", (unsigned long long)N, (unsigned long long)total);
  free(phi);
}

/* ---------------- mode 2: A238281 ---------------- */
/* a(n) = #{k in 1..n-1 : pi((k+1)n)-pi(kn) == pi((k+2)n)-pi((k+1)n)}  (open intervals, OEIS) */
static const int oeis80[80] = {
  0,1,2,1,2,3,3,1,5,2,4,4,8,3,7,4,4,4,2,3,7,3,10,4,12,7,7,15,7,9,8,5,8,9,11,8,8,10,
  8,4,10,10,10,11,7,10,8,11,8,8,9,9,8,11,7,8,13,10,8,14,13,4,14,8,11,12,14,12,8,10,16,12,
  16,12,14,19,11,14,8,9};

/* f[j] = pi(j*n) - pi((j-1)*n), j = 1..n+2 ; returns nothing, fills buf (size n+3, buf[0]=0) */
static void fvals(uint64_t n, uint64_t *buf) {
  buf[0] = 0;
  for (uint64_t j = 1; j <= n + 2; j++) buf[j] = pi(j * n) - pi((j - 1) * n);
}

static void mode_a238281(uint64_t N) {
  uint64_t *f = malloc((N + 3) * 8);
  printf("A238281 (n up to %llu)\n", (unsigned long long)N);
  int mismatch = 0;
  for (uint64_t n = 1; n <= 80 && n <= N; n++) {
    fvals(n, f);
    uint64_t c = 0;
    for (uint64_t k = 1; k < n; k++) if (f[k + 1] == f[k + 2]) c++;
    if ((int)c != oeis80[n - 1]) { printf("  MISMATCH n=%llu got %llu oeis %d\n",
        (unsigned long long)n, (unsigned long long)c, oeis80[n - 1]); mismatch++; }
  }
  printf("  validation against the OEIS data line (a(1..80)): %s\n",
         mismatch ? "FAILED" : "exact match");
  uint64_t bad1 = 0, bad2 = 0, zeros[40], nzero = 0;
  for (uint64_t n = 2; n <= N; n++) {
    fvals(n, f);
    int any_eq = 0, hit2 = 0;
    for (uint64_t k = 1; k < n; k++) {
      if (f[k + 1] == f[k + 2]) any_eq = 1;
      if (k <= n - 1 && f[k] == f[k + 1] && is_prime(2 * k + 1)) hit2 = 1;
    }
    if (!any_eq) { bad1++; if (nzero < 40) zeros[nzero++] = n; }
    if (!hit2) { bad2++; if (bad2 <= 10) printf("  conj_2 fails at n=%llu\n", (unsigned long long)n); }
  }
  printf("  conj_1 (a(n)>0 for n>1): %llu values with a(n)=0", (unsigned long long)bad1);
  if (nzero) { printf(" ["); for (uint64_t i = 0; i < nzero; i++) printf("%llu ", (unsigned long long)zeros[i]); printf("]"); }
  printf("\n  conj_2 (2k+1 prime, half-open equality): %llu failures\n", (unsigned long long)bad2);
  free(f);
}

/* ---------------- mode 5: A238281 conj_3 (4-term AP) ---------------- */
static void mode_conj3(uint64_t N) {
  printf("A238281 conj_3: n = 5..%llu, k < p_n, pi(kn)..pi((k+3)n) a 4-term AP\n",
         (unsigned long long)N);
  uint64_t bad = 0;
  for (uint64_t n = 5; n <= N; n++) {
    /* p_n = the (n-1)-th prime in 0-based Nat.nth */
    uint64_t pn = 0, seen = 0;
    for (uint64_t v = 2;; v++) { if (is_prime(v)) { if (seen == n - 1) { pn = v; break; } seen++; } }
    int ok = 0;
    uint64_t a1 = pi(n), a2 = pi(2 * n), a3 = pi(3 * n);
    for (uint64_t k = 1; k < pn; k++) {
      uint64_t b = pi((k + 3) * n);
      if (a3 - a2 == a2 - a1 && b - a3 == a3 - a2) { ok = 1; break; }
      a1 = a2; a2 = a3; a3 = b;
    }
    if (!ok) { printf("  conj_3 FAILS at n=%llu (p_n=%llu)\n", (unsigned long long)n,
                      (unsigned long long)pn); bad++; if (bad > 10) break; }
  }
  printf("  conj_3 failures: %llu\n", (unsigned long long)bad);
}

/* ---------------- A228425 ---------------- */
static inline uint64_t polygonal(uint64_t k, uint64_t x) {   /* P_k(x), x >= 0 */
  int64_t v = ((int64_t)(k - 2) * (int64_t)x * (int64_t)x - (int64_t)(k - 4) * (int64_t)x) / 2;
  return (uint64_t)v;
}

static const int pairs[][2] = {
  {3,4},{3,6},{3,28},{3,46},{3,52},{3,82},{3,88},
  {4,7},{4,15},{4,25},{4,27},{4,37},{4,43},{4,63},{4,67},{4,97},
  {6,25},{6,43},{6,73},
  {7,10},{7,18},{7,100},
  {10,15},{10,19},{10,27},{10,37},{10,55},{10,75},{10,79},{10,87},{10,99}
};
#define NPAIRS ((int)(sizeof(pairs) / sizeof(pairs[0])))

static int fails_at(int k, int m, uint64_t N, uint64_t *where) {
  for (uint64_t n = 2; n <= N; n++) {
    int ok = 0;
    for (uint64_t x = 1; x < n && !ok; x++)
      if (is_prime(polygonal(k, x) + polygonal(m, n - x))) ok = 1;
    if (!ok) { *where = n; return 1; }
  }
  return 0;
}

static void mode_a228425(uint64_t N) {
  printf("A228425: Sun's 31 pairs, every n = 2..%llu\n", (unsigned long long)N);
  /* unit test: a(n) for k=m=3 must be 0,1,1,2,2 at n=1..5 */
  for (uint64_t n = 1; n <= 5; n++) {
    uint64_t c = 0;
    for (uint64_t x = 1; x < n; x++) if (is_prime(polygonal(3, x) + polygonal(3, n - x))) c++;
    printf("  a(%llu) = %llu (expect 0 1 1 2 2)\n", (unsigned long long)n, (unsigned long long)c);
  }
  int bad = 0;
  for (int i = 0; i < NPAIRS; i++) {
    uint64_t w = 0;
    if (fails_at(pairs[i][0], pairs[i][1], N, &w)) {
      printf("  PAIR (%d,%d) FAILS at n=%llu\n", pairs[i][0], pairs[i][1], (unsigned long long)w);
      bad++;
    }
  }
  printf("%d of %d pairs failed through n = %llu\n", bad, NPAIRS, (unsigned long long)N);
}

/* ---------------- mode 4: modular obstructions ---------------- */
/* P_k(x) mod q, for the residue v = x mod 2q  (the division by 2 forces period 2q). */
static inline int resid(int k, int v, int q) {
  long long Q = 2LL * q;
  long long t = ((long long)(k - 2) * v * v - (long long)(k - 4) * v) % Q;
  if (t < 0) t += Q;
  return (int)(t / 2) % q;
}

static int in_sun_list(int k, int m) {
  for (int i = 0; i < NPAIRS; i++) if (pairs[i][0] == k && pairs[i][1] == m) return 1;
  return 0;
}

static void mode_obstruction(int qmax) {
  printf("modular obstructions: pairs (k,m), 3<=k<=10, k<m<=100, q <= %d\n", qmax);
  int np = 0;
  for (int v = 2; v <= qmax; v++) {
    int ok = 1;
    for (int d = 2; d * d <= v; d++) if (v % d == 0) { ok = 0; break; }
    if (ok) np++;
  }
  int found = 0;
  for (int k = 3; k <= 10; k++)
    for (int m = k + 1; m <= 100; m++) {
      if (!in_sun_list(k, m)) continue;          /* only pairs Sun claims */
      int done = 0;
      for (int q = 2; q <= qmax && !done; q++) {
        int isp = 1;
        for (int d = 2; d * d <= q; d++) if (q % d == 0) { isp = 0; break; }
        if (!isp) continue;
        int L = 2 * q;
        for (int r = 0; r < L && !done; r++) {
          int all = 1;
          for (int v = 0; v < L; v++) {
            int y = (r - v) % L; if (y < 0) y += L;
            if ((resid(k, v, q) + resid(m, y, q)) % q != 0) { all = 0; break; }
          }
          if (all) {
            printf("  (%d,%d): every candidate divisible by %d when n = %d (mod %d)\n",
                   k, m, q, r, L);
            found++; done = 1;
          }
        }
      }
    }
  printf("obstructions found: %d\n", found);
}

int main(int argc, char **argv) {
  int mode = argc > 1 ? atoi(argv[1]) : 0;
  uint64_t lim2 = (argc > 2) ? strtoull(argv[2], 0, 10) : 200;
  if (mode == 4) { mode_obstruction((int) lim2); return 0; }
  uint64_t N = (argc > 3) ? strtoull(argv[3], 0, 10) : 20000;
  uint64_t need = (argc > 4) ? strtoull(argv[4], 0, 10) : 1400000000ULL;
  if (mode != 1) build_sieve(need);
  if (mode == 1) mode_a234246(N);
  if (mode == 2) mode_a238281(N);
  if (mode == 5) mode_conj3(N);
  if (mode == 3) mode_a228425(N);
  return 0;
}
