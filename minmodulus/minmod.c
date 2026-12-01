/* minmod.c -- least modulus admitting a "valid" set of n residues.
 *
 * Tests Conjecture 1 of J. A. R. Fonollosa, "Minimum modulus for the unique
 * multiset-sum problem", arXiv:2607.08366 (2026), as formalised in
 * formal-conjectures/FormalConjectures/Arxiv/2607.08366/MinModulus.lean:
 *
 *     minModulus n = 2^n - 2^(floor(log2 n))
 *     Conjecture: for n >= 2 and 0 < N < minModulus n, no set A of n residues
 *                 mod N is valid.
 *
 * A is VALID mod N when the all-ones multiset is the only multiset of size |A|
 * drawn from A whose sum matches sum(A).
 *
 * ---------------------------------------------------------------------------
 * Reduction used (proved in the note; checked against the raw definition,
 * which quantifies over all of ZMod N -> Nat, by verify_raw.py):
 *
 *   A (|A| = n, distinct residues) is valid mod N  iff
 *     for every t in [1..n] and every t-subset Q of A,
 *       the number of t-multisets P over A with sum(P) = sum(Q) mod N is 1.
 *
 * (=>) given m with |m| = n and sum m_a*a = sum A: x_a = m_a - 1 satisfies
 *      x_a >= -1 and sum x_a = 0; the positive part of x is a t-multiset P,
 *      the negative part is a t-subset Q, and they have equal sums.
 * (<=) given P, Q with |P| = |Q| = t, P != Q, equal sums: m_a = 1 + mult_P(a)
 *      - [a in Q] has |m| = n and is not the all-ones multiset.
 *
 * Two structural facts make the DFS below sound and fast:
 *   (i)  validity is translation invariant, so WLOG 0 is in A;
 *   (ii) validity is inherited by subsets: the constraints for a k-subset are
 *        the t <= k constraints, all of which the superset already satisfies.
 * So a partial set is extended only if it is already valid as a set of its own
 * size.  This prunes brutally: a random k-set in Z/N rarely survives.
 *
 * Build: gcc -O2 -o minmod minmod.c
 * Run:   ./minmod scan 1016            -> "N  M(N)  witness" for N = 2..1016
 *        ./minmod mtest N a1 a2 ... ak
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 20
#define MAXRES 200000

static int N;
static int A[MAXN];
static int best;
static int bestset[MAXN];
static int depthcap = MAXN;

static int hist[MAXRES];
static int hstamp[MAXRES];
static int curstamp;

/* cheap-and-strong-first order of the per-t conditions */
static const int torder[] = {3, 4, 2, 5, 1, 6, 7, 8, 9, 10, 11, 12, 13, 14,
                             15, 16, 17, 18, 19, 20};

static void enum_multi(int t, int pos, int start, int k, int s)
{
    if (pos == t) {
        if (hstamp[s] != curstamp) { hstamp[s] = curstamp; hist[s] = 0; }
        hist[s]++;
        return;
    }
    for (int i = start; i < k; i++) {
        int ns = s + A[i];
        if (ns >= N) ns -= N;
        enum_multi(t, pos + 1, i, k, ns);
    }
}

static int enum_sub(int t, int pos, int start, int k, int s)
{
    if (pos == t) return !(hstamp[s] == curstamp && hist[s] == 1);
    for (int i = start; i < k; i++) {
        int ns = s + A[i];
        if (ns >= N) ns -= N;
        if (enum_sub(t, pos + 1, i + 1, k, ns)) return 1;
    }
    return 0;
}

/* is A[0..k-1] a valid k-set mod N ? */
static int ok(int k)
{
    for (unsigned q = 0; q < sizeof torder / sizeof *torder; q++) {
        int t = torder[q];
        if (t > k) continue;
        curstamp++;
        enum_multi(t, 0, 0, k, 0);
        if (enum_sub(t, 0, 0, k, 0)) return 0;
    }
    return 1;
}

static void dfs(int k)
{
    if (k > best) {
        best = k;
        memcpy(bestset, A, sizeof(int) * k);
    }
    if (k >= depthcap || k >= MAXN) return;
    for (int c = A[k - 1] + 1; c < N; c++) {
        A[k] = c;
        if (ok(k + 1)) dfs(k + 1);
    }
}

int main(int argc, char **argv)
{
    if (argc >= 2 && strcmp(argv[1], "mtest") == 0) {
        if (argc < 4) { fprintf(stderr, "usage: minmod mtest N a1 a2 ...\n"); return 1; }
        N = atoi(argv[2]);
        int k = 0;
        for (int i = 3; i < argc && k < MAXN; i++) A[k++] = ((atoi(argv[i]) % N) + N) % N;
        for (int i = 1; i < k; i++) { int v = A[i], j = i - 1;
            while (j >= 0 && A[j] > v) { A[j + 1] = A[j]; j--; } A[j + 1] = v; }
        for (int i = 0; i + 1 < k; i++)
            if (A[i] == A[i + 1]) { printf("NOT A SET (repeat)\n"); return 0; }
        printf("%s\n", ok(k) ? "VALID" : "INVALID");
        return 0;
    }

    int nmax = (argc >= 3) ? atoi(argv[2]) : 300;
    if (nmax > MAXRES) nmax = MAXRES;
    int nlo = 2;
    if (argc >= 4) depthcap = atoi(argv[3]);        /* stop descending past this */
    if (argc >= 5) nlo = atoi(argv[4]);

    int T[MAXN + 1];
    for (int i = 0; i <= MAXN; i++) T[i] = -1;

    for (N = nlo; N <= nmax; N++) {
        best = 0;
        A[0] = 0;
        dfs(1);
        printf("%d %d", N, best);
        for (int i = 0; i < best; i++) printf(" %d", bestset[i]);
        printf("\n");
        if (best <= MAXN && T[best] < 0) T[best] = N;
    }

    fprintf(stderr, "\nleast N admitting a valid set of size n:\n");
    for (int n = 1; n <= MAXN; n++) {
        long want = (1L << n) - (1L << (31 - __builtin_clz((unsigned)n)));
        if (T[n] < 0)
            fprintf(stderr, "  n=%-2d  T = (none <= %d)          conjecture %ld\n", n, nmax, want);
        else
            fprintf(stderr, "  n=%-2d  T = %-6d  conjecture %-6ld  %s\n", n, T[n], want,
                    (T[n] == want) ? "ok" : "*** MISMATCH ***");
    }
    return 0;
}
