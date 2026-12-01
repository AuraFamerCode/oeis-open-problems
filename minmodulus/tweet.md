# Tweet drafts

Blunt versions. Every number here is checkable against
[`report.md`](report.md) — none of these lines claims more than the computation supports.

## 1 — the one to post

```
I proved most of an open OEIS conjecture. One family left: n = p^a·q^b.

A245211: 21 is the only n equal to the sum of d·tau(d) over its own proper divisors. Every other
case now has a hand proof. That family is the entire remaining gap.
```

## 2 — the scoreboard

```
I tried to kill four open conjectures. Got zero.

One is now proved except n = p^a·q^b. Three survived every check I threw at them — 3·10^8, 4·10^5,
every modulus to 124. Code and ranges are in the repo. Believe none of it until you run it.
```

## 3 — the 2026 paper

```
A conjecture published this year. It holds.

I checked every case up to n = 7. It is sharp: 123 fails, 124 works.

Least modulus = 2^n - 2^floor(log2 n). Not a proof — just the edge of where brute force stops.
```

## 4 — numbers first

```
2, 6, 12, 28, 60, 124.

That is the whole sequence, and a 2026 paper guessed it exactly.

The least modulus for unique multiset sums is 2^n - 2^floor(log2 n) for n <= 7. Sharp at the top:
123 fails.
```

## 5 — the one that did not break

```
Nobody had published a bound. I went to 3·10^8.

Still exactly one exception: k = 8.

OEIS A067720 claims k = 8 is the only k with phi(k^2+1) = k·phi(k+1) and k+1 composite. Still true.
I wanted it to be false.
```

## Thread

```
1/ I spent a session trying to break open conjectures. Report: one partial proof, zero kills.

2/ A245211 asks which n equal the sum of d·tau(d) over their own proper divisors. The answer is 21.
Multiplicativity turns it into one product identity, and three of four cases die immediately: one
prime factor is impossible mod p, three or more overshoots by a factor 62/15.

3/ What is left is n = p^a·q^b with max(a,b) >= 2. That is the entire gap. Everything else now has a
hand proof, and every n to 10^8 checks out with only 21.

4/ The other three held. Fonollosa's 2026 min-modulus conjecture is true for n <= 7 and sharp —
123 fails — over every modulus up to 124. A067720 survived to 3·10^8. A259667 to k = 4·10^5.

5/ Nothing was refuted. That is the honest scoreboard, and every range is in the repo with the code
that produced it.
```

## Notes

* **Do not post #1 as "I proved the conjecture."** A245211 is proved for every `n` with
  `ω(n) ≠ 2` and for squarefree semiprimes. The case `n = p^a q^b` with `max(a,b) ≥ 2` is open. If a
  reply calls this out, the answer is "yes — that is exactly what the tweet says, and the gap is in
  the second line."
* **Fonollosa is settled only for `n ≤ 7`.** `n ≥ 8` is untouched; it needs moduli up to 247. If
  someone asks about the general conjecture, say brute force stopped at 124, not that it is proved.
* No overclaim on ranges: A067720 and A259667 had **no published bound** to beat. The honest line is
  "nobody had published a bound", not "1000× further than anyone".
* Suggested attachment: `M_of_N.txt` as a table, or the six-row result table in
  [`report.md`](report.md) §1 with the witnesses `{0,1}`, `{0,1,3}`, `{0,1,3,7}`,
  `{0,1,3,7,15}`, `{0,1,3,7,15,31}`, `{0,1,3,7,15,31,63}` — the doubling is the whole story in one
  image.
* A114216, the one that actually broke, is [`PROOF.md`](../PROOF.md), a different session.
