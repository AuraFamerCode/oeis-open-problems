/* catalan3.c -- OEIS A259667: is C_n mod 6 tested at n = 2^k - 1.
 *
 * Conjectures in formal-conjectures/FormalConjectures/OEIS/259667.lean:
 *   conj 1:  a(2^k-1) = 1  <=>  k in {0,1,5}
 *   conj 2:  a(2^k-1) = 5  <=>  k in {2,8}
 * where a(n) = C_n mod 6 and C_n is the n-th Catalan number.
 *
 * Reduction (Deutsch-Sagan):  v_p(C_n) = c_p(n) - v_p(n+1), where c_p(n) is the
 * number of carries in n+n written in base p.  For n = 2^k - 1 we have
 * n+1 = 2^k and v_3(2^k) = 0, so v_3(C_{2^k-1}) = c_3(2^k-1).  A carry when
 * doubling a base-3 digit d forces or needs d = 2, hence
 *
 *     v_3(C_{2^k-1}) = 0   <=>   every base-3 digit of 2^k - 1 is 0 or 1.
 *
 * Also C_{2^k-1} is odd, so a(2^k-1) is 1, 3 or 5: it is 3 iff a digit 2
 * occurs, and otherwise 1 or 5 according to C mod 3.  So the two conjectures
 * together say exactly: the base-3 expansion of 2^k - 1 uses only {0,1} only
 * for k = 0, 1, 2, 5, 8.
 *
 * This program keeps the base-3 digits of 2^k - 1 in a byte array and doubles
 * the number (x -> 2x+1) once per k, so it tests every k <= K with no gaps.
 *
 * Build: gcc -O3 -o catalan3 catalan3.c
 * Run:   ./catalan3 300000
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(int argc, char **argv)
{
    long K = (argc > 1) ? atol(argv[1]) : 100000;
    long cap = (long)(0.64 * K) + 64;
    uint8_t *d = calloc((size_t)cap, 1);          /* little-endian base-3 digits */
    long len = 1;
    if (!d) return 1;

    printf("# k <= %ld with every base-3 digit of 2^k-1 in {0,1}\n", K);
    for (long k = 0; k <= K; k++) {
        int clean = 1;
        for (long i = 0; i < len; i++) if (d[i] > 1) { clean = 0; break; }
        if (clean) printf("%ld\n", k);

        if (k == K) break;
        /* x -> 2x + 1 */
        int carry = 0;
        for (long i = 0; i < len; i++) {
            int v = 2 * d[i] + carry;
            d[i] = (uint8_t)(v % 3);
            carry = v / 3;
        }
        while (carry) {
            if (len >= cap) { fprintf(stderr, "capacity exceeded\n"); return 1; }
            d[len++] = (uint8_t)(carry % 3);
            carry /= 3;
        }
        long i = 0;
        for (;;) {
            if (i >= len) { if (len >= cap) return 1; d[len++] = 0; }
            d[i]++;
            if (d[i] < 3) break;
            d[i] = 0;
            i++;
        }
    }
    return 0;
}
