"""A245211, the residual case n = p^a q^b: the exponent-one family.

With S_m(x) = sum_{j=0}^{m} (j+1) x^j and n = prod p_i^{a_i}, the equation
a(n) = n (where a(n) = sum_{d|n, d<n} d*tau(d)) is equivalent to

    prod_i S_{a_i}(p_i) = (prod_i (a_i+1) + 1) * n.

For n = p^a q^b with b = 1 that equation is *linear* in q:

    S_a(p) (1 + 2q) = (2a + 3) p^a q   <=>   q = S_a(p) / ((2a+3) p^a - 2 S_a(p)),

so every solution of this family is found by a finite search.  Since the right
side is S_a(p)/den with den = (2a+3)p^a - 2S_a(p), and den = -2 (mod p) while
S_a(p) = 1 (mod p), an integral q forces p | 2q+1: substitute 2q+1 = p t, then

    t = (2a+3) p^(a-1) / den ,      q = (p t - 1) / 2 .

Two bounds make the search over p finite for each a (see report.md section 3):

    den > 0    =>  p >= 2a+2        t >= 1  =>  p <= 6a+2 .

Usage:  python3 hunt.py 2000     # 1 <= a <= 2000, 2a+2 <= p <= 6a+3
"""
import sys


def isprime(n):
    if n < 2:
        return False
    for p in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        if n % p == 0:
            return n == p
    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for base in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        x = pow(base, d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True


def S(m, x):
    """S_m(x) = sum_{j=0}^{m} (j+1) x^j, by its closed form."""
    return ((m + 1) * x ** (m + 2) - (m + 2) * x ** (m + 1) + 1) // (x - 1) ** 2


def hits_for(m):
    """All (p, a, q, n) with a = m and p^a q satisfying the equation."""
    out = []
    lo = 2 * m + 2 if m >= 2 else 2
    for p in range(lo, 6 * m + 4):
        if not isprime(p):
            continue
        den = (2 * m + 3) * p ** m - 2 * S(m, p)
        if den <= 0:
            continue
        num = (2 * m + 3) * p ** (m - 1)
        if num < den or num % den:
            continue
        t = num // den
        q, r = divmod(p * t - 1, 2)
        if r or q < 2 or q == p or not isprime(q):
            continue
        out.append((p, m, q, p ** m * q))
    return out


def search(top):
    out = []
    for m in range(1, top + 1):
        out += hits_for(m)
    return out


if __name__ == "__main__":
    assert all(S(m, x) == sum((j + 1) * x ** j for j in range(m + 1))
               for m in range(8) for x in (2, 3, 5, 7)), "closed form"
    top = int(sys.argv[1]) if len(sys.argv) > 1 else 200
    h = search(top)
    print(f"1 <= a <= {top}, 2a+2 <= p <= 6a+3: {h}")
    print(f"distinct n: {sorted({n for _, _, _, n in h})}")
