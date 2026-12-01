# OEIS A238281: the second conjecture is false, and it fails at `n = 14`

Zhi-Wei Sun's comment on [A238281](https://oeis.org/A238281) (Feb 22 2014) says:

> Conjecture: (i) `a(n) > 0` for all `n > 1`. Moreover, if `n > 1` is not equal to `8`, then there is a
> positive integer `k < n` with `2k + 1` prime such that the two intervals `((k-1)*n, k*n)` and
> `(k*n, (k+1)*n)` contain the same number of primes.

The "Moreover" clause is **false**: it fails at `n = 14` and at `n = 286`. The first part of (i)
(`a(n) > 0` for `n > 1`) survives every check below.

It is also false *as formalized*: `FormalConjectures/OEIS/238281.lean` states it as
`conjecture_2`, with half-open intervals and the same single exemption `n = 8`, so that theorem is
false at `n = 14` and `n = 286` too. See `misformalization-report.md`.

## 1. The definitions, and the validation that fixes them

Write `f_n(j) = π(jn) − π((j−1)n)`: the number of primes in `((j−1)n, jn]`. Then

* the sequence is `a(n) = #{k : 0 < k < n, f_n(k+1) = f_n(k+2)}` — the pairs `(kn, (k+1)n)` and
  `((k+1)n, (k+2)n)`, i.e. the shifted pairs;
* the "Moreover" clause asks, with the same `k`-range and with `2k+1` prime, for
  `f_n(k) = f_n(k+1)` — the *unshifted* pairs, one interval earlier.

The two readings differ by one step, and that one step is the whole issue. Every number below was
first validated by reproducing the published data line of A238281 (`a(1..80)`) exactly:

```
0, 1, 2, 1, 2, 3, 3, 1, 5, 2, 4, 4, 8, 3, 7, 4, 4, 4, 2, 3, 7, 3, 10, 4, 12, 7, 7, 15, 7, 9, 8,
5, 8, 9, 11, 8, 8, 10, 8, 4, 10, 10, 10, 11, 7, 10, 8, 11, 8, 8, 9, 9, 8, 11, 7, 8, 13, 10, 8, 14,
13, 4, 14, 8, 11, 12, 14, 12, 8, 10, 16, 12, 16, 12, 14, 19, 11, 14, 8, 9
```

All 80 terms match (`./screen 2 0 30000 …` prints `exact match`). A wrong off-by-one would not
reproduce those 80 terms, so the code path is pinned down before it is used against the conjecture.

## 2. The counterexample: `n = 14`

For `n = 14`, `f_14(j) = π(14j) − π(14(j−1))` for `j = 1, …, 15` is

```
j :   1   2   3   4   5   6   7   8   9  10  11  12  13  14  15
f :   6   3   4   3   3   4   2   4   1   4   2   3   3   2   2
```

The only adjacent equalities with `0 < k < 14` are at `k = 4` and `k = 12`:

```
f(4)  = π(56) − π(42)  = 16 − 13 = 3      f(5)  = π(70) − π(56)  = 19 − 16 = 3
f(12) = π(168) − π(154) = 39 − 36 = 3      f(13) = π(182) − π(168) = 42 − 39 = 3
```

and both are killed by the extra condition:

```
2·4 + 1 = 9 = 3²     2·12 + 1 = 25 = 5²   —  neither is prime.
```

`n` is 14 and not 8, so this is a counterexample to the clause as written. It is not a numerical
near-miss: the whole computation is the 15 interval counts above, each checkable by a table of the
primes below 200, and every equality is a coincidence of two small counts.

The same thing happens again at `n = 286`, where there are 15 equalities and all of them are
composite at `2k+1`:

```
k    :  70  121  127  130  142  144  154  187  199  207  217  225  226  237  268
2k+1 : 141  243  255  261  285  289  309  375  399  415  435  451  453  475  537
       3·47  3⁵  3·5·17  9·29  3·5·19  17²  3·103  3·5³ 3·7·19  5·83  3·5·29  11·41  3·151  5²·19  3·179
```

Because `14k` is never prime for `k ≥ 1`, the open-interval and half-open-interval readings of the
clause coincide at `n = 14`; the counterexample therefore does not depend on that convention. (At
`n = 2` it does — that is the case the Lean file already discusses.)

## 3. What the failure means: the intervals are shifted

Re-running the clause with the pairs shifted by one — the pairs that `a(n)` itself counts —
removes it:

