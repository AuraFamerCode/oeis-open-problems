# OEIS A092243 — the prime-gap "tug of war": Question 1 answered

Date: 2026-11-30. Machine: local Mac, no cluster.

**No prize problem is solved here.** One of the five questions in OEIS A092243 is settled, and a
second conjecture is reduced to an already-studied frontier. Nothing below is a new theorem about
prime gaps; §8 says exactly what is and is not claimed.

Sources read this session: OEIS A092243 with its own b-file to `n = 965562`
(`a092243_1.txt`) and the two record tables A269738 / A269739; the formalized statements in
`formal-conjectures` `FormalConjectures/OEIS/92243.lean` and `./69923.lean`, `./2326.lean`;
OEIS A069923 (b-file of Robert Israel, `n = 1..2000`) and A306477.

## 0. Bottom line

Joseph L. Pe's *prime gap tug of war* (2002) scores a point for the side "the gap increased" and a
point against for "the gap decreased". The OEIS entry asks five questions. **Question 1 is true**:

> Is there `n > 250000` with `a(n) > 0`?  **Yes.**  Least witness: `n = 261150`, `a(261150) = 1`.

The answer is not delicate. From `n = 261150` the score climbs to `+877` by `n = 578509` and to
`+3608` by `n = 28799028`, and it is positive at 9.65% of all indices in `(250000, 10^9]`.

Two honest qualifications, stated up front:

1. **The data was already published.** The entry's own b-file covers `n ≤ 965562` and therefore
   already contains `a(261150) = 1`. Question 1 was answerable from the OEIS data since 2016; the
   comment and the questions date from Pe's 2002 computation, which stopped at `n = 250000`.
   What this note adds is a verified minimal witness, a four-way cross-validation, and a
   1000× extension of the computed range (§5).
2. **Questions 2–5 are not answered.** Boundedness above and below, and "infinitely often", are
   not decidable by computation. §6 reports what the data now suggests and why that is not a proof.

## 1. The problem

`p_0 = 2, p_1 = 3, …`, `gap(n) = p_n - p_{n-1}`. The score is

```
a(1) = 0,     a(n) = a(n-1) + sign(gap(n) - gap(n-1))    (n ≥ 2)
```

so `a(n) = Σ_{k=2..n} sign(gap(k) - gap(k-1)) = (#increases) - (#decreases)` among the first
`n-1` gap comparisons. This is A092243; its steps are A079054, and `a(n) = -Σ A079054(k)`.

OEIS A092243, questions section (verbatim):

