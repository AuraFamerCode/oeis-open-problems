"""Independent check of the criterion used by minmod.c against the RAW definition.

RAW (FormalConjectures/Arxiv/2607.08366/MinModulus.lean):
  IsValidMod A  :=  forall m : ZMod N -> Nat,
                      (sum_{a in A} m a = #A) -> (sum_{a in A} (m a) * a = sum A) ->
                      forall a in A, m a = 1
Any mass of m outside A is invisible to both hypotheses and the conclusion, so it
suffices to range over count vectors on A with total sum #A.

CRITERION (minmod.c): for all t in 1..n and all t-subsets Q of A,
  #{t-multisets P over A : sum P = sum Q  (mod N)} = 1.
"""
from itertools import combinations, combinations_with_replacement

def raw_valid(A, N):
    n = len(A)
    target = sum(A) % N
    # all count vectors over A with total n
    def gen(pos, left, acc):
        if pos == n:
            if left == 0:
                yield tuple(acc)
            return
        for v in range(left + 1):
            acc.append(v)
            yield from gen(pos + 1, left - v, acc)
            acc.pop()
    for m in gen(0, n, []):
        if sum(m) != n:
            continue
        s = sum(mi * a for mi, a in zip(m, A)) % N
        if s == target and any(mi != 1 for mi in m):
            return False, m
    return True, None

def criterion_valid(A, N):
    n = len(A)
    for t in range(1, n + 1):
        cnt = {}
        for P in combinations_with_replacement(A, t):
            s = sum(P) % N
            cnt[s] = cnt.get(s, 0) + 1
        for Q in combinations(A, t):
            if cnt.get(sum(Q) % N, 0) != 1:
                return False, (t, Q)
    return True, None

bad = 0
checked = 0
for N in range(2, 21):
    for n in range(1, min(N, 6) + 1):
        for A in combinations(range(N), n):
            r, _ = raw_valid(list(A), N)
            c, _ = criterion_valid(list(A), N)
            checked += 1
            if r != c:
                bad += 1
                print("MISMATCH", N, A, "raw", r, "criterion", c)
print(f"checked {checked} (N,A) pairs for 2 <= N <= 20, |A| <= 6 : {bad} mismatches")

# and confirm every witness minmod reports for N <= 60 really is valid under the RAW definition
print("\nraw-definition check of the reported maximal sets, N = 2..60:")
import subprocess
out = subprocess.run(["./minmod", "scan", "60"], capture_output=True, text=True).stdout
ok = True
for line in out.strip().splitlines():
    parts = list(map(int, line.split()))
    Nn, w = parts[0], parts[2:]
    if not w:
        continue
    r, _ = raw_valid(w, Nn)
    if not r:
        ok = False
        print("  NOT RAW-VALID:", Nn, w)
print("  all reported maximal sets are raw-valid" if ok else "  FAILURES ABOVE")
