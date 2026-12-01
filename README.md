# OEIS open problems: one disproof, and a lot of failed ones

Computational attacks on questions that OEIS entries pose and leave open. Each entry below was
picked because the question is a finite computation for each candidate — so a counterexample is an
explicit object, and a "no counterexample below `N`" is an honest, checkable claim.

**Start here: [`PROOF.md`](PROOF.md).**

## The one that broke

**OEIS [A114216](https://oeis.org/A114216)** *(Zak Seidov, 2005; comment N. J. A. Sloane, 2019)*.
With `a(0) = 0` and `a(n) = largest odd divisor of (a(n-1) + p_n)`, the entry asks whether
`a(33900)` is the last term equal to `1`, having checked `n < 10^7`. It is not:

```
a(78 493 251)  =    567 791 839
p(78 493 252)  =  1 579 691 809        (the 78 493 252-nd prime)
                  567791839 + 1579691809 = 2147483648 = 2**31
a(78 493 252)  =  odd part of 2**31  =  1
```

So the question's answer is **no**, and the formalized statement
`∀ n > 33900, a n ≠ 1` in
[`google-deepmind/formal-conjectures`](https://github.com/google-deepmind/formal-conjectures)
(`FormalConjectures/OEIS/114216.lean`) is **false**.

Over the whole computed range `n ≤ 100 089 871` the complete set of indices with `a(n) = 1` is

```
1, 2, 5, 12, 14, 20, 75, 33900, 78493252
```

**Verification** (details in [`PROOF.md`](PROOF.md) §4): all 10001 terms of the OEIS b-file
reproduced with 0 mismatches; the entry's own quoted values (`a(33899) = 123729`,
`p(33900) = 400559`, `524288 = 2^19`) reproduced exactly; two independent sieves
(`grind.c` segmented byte-array, `grind2.c` flat bit-array with `bit j ↔ 2j+1`) giving identical
results; and an independent Lehmer `π(x)` (primes only to `2·10^6`) confirming
`π(1579691809) = 78493252`.

## The second one that broke: A238281 at `n = 14`

**OEIS [A238281](https://oeis.org/A238281)** *(Zhi-Wei Sun, 2014)*. With
`a(n) = #{0 < k < n : the intervals (kn, (k+1)n) and ((k+1)n, (k+2)n) contain the same number of
primes}`, the entry conjectures `a(n) > 0` for `n > 1`, and moreover that for every `n > 1` other
than `8` there is `k < n` with `2k+1` prime such that `((k-1)n, kn)` and `(kn, (k+1)n)` contain the
same number of primes. The "moreover" clause is **false** at `n = 14` and `n = 286`.

At `n = 14`, the counts `f(j) = π(14j) − π(14(j−1))` are

```
j :  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15
f :  6  3  4  3  3  4  2  4  1  4  2  3  3  2  2
```

so `f(k) = f(k+1)` only at `k = 4` and `k = 12` — and `2·4+1 = 9 = 3²`, `2·12+1 = 25 = 5²`.
No `k` qualifies, so `n = 14` is a counterexample. The formalized `conjecture_2` in
`FormalConjectures/OEIS/238281.lean` carries the same single exemption `n = 8`, so that theorem is
false too. **The cause is an off-by-one**: the pairs `a(n)` counts are `(kn, (k+1)n)` and
`((k+1)n, (k+2)n)`, one interval later than the clause names. With the shifted pairs the only
exception up to `n = 6000` is `n = 8`, exactly the one the statement already carries. Details and
the misformalization report: [`a238281/`](a238281/) — validation is `a(1..80)` reproducing the
OEIS data line exactly, then three independent code paths.

## A245211 again: the leftover is two families, and one is a single equation

[`a245211/`](a245211/) — the follow-up on the one conjecture here with a real proof attached.
The earlier batch left `n = p^a q^b` with `max(a,b) ≥ 2`. That leftover is two families, and the one
with a *unit exponent* collapses completely:

with `S_m(x) = Σ_{j≤m}(j+1)x^j`, the equation `a(n) = n` is `∏ S_{a_i}(p_i) = (∏(a_i+1) + 1)·n`,
and for `n = p^a q` it is **linear** in `q`:

```
q = S_a(p) / ((2a+3)p^a − 2S_a(p)) .
```

Since `S_a(p) ≡ 1` and the denominator `≡ −2 (mod p)`, an integral `q` forces `p | 2q+1`; writing
`2q+1 = pt` gives `t` in closed form as well, and two bounds make the search finite for each `a`:
the denominator being positive forces `p ≥ 2a+2`, and `t ≥ 1` forces `p ≤ 6a+2`. The search over
`1 ≤ a ≤ 2000` finds exactly one number — `21`, twice (as `3·7` and as `7·3`). Two independent
checks: the closed form agrees with the original equation on all `3128` triples `a ≤ 4, p < 60, q < 200`,
and a divisor sieve to `3·10^6` finds `a(n) = n` only at `21`.

Not closed: `a, b ≥ 2` is untouched, and `a > 2000` is unsearched. For `a, b ≥ 2` the identity
`(a+1)p^a V + (b+1)q^b U + UV = p^a q^b` (`U = S_{a−1}(p)`, `V = S_{b−1}(q)`) gives the necessary
inequality `(a+1)bp + (b+1)aq + ab ≤ pq`, which is exactly tight at `21` and does not contradict.

## Questions answered the other way

**OEIS [A092243](https://oeis.org/A092243)** *(Joseph L. Pe, 2002)* — the prime-gap "tug of war".
Question 1, "is the score `a(n) > 0` for some `n > 250000`?", is **yes**: least witness
`n = 261150`, `a(261150) = 1`. The computed range is extended from the entry's own b-file
(`n ≤ 965562`) to `n ≤ 999 926 053`, with extrema `-27 085` at `n = 933 861 368` and `+3608` at
`n = 28 799 028`; extrema scale like `c√n`, consistent with an unbiased random walk. Questions 2–5
(bounded below / above, infinitely often positive / negative) stay open. Honest caveat:
**the witness was already latent in the entry's b-file** — see
[`prime-gap-tug-of-war.md`](prime-gap-tug-of-war.md) §0.

**OEIS [A002326](https://oeis.org/A002326)** *(Thomas Ordowski, 2014)* — "no odd prime `p` has
`p^3 ∣ 2^(p-1) − 1`" is not an independent question: it is equivalent to "every base-2 Wieferich
prime has `v_p(2^(p-1)−1) = 2`". All `50 847 533` primes below `10^9` yield only `1093` and `3511`,
each with valuation exactly `2`, so the statement holds for every `p < 6.7·10^15` (Dorais–Klyve's
frontier) and any counterexample would be a third Wieferich prime.

## Conjectures attacked and *not* refuted

A failed refutation is also a result. Ranges are what this repository actually computed.

| OEIS | claim tested | range computed |
|---|---|---|
| A108569 | apart from `k = 1`, every `k` with `φ(k) = φ(k+φ(k))` is even | odd `k ≤ 2·10^7` (`φ` to `4·10^7`) |
| A108864 | `1155` is the last odd `n` with perfect deficiency `≤ 10` | odd `n ≤ 10^7` |
| A109905 | `a(n) = 0` only for `n = 1, 6, 30, 54` | `n ≤ 200 000` |
| A109227 | `a(2) = 11` and `a(121)` are the only prime terms | `n ≤ 1600` (b-file: 168) |
| A024356 | `a(4) = 0` is the only zero of the prime Hankel determinant | `n ≤ 150` |
| A108866 | `n^2 ∣ num(−2/n + Σ_{k≤n} 2^k/k)` iff `n` prime | `n ≤ 6000` |
| A1146 | the only `n` with `n^4−1 ∣ 2^n−1` are `2^(2^k)`, `k ≥ 2` | `n ≤ 10^6` |
| A113010 | `1` and `32` are the only fixed points of `n ↦ (#digits)^(digit sum)` | every `n < 10^300` |
| A105720 | `a(n)` is a square only at `n = 3, 6, 4072` | `n ≤ 10^6` |
| A153330 C1–C3 | Collatz step-difference statistics (zeros, rare values, `5x+8y`) | `n ≤ 2·10^7` |
| A069923 | a prime in `[2^n, 2^n+p_n]` for every `n` | data shows the ratio has mean `0.13`, max `0.68` over `n ≤ 300`: no counterexample plausible |

A trap worth recording: **`Nat.ofDigits` is little-endian** in Lean, so the `.reverse` in
`FormalConjectures/OEIS/109227.lean` is *correct*. My first reading of A109227 used big-endian and
"found" prime terms at `n = 16, 26, 103`; the corrected scan reproduces the entry's own claim. That
is how a fake counterexample would have been born.

## The min-modulus batch: a proof for most `n`, and three ranges

[`minmodulus/`](minmodulus/) — four more conjectures, one of them proved for most `n`. Ranges are
again what was actually computed; the write-up is [`minmodulus/report.md`](minmodulus/report.md).

**OEIS [A245211](https://oeis.org/A245211)** — "$21$ is the only $n$ with $a(n)=n$", where
$a(n)=\sum_{d\mid n,\,d<n} d\,\tau(d)$. Since $(\mathrm{id}\cdot\tau)*\mathbf 1$ is
multiplicative, the equation becomes $\prod_i (A_i+\varepsilon_i)=\prod_i A_i+1$ with
$A_i=a_i+1$ and $\varepsilon_i\in(a_i/p_i,\ a_i/(p_i-1))$. Three of the four cases then collapse:
no $n$ with one prime factor (the sum is $\equiv 1 \pmod p$ while $(a+2)p^a\equiv 0$), none with
three or more ($\Delta \ge 2^{r-1}\sum_i 1/p_i \ge 4(\frac12+\frac13+\frac15)=\frac{62}{15}>1$),
and for $r=2$ with both exponents $1$, $(p-2)(q-2)=5$ forces $\{p,q\}=\{3,7\}$. What survives is
$n=p^aq^b$ with $\max(a,b)\ge 2$, where the equation is equivalent to
$T_a(p)T_b(q)=((a+1)(b+1)+1)p^aq^b$ with $T_m(x)=\sum_{j\le m}(j+1)x^j$. **Proved unless
$n=p^aq^b$ with $\max(a,b)\ge2$**; all $n\le10^8$ checked, only $21$.

**Fonollosa's minimum-modulus conjecture** (arXiv:2607.08366, 2026 — not OEIS). For
$A\subseteq\mathbb Z/N$, call $A$ *valid* if the all-ones multiset is the only multiset of size
$|A|$ whose sum matches $\sum A$. The conjecture is that $\mu(n)=2^n-2^{\lfloor\log_2 n\rfloor}$
is the least modulus admitting a valid $n$-set. Validity passes to nonempty subsets and survives
translation and scaling, so a DFS extending only already-valid sets is cheap: over **every**
$N\le123$, the least modulus is $\mu(n)$ for all $n\le7$, and it is sharp — $M(N)=6$ for every
$N\in[61,123]$, while $\{0,1,3,7,15,31,63\}$ is valid mod $124$.

**Attacked and not refuted:** A067720 ("$k=8$ is the only exception") — every $k\le3\cdot10^8$,
976 692 solutions, still exactly one exception; and A259667's two Catalan-mod-6 conjectures, which
reduce to "$\{0,1\}$-only base-3 expansions of $2^k-1$", every $k\le400\,000$.

## Contents

| file | what it is |
|---|---|
| [`a245211/`](a245211/) | the A245211 follow-up: `n = p^a q` reduces to one equation with a finite search per `a`; searched to `a = 2000`, only `21` |
| [`a238281/`](a238281/) | the A238281 session: the "moreover" clause is false at `n = 14` and `n = 286`; the interval pairs are shifted by one, and the corrected clause fails only at the stated `n = 8` up to `n = 6000` |
| [`minmodulus/`](minmodulus/) | the 2026-12 batch: Fonollosa's min-modulus conjecture to $n\le7$ (sharp at 124), A245211 proved for $\omega(n)\ne2$, A067720 to $3\cdot10^8$, A259667 to $k\le4\cdot10^5$ |
| [`PROOF.md`](PROOF.md) | the GitHub-ready write-up of the A114216 disproof: certificate, evidence table, reviewer checklist, suggested OEIS comment |
| [`a114216-counterexample.md`](a114216-counterexample.md) | the longer note on A114216 |
| [`prime-gap-tug-of-war.md`](prime-gap-tug-of-war.md) | the A092243 note (question 1 answered, range to `10^9`) |
| `grind.c` | A114216 (+ A108569, A108864): segmented sieve, byte-array blocks of `2^22` |
| `grind2.c` | A114216 again: one flat bit-array, different indexing — independent code path |
| `lehmer.py` | independent Lehmer `π(x)`, primes only to `2·10^6` |
| `tugofwar.c` | A092243, `O(N log log N)`, all `n ≤ 999 926 053` in 41 s |
| `tugofwar_verify.py`, `tugofwar_bfile_check.py` | independent re-derivation; ten values read from the OEIS b-file |
| `wieferich.c` | base-2 Wieferich scan, primes below `10^9` |
| `hunt-a109227.py`, `hunt-a108866-and-a024356.py`, `hunt-a024356-and-a109905.py` | the second-round hunts |
| [`TugOfWar.lean`](TugOfWar.lean) | Lean 4 **core only**: the A092243 definition plus kernel checks of the first 105 published terms and `a(1000) = 20`; `#print axioms` reports no axioms |
| [`a238281/tweet.md`](a238281/tweet.md) | tweet drafts for the A238281 result, with the two overclaims to avoid |
| [`tweet.md`](tweet.md) | tweet drafts for the A114216 result |
| `results-*.json` | machine-readable summaries |

## Reproduce

```sh
gcc -O2 -o grind   grind.c   -lm && ./grind  A 2040000000   # 2.5 s: every n <= 100089871
gcc -O2 -o grind2  grind2.c  -lm && ./grind2    1600000000  # 3.2 s: independent sieve
python3 lehmer.py                                          # pi(1579691809) = 78493252
gcc -O2 -o tugofwar tugofwar.c -lm && ./tugofwar 22800000000 # 41 s: A092243 to n = 1e9
python3 hunt-a109227.py                                    # A109227 to n = 1600
lean TugOfWar.lean                                         # Lean 4.33.1, core only
gcc -O2 -o screen a238281/screen.c -lm
./screen 2 0 30000 910000000     # A238281: validates a(1..80) against OEIS, then both clauses
python3 a238281/shifted.py       # the unshifted (false) vs the shifted (n = 8 only) reading, n <= 6000
python3 a238281/trial_div_check.py  # n = 14 and 286 with no sieve at all
python3 a245211/hunt.py 2000        # A245211's unit-exponent family, a <= 2000: only n = 21, ~2 min
python3 a245211/verify.py 3000000    # equivalence grid + divisor sieve, ~7 s
gcc -O2 -o minmod   minmodulus/minmod.c   && ./minmod scan 123 7 61   # M(N) for N in 61..123
gcc -O2 -o a067720  minmodulus/a067720.c  && ./a067720 300000000       # A067720 to 3e8, ~5 GB
gcc -O3 -o catalan3 minmodulus/catalan3.c && ./catalan3 400000         # A259667 to k = 4e5
python3 minmodulus/verify_T.py ; python3 minmodulus/verify_raw.py      # independent cross-checks
```

## What is not claimed

* A238281's failure at `n = 14` and `n = 286` is the one result here that is a *proof* and not a
  range: it is a finite check of 15 and 285 interval counts, each a table lookup. The *corrected*
  (shifted) clause is Sun's actual conjecture and is open — `n ≤ 6000` is a range, not a proof.
  Whether the corrected clause also fails somewhere past `6000` is unknown.
* The A114216 / A092243 / A067720 / A259667 results are finite computation plus exact integer
  arithmetic, not theorems, and the notes say so. The one exception is A245211 in
  [`minmodulus/`](minmodulus/) and [`a245211/`](a245211/), which has a real proof — for every $n$
  whose number of distinct prime factors is not $2$, for squarefree semiprimes, and (new) for the whole
  unit-exponent family, whose remaining search window is proved finite for each exponent.
* Fonollosa's conjecture is settled only for $n\le7$. $n\ge8$ is untouched (it needs moduli up
  to 247, past what this DFS reaches in reasonable time).
* A114216's witness is *not* kernel-checked: `78 493 252` iteration steps are out of reach of
  `decide`. The witness rests on two independent sieves and an independent prime count.
* Whether `a(n) = 1` recurs past `n = 10^8` is still open.
* Nothing here has been submitted to OEIS, to `formal-conjectures`, or anywhere else. The suggested
  OEIS comment in `PROOF.md` §8 is a draft, not a submission.

## Related

Erdős Problems 647 and 7 (a different subject, kept separate):
[`erdos-prize-reports`](https://github.com/AuraFamerCode/erdos-prize-reports).