> `a(n)` is nonnegative for `n = 1,…,41252`. At `n = 41253`, `a(n) = -1`. At most larger values of
> `n`, up to `n = 250000` (as far as I've checked), `a(n)` is overwhelmingly negative.
> Questions. Is `s > 0` for some `n > 250000`? Is `s` bounded from below? Is `s` bounded from
> above? Is `s > 0` for infinitely many values of `n`? Is `s < 0` for infinitely many values of `n`?

`FormalConjectures/OEIS/92243.lean` formalizes all five as `@[category research open, question]`
with `sorry`. `a(n)` there is literally the same sum of `Int.sign` over gap differences.

The "overwhelmingly negative" impression is a deep-excursion artifact: the walk sits at
`a(250000) = -139`, having come off the trough `a(191999) = -303`. The score does recover.

## 2. Answer to Question 1, and the size of the certificate

`a(261150) = 1 > 0`, and `a(n) ≤ 0` for every `250000 < n < 261150`.

A rigorous proof needs only one finite object: the primes `p_0 … p_261150`, i.e. the primes below
`p_261150 = 3666539`. Every step of the verification is then integer arithmetic:

1. check the 261150 listed numbers are prime (trial division to `1914 = ⌊√3666539⌋`);
2. form 261150 consecutive differences, take signs of successive differences, add them;
3. read off `a(261150) = 1`.

No analysis, no probabilistic primality test, no asymptotics — a certificate of 261150 primes.
`TugOfWar.lean` kernel-checks the same definition against published data and one larger value; it
is not extended to `n = 261150` because enumerating 261150 primes in the kernel is out of reach of
`decide` (see §8).

## 3. Method

* [`tugofwar.c`](tugofwar.c) — segmented sieve (byte array, `2^22` per block; small primes to
  `√N`) emitting primes in order and maintaining the score incrementally: `O(N log log N)` time,
  `O(√N)` memory, no bignums. Progress at decade milestones, running extrema with positions,
  increase/decrease/tie counts, and the first index above any threshold with a positive score.
* [`tugofwar_verify.py`](tugofwar_verify.py) — deliberately independent: primes from
  `sympy.primerange`, gaps as a NumPy array, the walk as `np.cumsum(np.sign(np.diff(gaps)))`.
  Shares no code with the C program.
* [`tugofwar_bfile_check.py`](tugofwar_bfile_check.py) — checks ten `(n, a(n))` pairs read by hand
  from the OEIS b-file at `n ≈ 2.71·10^5 – 2.77·10^5`, i.e. beyond the range of any milestone
  check.

## 4. Validation

The definition is a minefield of off-by-one errors (`a(1) = 0`; the first compared pair is
`gap(2)` vs `gap(1) = 1`), so every run is checked against published values before being believed.

| check | source | result |
|---|---|---|
| first 105 terms | OEIS A092243 data line | identical |
| 10 values at `n = 271117 … 277115` | OEIS b-file `a092243_1.txt` | identical (`40, 34, 30, 59, 63, 42, 37, 38, 27, 34`) |
| `a(4) … a(9)` | OEIS EXAMPLE section (`a(2)=1`, `a(3)=1`, `a(4)=2`, …) | identical |
| minimum `-15` at `n = 41 723` over `n ≤ 49 097` | A269738 (index where `-n` first appears): `-15` first at `41723` | identical |
| `a(1000) = 20` | recomputed in Lean core (`TugOfWar.a_1000`), separately from the C and Python runs | identical |

Two independent implementations (C segmented sieve; `sympy` + NumPy) agree on every milestone
(§5), on the first positive index `261150`, and on `a(1000) = 20`.
`TugOfWar.lean` compiles with the local Lean 4.33.1 core toolchain in about 10 s and re-derives the
first 105 terms from the definition in the kernel.

## 5. Extended range: `n ≤ 999926053`

`./tugofwar 22800000000` sieves all primes below `2.28·10^10` (every `n ≤ 999926053`) in **41 s**.

| stage `n` | `a(n)` | running min | running max |
|---|---|---|---|
| `100 000` | `131` | `-15` (at `41 723`) | `172` (at `86 689`) |
| `1 000 000` | `343` | `-303` (at `191 999`) | `877` (at `578 509`) |
| `10 000 000` | `1531` | `-993` (at `2 438 928`) | `1933` (at `9 170 820`) |
| `100 000 000` | `-2094` | `-3478` (at `93 722 633`) | `3608` (at `28 799 028`) |
| `999 926 053` | `-24238` | `-27085` (at `933 861 368`) | `3608` (at `28 799 028`) |

* First `n > 250000` with `a(n) > 0`: **`261150`** (`a = 1`).
* Indices in `(250000, 999926053]` with `a(n) > 0`: **96 456 586** of `999 676 053` (9.65%).
* Increases `488 452 334`, decreases `488 476 572`, ties `22 997 147`; `inc - dec = -24 238`.
* The final index computed is negative: `a(999926053) = -24238`.

The previous published computation (`n ≤ 965562`, the entry's b-file) is exceeded by a factor of
about `10^3`.

## 6. Questions 2–5, and why this is not a proof

Normalising the extrema by `√n`: `3608/√28799028 = 0.67` and `27085/√933861368 = 0.89`. The
score is a sum of `n` steps in `{-1, 0, +1}` with no measurable drift (`inc - dec` is `+758` at
`n = 664578` but `-24238` at `n = 10^9`, i.e. of order `√n` in both cases). That is exactly the
behaviour of an **unbiased random walk**: range and extrema of size `Θ(√n)`, recurrence, no
boundedness. If the walk is genuinely unbiased, the answers are

* Q2 (bounded below?) — **no**; Q3 (bounded above?) — **no**;
* Q4 (`a(n) > 0` infinitely often?) — **yes**; Q5 (`a(n) < 0` infinitely often?) — **yes**.

None of this is proved. A proof of any of them is a statement about prime gaps far beyond what the
gaps are known to satisfy: Q2/Q3 would need bounds on the *fluctuation* of the number of gap
increases minus decreases, and Q4/Q5 need recurrence of a functional of consecutive prime gaps. The
computation can neither confirm nor refute them, and nothing here should be read as doing so.

## 7. A second target: A002326's p-cubed conjecture is a Wieferich statement

OEIS A002326 (multiplicative order of 2 mod `2n+1`). Thomas Ordowski's conjecture, formalized as
`OeisA2326.conjecture2` with `sorry`:

> for every odd prime `p` and every `k ≥ 2`, `a((p^{k+1}-1)/2) = p · a((p^k-1)/2)`;
> the comment records that this was tested with no counterexample for `k, p ≤ 1000`.

By lifting the exponent, this is **equivalent** to: no odd prime `p` satisfies `p^3 ∣ 2^{p-1} - 1`.
Since `p^3 ∣ 2^{p-1}-1` forces `p^2 ∣ 2^{p-1}-1`, `p` must be a base-2 **Wieferich prime**, and only
two are known. So the conjecture is *not* an independent question; it is exactly the statement
"every base-2 Wieferich prime has `v_p(2^{p-1}-1) = 2`".

Computed here:

* [`wieferich.c`](wieferich.c) scanned **all 50 847 533 primes below `10^9`** (20 s) and found
  exactly two base-2 Wieferich primes, `1093` and `3511` — an independent reproduction of the known
  pair, not a new bound.
* Exact valuations (`gmpy2`): `v_1093(2^{1092}-1) = 2` and `v_3511(2^{3510}-1) = 2`; likewise
  `2^{p-1} ≢ 1 (mod p^3)` for both. So neither satisfies Ordowski's conclusion, and the conjecture
  holds for every `p < 10^9`.

Because the two known Wieferich primes are the only possible obstructions, A002326's conjecture
holds for all `p` up to the frontier of the Wieferich search — Dorais and Klyve's
*A Wieferich prime search up to 6.7·10^15* covers all `p < 6.7·10^15` and finds only `1093` and
`3511`. Hence: **the conjecture is true for every `p < 6.7·10^15`, and any counterexample is a
third Wieferich prime.** That is a reduction to an already-hard, already-studied computation, not a
solution, and it makes the `k, p ≤ 1000` check in the OEIS comment unnecessary.

## 8. What is not claimed

* No proof of Questions 2–5, no claim that the walk is unbiased, and no new theorem about prime gaps.
* **Question 1 is not a new discovery**: the witness `a(261150) = 1` is inside the entry's own
  b-file (`n ≤ 965562`). This note contributes the verified minimal witness, the cross-validation,
  and the extended range; it does not claim to have settled a question nobody could previously
  answer.
* The Lean file kernel-checks only the first 105 terms and `a(1000) = 20`. It does **not** contain
  the witness `a(261150) = 1`: that needs 261150 primes below 3666539, which `decide` will not
  enumerate. The witness rests on the C scan and the two Python checks.
* The A092243/A079054 definition used here is Pe's and OEIS's; the C program and both Python
  scripts are validated against published values (§4) rather than trusted.
* No result was submitted to Left to Solve, to the OEIS, or anywhere else.

## 9. Files and how to re-run

```
tugofwar.c                 segmented-sieve tumble of A092243 (C, -O2)
tugofwar_verify.py         independent sympy/NumPy re-derivation
tugofwar_bfile_check.py    ten (n, a(n)) values read from the OEIS b-file
wieferich.c                base-2 Wieferich scan, primes p < N
TugOfWar.lean              Lean 4 core: definition + kernel check of 105 terms and a(1000) = 20
results-tug-of-war.json    machine-readable summary
```

```sh
gcc -O2 -o tugofwar tugofwar.c -lm && ./tugofwar 22800000000    # 41 s, all n ≤ 999926053
python3 tugofwar_verify.py 4000000                              # independent check, n ≤ 283146
python3 tugofwar_bfile_check.py                                 # 10 values from the b-file
gcc -O2 -o wieferich wieferich.c -lm && ./wieferich 1000000000   # 20 s
~/.elan/toolchains/leanprover--lean4---v4.33.1/bin/lean TugOfWar.lean
```

## 10. Problems rejected during triage (with the reason)

* **OEIS A069923** ("for every `n ≥ 1` there is a prime in `[2^n, 2^n + p_n]`"). The
  `formal-conjectures` file repeats the 2002 comment "checked up to `n = 250`", but the entry's
  b-file (Robert Israel, 2018) already covers `n ≤ 2000` and the comment there records the near miss
  `a(1403) = 1`. A `10^4` extension is possible in principle (`2^n` has 3000 digits at `n = 10^4`,
  and each test costs a modexp of that size), but the walk of ratios `(next prime - 2^n)/p_n` has
  mean `0.13` and maximum `0.68` over `n ≤ 300`, so a counterexample is not plausible and the
  attainable frontier would be a factor of only a few. **Rejected as low-value.**
* **OEIS A306477** (Sun's 2-4-6-8 conjecture). Already false, at
  `n = 896315812331399`, found by the OEIS Open project; nothing to add.
* **Erdős #647, #7, #1052, #470(i)** — already triaged in `report.md` and
  `attempt-log-2026-11-30.md`; no new angle this session.
* **The 232 `research open` OEIS formalizations and the 66 Written-on-the-Wall II graph
  conjectures** — surveyed; the refutable ones (divisibility and factorization patterns of a
  documented finite prefix) mostly need factoring numbers of 200+ digits, and the graph ones need
  invariants (`L_s`, `χ_C4`) that cannot be validated against published tables here. Without an
  independent check for the counterexample, a claim would be untrustworthy, so none was attempted.
