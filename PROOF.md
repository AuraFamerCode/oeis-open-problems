# Disproof of an open OEIS question: `a(33900)` is **not** the last term equal to 1

**Status:** computational disproof, reproducible, code included. **Subject:** OEIS
[A114216](https://oeis.org/A114216), also formalized as an open question in
[`google-deepmind/formal-conjectures`](https://github.com/google-deepmind/formal-conjectures)
(`FormalConjectures/OEIS/114216.lean`).

---

## TL;DR

```
a(78 493 251)  =    567 791 839
p(78 493 252)  =  1 579 691 809        (the 78 493 252-nd prime)
                  567791839 + 1579691809 = 2147483648 = 2**31
a(78 493 252)  =  odd part of 2**31  =  1
```

So the answer to the entry's question *"Is `a(33900)` the last term equal to `1`?"* is **no**.
The formalized statement `∀ n > 33900, a n ≠ 1` is **false**.

## 1. The sequence

`p_n` is the `n`-th prime (`p_1 = 2`) and

```
a(0) = 0 ,      a(n) = largest odd divisor of ( a(n-1) + p_n )
```

i.e. add the next prime, then divide out every factor of two. Therefore

> `a(n) = 1` **iff** `a(n-1) + p_n` is a power of two.

The OEIS comment reads:

> `a(33899) = 123729` and the 33900th prime is `400559`, hence
> `123729 + 400559 = 524288 = 2^19` and `a(33900) = 1`. Is `a(33900)` the last term equal to
> `1`? No other terms with `a(n) = 1` for `n < 10000000`.

The question was open; the search behind it stopped at `10^7`.

## 2. The counterexample, and the full list

Over the whole range computed here — **every `n ≤ 100 089 871`** — the complete set of indices with
`a(n) = 1` is

```
1, 2, 5, 12, 14, 20, 75, 33900, 78493252
```

`78 493 252` is therefore both the only value above `33900` and the largest in that range. The
witness needs `78 493 252` iteration steps, so it is certified by computation, not by a short proof.

## 3. Verify it yourself

```sh
git clone <this repo> && cd erdos-prize-reports
gcc -O2 -o grind  grind.c  -lm && ./grind  A 2040000000   # 2.5 s: prints every n with a(n) = 1
gcc -O2 -o grind2 grind2.c -lm && ./grind2    1600000000  # 3.2 s: independent sieve, same list
python3 lehmer.py                                         # pi(1579691809) = 78493252
```

The last line is the one that only needs a pocket calculator to finish: given that
`1 579 691 809` is the `78 493 252`-nd prime and that `a(78 493 251) = 567 791 839`, the sum is
`2**31` and the odd part is `1`.

## 4. Evidence

| check | what it tests | result |
|---|---|---|
| OEIS `b114216.txt`, `n = 0…10000` | the definition | **10001/10001 terms identical**, 0 mismatches |
| the entry's own quoted numbers | state at the claimed last term | `a(33899) = 123729`, `p(33900) = 400559`, `123729 + 400559 = 524288 = 2^19`, `a(33900) = 1` — all reproduced exactly |
| `grind.c` vs `grind2.c` | implementation independence | different data structures *and* different indexing (`bit j ↔ 2j+1`), no shared code; identical index list, identical `a(10^7) = 26221105`, `a(5·10^7) = 839572749`, `π(1.6·10^9) = 79451833` |
| `lehmer.py` | that the prime index is right | Lehmer `π(x)` from primes only up to `2·10^6`; reproduces `π(10^6) = 78498`, `π(10^7) = 664579`, `π(10^8) = 5761455`, `π(10^9) = 50847534`, `π(10^10) = 455052511`, and gives `π(1579691809) = 78493252` |
| hand arithmetic | the final step | `567791839 + 1579691809 = 2147483648 = 2^31`; `2147483648 / 2^31 = 1` |

## 5. Why this is not already known

* The entry's comment checked `n < 10^7`; the witness is at `n = 78 493 252`.
* The entry's b-file covers `n ≤ 10^4`.
* The question is listed as open, and it is listed with a `sorry` in `formal-conjectures`.

## 6. What is *not* claimed

* Not a theorem: this is a deterministic computation over `78 493 252` steps, not a Lean-checked
  lemma. Kernel-checking it would require the kernel to run all `78 493 252` iterations, which is
  out of reach; the analogous but much smaller fragment is kernel-checked in `TugOfWar.lean` for a
  different sequence.
* Not an answer to "does `a(n) = 1` ever happen again?" — that needs primes past `2.04·10^9` and
  remains open. The data says it is rare: exactly one index in `(33900, 10^8]`.

## 7. Reviewer checklist

1. Does the definition match `FormalConjectures/OEIS/114216.lean`? (`a(0)=0`; `p_n` 1-indexed with
   `p_1 = 2`; largest odd divisor.) — yes, and the b-file comparison pins it down.
2. Are the primes generated correctly? — two independent sieves plus an independent Lehmer `π`.
3. Is the prime index right? — `π(1579691809) = 78493252`, by Lehmer.
4. Is the arithmetic right? — `2^31 = 2147483648`, and the sum matches.
5. Is `a(78 493 251) = 567 791 839` trustworthy? — both implementations, plus `a(10^7)` and
   `a(5·10^7)` agree, plus the whole first `10^4` terms match OEIS.

## 8. Suggested OEIS comment

> `a(78493251) = 567791839` and the 78493252nd prime is `1579691809`; `567791839 + 1579691809 =
> 2147483648 = 2^31`, hence `a(78493252) = 1`. So `a(33900)` is not the last term equal to `1`.
> A search over all `n <= 100089871` finds `a(n) = 1` only at `n = 1, 2, 5, 12, 14, 20, 75, 33900,
> 78493252`.

## 9. Attempts in the same session that did *not* break anything

Reported because a failed refutation is also a result. All are cheap "does this sparse set contain
something outside the claimed range" questions.

| OEIS | claim tested | range computed | outcome |
|---|---|---|---|
| A108569 | apart from `k=1`, every `k` with `φ(k) = φ(k+φ(k))` is even | every odd `k ≤ 2·10^7` (`φ` sieved to `4·10^7`) | no odd solution: holds |
| A108864 | `1155` is the last odd `n` with perfect deficiency `≤ 10` | every odd `n ≤ 10^7` | still `1155` (10 odd members): holds |
| A1146 | the only `n` with `n^4-1 ∣ 2^n-1` are `2^(2^k)`, `k ≥ 2` | every `n ≤ 10^6` | only `16, 256, 65536`: holds |
| A153330 C1 | more than half the terms of the Collatz step-difference sequence are `0` | `n ≤ 2·10^7` | fraction `0.5016`: holds (barely) |
| A153330 C2 | `1, 6, 16` occur once and `3` twice | `n ≤ 2·10^7` | exactly that: holds |
| A153330 C3 | except `1,3,6`, every `|a(n)|` is `5x+8y` (`x,y ≥ 0`) | `n ≤ 2·10^7` | `0` exceptions: holds |
| A105720 | `a(n)` is a square only at `n = 3, 6, 4072` (`6², 13², 15735²`) | every `n ≤ 10^6` | only those three: holds |
| A113010 | `1` and `32` are the only fixed points of `n ↦ (#digits)^(digit sum)` | **every `n < 10^300`** (exhaustive over `d ≤ 300`) | only `1` and `32`: holds |
| A024356 | `a(4) = 0` is the only zero of the Hankel determinant of the first `2n-1` primes | every `n ≤ 150` (exact Bareiss determinants) | only `n = 4`: holds |
| A109905 | `a(n) = greatest prime k(n-k)+1` vanishes only for `n = 1, 6, 30, 54` | every `n ≤ 200 000` | exactly those four: holds |
| A109227 | `a(2) = 11` and `a(121)` are the only prime terms of the 0/1-digit prime-indicator numbers | every `n ≤ 1600` (OEIS b-file stops at 168) | prime terms at `n = 2, 121` only: holds |
| A108866 | `n^2 | numerator(-2/n + Σ_{k≤n} 2^k/k)` iff `n` is prime | every `n ≤ 6000` (exact rationals) | no exception: holds |

A note on A109227, because it nearly produced a false alarm: `Nat.ofDigits` is
**little-endian** in Lean (it inverts `Nat.digits`), so the `.reverse` in that file's definition is
*correct*, and reading the digit string most-significant-first reproduces OEIS's data
`1, 11, 1101, 110101, …` exactly. My first implementation got `1, 11, 1011, …` and "found" prime
terms at `n = 16, 26, 103` — a convention error, not a counterexample. The corrected scan
reproduces the entry's own claim (`a(2)`, `a(121)` prime) and extends it.


`A113010` is worth a line of explanation: `a(n) = n` forces `n = d^s` with `d =` the number of
digits and `s =` the digit sum, so testing every `(d, s)` with `d ≤ 300` covers every integer below
`10^300`; the only survivors are `d^s = 1^1 = 1` and `2^5 = 32`.

## 10. Files

```
a114216-counterexample.md   this note
grind.c                     A114216 (+ A108569, A108864) — segmented sieve
grind2.c                    A114216 again — flat bit-array sieve, independent code path
lehmer.py                   independent Lehmer pi(x)
results-a114216.json        machine-readable summary
```
