/* a067720.c -- search for k with phi(k^2+1) = k * phi(k+1).
 *
 * Disproof attempt for the OEIS A067720 comment
 *
 *     "For almost all terms k, k+1 is prime; k = 8 is the only exception",
 *
 * formalised as `OeisA67720.prime_add_one_of_a` (category research open) in
 * formal-conjectures/FormalConjectures/OEIS/67720.lean:
 *
 *     A k : phi (k^2+1) = k * phi (k+1)      --  the sequence A067720
 *     Conjecture: A k -> k != 8 -> (k+1).Prime
 *
 * i.e. k = 8 is the only k in the sequence with k+1 composite.
 *
 * Method.  For every k <= K we need phi(k^2+1) exactly.  Since
 *     k^2 + 1 <= K^2 + 1,
 * every prime factor of k^2+1 is <= K once all such factors are removed, the
 * remaining cofactor is 1 or a single prime > K.  Only p = 2 and the primes
 * p = 1 mod 4 can divide k^2+1 (-1 must be a quadratic residue), and for those
 * p the two roots of -1 mod p give the residue classes of k.  So a single pass
 * over p <= K with the roots of -1 mod p factors every k^2+1 completely.
 *
 * phi(k+1) comes from the standard totient sieve.
 *
 * Build: gcc -O2 -o a067720 a067720.c -lm
 * Run:   ./a067720 100000000
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static uint8_t *composite;      /* prime sieve to K */
static uint64_t *rem;           /* cofactor of k^2+1 */
static uint64_t *phi;           /* phi(k^2+1) built up */
static uint32_t *phis;          /* phi(k+1) */

static uint64_t mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)((unsigned __int128)a * b % m);
}

static uint64_t powmod(uint64_t a, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    a %= m;
    while (e) {
        if (e & 1) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        e >>= 1;
    }
    return r;
}

int main(int argc, char **argv)
{
    long K = (argc > 1) ? atol(argv[1]) : 1000000;
    if (K < 10) K = 10;

    composite = calloc((size_t)K + 1, 1);
    rem = malloc(sizeof(uint64_t) * ((size_t)K + 1));
    phi = malloc(sizeof(uint64_t) * ((size_t)K + 1));
    phis = malloc(sizeof(uint32_t) * ((size_t)K + 2));
    if (!composite || !rem || !phi || !phis) { fprintf(stderr, "out of memory\n"); return 1; }

    /* ---- prime sieve to K (Eratosthenes) ---- */
    for (long i = 2; i * i <= K; i++)
        if (!composite[i])
            for (long j = i * i; j <= K; j += i) composite[j] = 1;

    /* ---- totient sieve for phi(k+1), k = 1..K ---- */
    for (long i = 0; i <= K + 1; i++) phis[i] = (uint32_t)i;
    for (long i = 2; i <= K + 1; i++)
        if (phis[i] == (uint32_t)i)
            for (long j = i; j <= K + 1; j += i) phis[j] -= phis[j] / i;

    /* ---- initialise k^2+1 and the accumulated cofactor ---- */
    for (long k = 1; k <= K; k++) {
        rem[k] = (uint64_t)k * (uint64_t)k + 1;
        phi[k] = 1;
    }
    /* p = 2: k odd  => k^2+1 = 2 mod 8, so v_2 = 1 and phi picks up (2-1) = 1 */
    for (long k = 1; k <= K; k += 2) rem[k] >>= 1;

    /* ---- p = 1 mod 4, roots of -1 mod p ---- */
    long nroots = 0;
    for (long p = 5; p <= K; p++) {
        if (composite[p]) continue;
        if (p % 4 != 1) continue;
        nroots++;
        /* a quadratic non-residue g; then r = g^((p-1)/4) satisfies r^2 = -1 */
        long g = 2;
        while (powmod((uint64_t)g, (uint64_t)(p - 1) / 2, (uint64_t)p) != (uint64_t)p - 1) g++;
        uint64_t r = powmod((uint64_t)g, (uint64_t)((p - 1) / 4), (uint64_t)p);
        uint64_t roots[2] = {r, (uint64_t)p - r};
        for (int t = 0; t < 2; t++) {
            uint64_t k0 = roots[t];
            if (k0 == 0) k0 = (uint64_t)p;      /* k = p, 2p, ... */
            for (uint64_t k = k0; k <= (uint64_t)K; k += (uint64_t)p) {
                if (rem[k] % (uint64_t)p) continue;
                uint64_t pk = 1;
                int e = 0;
                do { rem[k] /= (uint64_t)p; pk *= (uint64_t)p; e++; } while (rem[k] % (uint64_t)p == 0);
                phi[k] *= pk / (uint64_t)p * ((uint64_t)p - 1);   /* p^(e-1) * (p-1) */
            }
        }
    }
    fprintf(stderr, "sieved %ld primes = 1 mod 4 up to %ld\n", nroots, K);

    /* ---- finish phi(k^2+1); then test the equation ---- */
    long nsol = 0, nbad = 0, firstbad = -1;
    printf("# k  k^2+1  phi(k^2+1)  k*phi(k+1)  k+1 prime?\n");
    for (long k = 1; k <= K; k++) {
        uint64_t v = phi[k];
        if (rem[k] > 1) v *= rem[k] - 1;
        uint64_t rhs = (uint64_t)k * (uint64_t)phis[k + 1];
        if (v == rhs) {
            nsol++;
            int isp = (k + 1 >= 2) && !composite[k + 1];
            printf("%ld %llu %llu %llu %s\n", k,
                   (unsigned long long)((uint64_t)k * (uint64_t)k + 1),
                   (unsigned long long)v, (unsigned long long)rhs,
                   isp ? "prime" : "COMPOSITE");
            if (!isp) {
                nbad++;
                if (firstbad < 0) firstbad = k;
            }
        }
    }
    fprintf(stderr, "\nsolutions k <= %ld : %ld   (of which k+1 composite: %ld)\n", K, nsol, nbad);
    if (firstbad >= 0) fprintf(stderr, "EIGHT IS NOT UNIQUE: first bad k = %ld\n", firstbad);
    return 0;
}
