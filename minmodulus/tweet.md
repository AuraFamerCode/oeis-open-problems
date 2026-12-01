# Tweet drafts

## A — the one to post (numbers first)

```
2, 6, 12, 28, 60, 124.

The least modulus N for which n residues mod N have a unique multiset-sum representation is
exactly 2^n - 2^floor(log2 n) — Fonollosa's 2026 conjecture. I checked every N up to 124: true for
n <= 7, and sharp, because 123 fails at n = 7.
```

(261 characters including the numbers line — fits.)

## B — the proof angle

```
Proved an OEIS conjecture for every n except one explicit family.

A245211: n = sum of d*tau(d) over its own proper divisors. Only solution is 21 — unless
n = p^a * q^b with max(a,b) >= 2. Searched every n to 10^8: still only 21.
```

## C — thread (3 tweets)

```
1/ Pick n numbers on a clock of N hours. Fonollosa (2026) asked: when can "add them up, repeats
allowed" reproduce the set's own total ONLY the boring way (one of each)? He proved a clock of
2^n - 2^floor(log2 n) hours is enough, and guessed nothing smaller is.

2/ What makes it searchable: if a set has that property, every nonempty subset does too, and it is
untouched by shifting or rescaling the clock. So a search that only extends already-good sets dies
almost immediately — fast enough to run every N <= 124.

3/ The answer is 2, 6, 12, 28, 60, 124 = 2^n - 2^floor(log2 n) for n <= 7, and 124 is sharp:
the best possible at 123 hours is 6 numbers. Same session also proved OEIS A245211 for every n
that does not have exactly two prime factors.
```

## Notes

* Suggested attachment: the `M_of_N.txt` table, or the six-row result table in
  [`report.md`](report.md) §1 — the witnesses `{0,1}`, `{0,1,3}`, `{0,1,3,7}`, …:
  `{0,1,3,7,15,31,63}` read as a single image is the most legible thing here.
* Do not say the conjecture is solved: it is settled for `n <= 7` only. Everything above that is
  untouched, and 8 needs a modulus up to 247.
* Do not say A245211 is proved. Say "proved for every n except one explicit family" — the residual
  case `p^a q^b` with `max(a,b) >= 2` is genuinely open, and the search to `10^8` is evidence, not
  proof.
* Nothing was refuted this session. If the tweet needs a "we broke something" line, that is
  [`PROOF.md`](../PROOF.md) from the earlier batch, not this one.