| reading of "Moreover" | moduli failing for `n ≤ 6000` |
|---|---|
| `((k−1)n, kn)` and `(kn, (k+1)n)` — as written, as formalized | `8, 14, 286` |
| `(kn, (k+1)n)` and `((k+1)n, (k+2)n)` — the pairs `a(n)` counts | `8` |

So the corrected statement is almost certainly Sun's intent: with the shifted pairs the only
exception up to `6000` is exactly the `n = 8` he names. The written clause is one shift off, and
that shift is invisible in the printed value `a(8) = 1` — the very example the entry gives.

## 4. Ranges actually computed

| claim | result | range |
|---|---|---|
| `a(n) > 0` for `n > 1` (Lean `conjecture_1`) | holds, no exception | `n ≤ 30000` |
| "Moreover" clause, unshifted pairs (as written / as formalized) | **false** at `n = 14, 286` | `n ≤ 30000` |
| "Moreover" clause, shifted pairs | only `n = 8` fails | `n ≤ 6000` |
| 4-term arithmetic progression claim, Lean `conjecture_3` | holds | `n ≤ 3000` |

Three independent code paths agree on the `n = 14` and `n = 286` failures:

1. `screen.c` — one bit-sieve of odd numbers to `9·10⁸`, `π` from per-word cumulative popcounts.
2. `validate_oeis.py` — Python `bytearray` sieve with a full prefix-`π` table.
3. `trial_div_check.py` — **no sieve at all**: `π` by trial division, recomputed on the spot.

## 5. Two fresh conjectures that did not break

Run in the same session, same harness, no relation to A238281:

* **A234246** *(conj (i), second half)* — "the only `n` with `a(n) = 1` are `4, 5, 8, 9, 12, 13,
  24, 33, 49`", for `a(n) = #{0<k<n : k·φ(n−k)+1 is a square}`. Recomputing `a(n)` for every
  `n ≤ 10⁶` gives exactly those nine values and no other: `4, 5, 8, 9, 12, 13, 24, 33, 49`
  (witnesses `3·φ(1)+1 = 2²`, `3·φ(2)+1 = 2²`, `4·φ(4)+1 = 3²`, `8·φ(1)+1 = 3²`,
  `2·φ(10)+1 = 3²`, `4·φ(9)+1 = 5²`, `12·φ(12)+1 = 7²`, `3·φ(30)+1 = 5²`, `48·φ(1)+1 = 7²`).
  Not refuted.
* **A228425** *(Zhi-Wei Sun, conj_5)* — the 31 polygonal-number pairs `(k, m)`. Every listed pair
  splits every `n = 2, …, 3000` as `n = x + y` with `P_k(x) + P_m(y)` prime. A separate sweep for
  *modular* obstructions — a prime `q ≤ 100` and a class `n ≡ r (mod 2q)` for which every candidate
  is divisible by `q` — found none, so no pair in the list is killed by a covering congruence.
  Not refuted.

## 6. What is not claimed

* The falsity at `n = 14` and `n = 286` is not a "best effort" computation: it is a finite check of
  15 and 285 interval counts, and it is proved here. Everything above is reproducible in a second.
* Whether the *unshifted* clause fails again past `n = 30000` is not known; only `8, 14, 286` were
  found below it.
* Whether the *shifted* clause holds for all `n` is open — it is Sun's conjecture, and `n ≤ 6000`
  is a range, not a proof.
* `conjecture_3` (4-term arithmetic progressions) is checked only to `n = 3000`; it needs `π` up to
  `(p_n + 3)n ≈ 10⁸`, and that ceiling is the only reason the range is small.
* A234246 and A228425 are range extensions, not theorems.
* Nothing here has been submitted to OEIS or to `formal-conjectures`. The draft OEIS comment and the
  draft misformalization issue are drafts.

## 7. Reproduce

```sh
gcc -O2 -o screen a238281/screen.c -lm
./screen 2 0 30000 910000000     # A238281: validates a(1..80), then conj_1 / conj_2 to n = 3·10⁴
./screen 5 0 3000 100000000      # A238281 conj_3 (4-term AP) to n = 3000
./screen 1 0 1000000             # A234246 to n = 10⁶
./screen 3 0 3000 450000000      # A228425, Sun's 31 pairs, to n = 3000
./screen 4 100                    # modular-obstruction sweep for those pairs, q ≤ 100

python3 a238281/validate_oeis.py    # a(1..80) vs the OEIS data line, then the same screens
python3 a238281/shifted.py          # unshifted vs shifted readings, n ≤ 6000
python3 a238281/trial_div_check.py  # n = 14 and 286 with no sieve at all
```

`./screen 2 0 30000 …` takes about 4 s; `screen 1` about 4 s; the rest are under a second.
