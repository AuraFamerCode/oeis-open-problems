"""Two independent checks for the A245211 exponent-one family.

(1) Equivalence: on a grid of (a, p, q), the original equation
        S_a(p)(1+2q) = (2a+3) p^a q
    holds exactly when q equals the closed-form value S_a(p) / den.
(2) Enumeration: a(n) = n for every n <= N, by a divisor sieve, with no use of
    the algebra above; only n = 21 may occur.
"""
import sys
from fractions import Fraction

from hunt import S, isprime


def check_equivalence():
    bad = checked = 0
    for a in range(1, 5):
        for p in [v for v in range(2, 60) if isprime(v)]:
            for q in [v for v in range(2, 200) if isprime(v)]:
                holds = S(a, p) * (1 + 2 * q) == (2 * a + 3) * p ** a * q
                den = (2 * a + 3) * p ** a - 2 * S(a, p)
                pred = den > 0 and Fraction(S(a, p), den) == q
                checked += 1
                if holds != pred:
                    bad += 1
                    print("  mismatch", a, p, q)
    print(f"(1) equivalence on a=1..4, p<60, q<200: {checked} triples, {bad} mismatches")


def check_enumeration(N):
    tau = [0] * (N + 1)
    for i in range(1, N + 1):
        for j in range(i, N + 1, i):
            tau[j] += 1
    dtau = [0] * (N + 1)
    for d in range(1, N + 1):
        dtau[d] = d * tau[d]
    f = [0] * (N + 1)
    for d in range(1, N + 1):
        for m in range(2 * d, N + 1, d):     # proper multiples only: d < n
            f[m] += dtau[d]
    hits = [n for n in range(2, N + 1) if f[n] == n]
    print(f"(2) a(n) = n for n <= {N}: {hits}   (a(21) = {f[21]})")


if __name__ == "__main__":
    N = int(sys.argv[1]) if len(sys.argv) > 1 else 10 ** 6
    check_equivalence()
    check_enumeration(N)
