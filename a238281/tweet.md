# Tweet drafts: A238281

Everything here is backed by [`report.md`](report.md). The match to the published OEIS data line
(`a(1..80)`, exact) is what makes the counterexample credible; the off-by-one is what makes it
interesting rather than a curiosity.

## 1 — the one to post

```
Two numbers kill a conjecture in DeepMind's formal-conjectures repo: 9 and 25.

At n = 14 the only equal neighbouring prime counts are at k = 4 and 12, and 2k+1 = 9, 25 — not prime.
The statement is false, and it's an off-by-one in the interval indices.
```

Leads with two small numbers, names the repo, and ends with the cause. The last clause is the part
that makes people quote it: an off-by-one inside an AI-lab's formalization.

## 2 — numbers first, no framing

```
6 3 4 3 3 4 2 4 1 4 2 3 3 2 2

That is the number of primes in each block of 14. Two neighbouring blocks match twice: at the 4th and
the 12th. Both times 2k+1 = 9 or 25. A238281's conjecture says one must be prime.
```

No mention of Lean or DeepMind, so it survives being read by people who do not care about either. The
row of numbers is the whole computation.

## 3 — the blunt version

```
Google DeepMind has a false theorem in its formal-conjectures repo.

n = 14. Prime counts in blocks of 14: 6 3 4 3 3 4 2 4 1 4 2 3 3 2 2. The only equal neighbours are
k = 4 and k = 12, where 2k+1 = 9 and 25.
```

"False theorem" is the phrase that travels; the numbers after it are the receipt.

## 4 — the one for mathematicians

```
Found the bug in A238281's second conjecture: the intervals are shifted by one.

Fix the shift and the only exception up to n = 6000 is n = 8 — exactly the one Sun already states.
Which means the fix is right and the statement as written is false at n = 14 and 286.
```

"Which means the fix is right" is the argument a referee would accept, in one breath.

## Thread

```
1/ Google DeepMind's formal-conjectures repo has a false statement in it. FormalConjectures/OEIS/238281.lean,
theorem conjecture_2, from a 2014 conjecture of Zhi-Wei Sun. Counterexample: n = 14.

2/ The setup. Chop the number line into blocks of length n and count primes in each block. a(n) counts
the k where two neighbouring blocks hold the same number of primes. Sun also conjectured a version of
that equality with an extra condition: 2k+1 must be prime.

3/ n = 14. Primes per block: 6 3 4 3 3 4 2 4 1 4 2 3 3 2 2. Neighbouring blocks match at exactly two
places: k = 4 and k = 12. Sun's condition wants 2k+1 prime. 2·4+1 = 9. 2·12+1 = 25. Both composite.
No k works, and the statement is false.

4/ The cause is one step: the pairs a(n) counts are (kn,(k+1)n) and ((k+1)n,(k+2)n). The conjecture
names the pair one block earlier. Fix that and the only exception up to n = 6000 is n = 8 — the exact
exception Sun's own statement already carries.

5/ That agreement is the real evidence. A wrong shift does not produce exactly the exception the author
wrote down. Also: a(1..80) of my implementation matches the OEIS data line exactly, and the
counterexample is confirmed three ways (bit-sieve, bytearray sieve, and no sieve at all).
```

## Notes

* **Do not post "I disproved Sun's conjecture".** The *written* clause is false; the shifted version —
  almost certainly his intent — survives `n ≤ 6000` and is open. The honest headline is "the statement
  is false, and here is why", not "the conjecture is dead".
* **Do not post "DeepMind's theorem is wrong"** without the file and line: the entry is a formalized
  *open conjecture* (`@[category research open]`) with a `sorry`, not a proved theorem. The precise
  claim is that the formalized statement is false as written.
* If someone replies "so fix the OEIS comment", the answer is yes: `((k-1)n, kn)` should read
  `(kn, (k+1)n)`. That is the whole suggested change, in `misformalization-report.md`.
* Do not claim a general proof of anything. The only proved statement here is the falsity at
  `n = 14` and `n = 286`.
