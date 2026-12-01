# Tweet drafts

Blunt versions. Every number here is checkable against
[`report.md`](report.md) — none of these lines claims more than the computation supports.

The rule these were rewritten to: **no qualification in the first sentence.** The earlier drafts
opened with "I proved most of an open conjecture", which is a hedge wearing a claim's clothes, and
no amount of sharper wording fixes that. Open with the object, or open with the disproof.

## 1 — the one to post

```
21 = 1 + 6 + 14.

21 is the only n equal to the sum of d·tau(d) over its own proper divisors. OEIS A245211.
I proved it — except for n = p^a·q^b. Everything else in that entry is now a theorem.
```

202 characters. First line is the whole proof of one case in arithmetic a child can follow. Last
line is a flat claim, and the exception is one clause in the middle rather than a disclaimer at the
top. "Everything else in that entry is now a theorem" is true: one prime factor, three or more, and
squarefree semiprimes are all closed in `report.md` §3.

## 2 — the disproof, no caveat anywhere

```
Nope.

OEIS asked whether a(33900) was the last term equal to 1, having checked to 10^7.
a(78493252) = 1, because 567791839 + 1579691809 = 2^31 exactly.

The conjectured statement is false.
```

189 characters. This is the only line in the repository that holds no exceptions at all, and the
certificate is a two-number addition that lands exactly on a power of two. If "blunt" outranks
"about my newest work", post this one. Caveat that must stay out of the tweet: the witness is not
kernel-checked (`78 493 252` recurrence steps are past `decide`); it rests on two independent
sieves plus an independent Lehmer prime count, and anyone can re-derive it in minutes.

## 3 — the scoreboard

```
Four open conjectures. Zero killed.

That is the report. One is now proved for every n except n = p^a·q^b; the other three survived
3·10^8, 4·10^5, and every modulus to 124.
```

173 characters. Failure as the hook, then the one real result, then ranges as receipts. Do not
soften "zero killed" — that is the sentence that makes the rest credible.

## 4 — the 2026 paper

```
A 2026 paper guessed the sequence: 2, 6, 12, 28, 60, 124.

Least modulus for unique multiset sums = 2^n - 2^floor(log2 n). No proof from me: I checked every
modulus to 124 and the claim stops exactly at n = 7.
```

209 characters. "No proof from me" placed after the claim rather than before it. "Stops exactly at
n = 7" is the interesting part: the formula is sharp at 123/124, not merely true where checked.

## 5 — shortest honest version

```
21 = 1 + 6 + 14.

I proved that is the only number of its kind — except when n = p^a·q^b.
```

163 characters. No OEIS numbers, no jargon, no ranges. Weakest on receipts, strongest on
readability.

## Thread

```
1/ I spent a session trying to break open conjectures. Report: one partial theorem, zero kills.

2/ OEIS A245211 asks which n equal the sum of d·tau(d) over their own proper divisors. Answer: 21.
1 + 6 + 14 = 21. Multiplicativity turns the question into one product identity, and three of the
four cases die on one line each: a single prime factor is impossible mod p, three or more overshoots
by a factor 62/15.

3/ What survives is n = p^a·q^b with max(a,b) >= 2. That is the entire gap. Every other n is now a
theorem, and every n to 10^8 checks out with only 21.

4/ The other three held. Fonollosa's 2026 min-modulus conjecture is true for n <= 7 and sharp — 123
fails — over every modulus up to 124. A067720 survived to 3·10^8. A259667 to k = 4·10^5.

5/ Nothing was refuted. That is the honest scoreboard, and every range is in the repo with the code
that produced it.
```

## Notes

* **#1 must not be trimmed into "I proved the conjecture."** It is proved for every `n` with
  `ω(n) ≠ 2` and for squarefree semiprimes; `n = p^a q^b` with `max(a,b) ≥ 2` is open. If a reply
  calls this out, the answer is "yes — that is the clause in the middle, and it is the whole gap."
* **Fonollosa is settled only for `n ≤ 7`.** `n ≥ 8` is untouched; it needs moduli up to 247. If
  someone asks about the general conjecture, say brute force stopped at 124, not that it is proved.
* No overclaim on ranges: A067720 and A259667 had **no published bound** to beat. The honest line is
  "nobody had published a bound", not "1000× further than anyone".
* Suggested attachment: `M_of_N.txt` as a table, or the six-row result table in
  [`report.md`](report.md) §1 with the witnesses `{0,1}`, `{0,1,3}`, `{0,1,3,7}`,
  `{0,1,3,7,15}`, `{0,1,3,7,15,31}`, `{0,1,3,7,15,31,63}` — the doubling is the whole story in one
  image.
* A114216, the one that actually broke, is [`PROOF.md`](../PROOF.md), a different session — that is
  draft #2 above.
