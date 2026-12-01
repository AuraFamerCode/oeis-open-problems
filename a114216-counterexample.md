# OEIS A114216 — "Is a(33900) the last term equal to 1?" — **No.**

Date: 2026-11-30 (third session). Machine: local Mac, no cluster.

This note answers a question that OEIS A114216 poses as open. It does not touch #647 or #7.

## 0. The key data

```
a(78 493 251) = 567 791 839
p(78 493 252) = 1 579 691 809        <- the 78 493 252-nd prime
                 567791839 + 1579691809 = 2147483648 = 2^31
a(78 493 252) = odd part of 2^31 = 1
```

**OEIS A114216, Question (Zak Seidov, 2005; comment added by N. J. A. Sloane, 2019): is
`a(33900)` the last term equal to 1? — NO.**

`a(78 493 252) = 1`, and `78 493 252 > 33 900`. The OEIS comment's own check stopped at
`n < 10^7`; the witness is nearly eight times further out.

Over the whole range computed here — every `n ≤ 100 089 871` — the complete list of indices with
`a(n) = 1` is

```
1, 2, 5, 12, 14, 20, 75, 33900, 78493252
```

so `78 493 252` is the *last* one in that range as well as the only one above `33900`.

## 1. The problem

`p_n` is the `n`-th prime (`p_1 = 2`), and

```
a(0) = 0,      a(n) = largest odd divisor of ( a(n-1) + p_n )
```

i.e. divide out the whole 2-part. So `a(n) = 1` exactly when `a(n-1) + p_n` is a power of two —
a coincidence that one expects to happen only rarely, and that becomes rarer as `p_n` grows.

The OEIS entry (comment): *"`a(33899) = 123729` and the 33900th prime is `400559`, hence
`123729 + 400559 = 524288 = 2^19` and `a(33900) = 1`. Is `a(33900)` the last term equal to `1`?
No other terms with `a(n) = 1` for `n < 10000000`."*

`FormalConjectures/OEIS/114216.lean` formalizes the question as
`@[category research open, question] theorem conjecture : ∀ n > 33900, a n ≠ 1`, with `sorry`.
**That statement is false**, at `n = 78493252`.

## 2. Verification

The witness needs `78 493 252` iteration steps, so it is certified by computation. Five
independent checks, in increasing strength:

1. **The OEIS b-file.** My run's first 10001 terms (`n = 0…10000`) agree with
   `b114216.txt` in every entry — 0 mismatches out of 10001.
2. **The OEIS comment's own numbers.** My run reproduces, exactly, the values printed in the
   entry: `a(33899) = 123729`, `p(33900) = 400559`, `123729 + 400559 = 524288 = 2^19`,
   `a(33900) = 1`. It also confirms the comment's claim of no other ones below `10^7`.
3. **Two independent sieves.** [`grind.c`](grind.c) uses a segmented byte-array sieve with
   `2^22`-sized blocks; [`grind2.c`](grind2.c) uses one flat bit-array over odd numbers with a
   different indexing (`bit j ↔ 2j+1`), different marking loop and no segmentation. Both produce
   the identical index list `1, 2, 5, 12, 14, 20, 75, 33900, 78493252`, and the same state
   `a(10^7) = 26221105`, `a(5·10^7) = 839572749`.
4. **Independent prime counting.** [`lehmer.py`](lehmer.py) computes `π(x)` by the Lehmer method
   using primes only up to `2·10^6`, sharing no code with the sieves. It reproduces
   `π(10^6) = 78498`, `π(10^7) = 664579`, `π(10^8) = 5761455`, `π(10^9) = 50847534`,
   `π(10^10) = 455052511` (all standard values), then gives **`π(1579691809) = 78493252`**, so
   `1579691809` is the `78 493 252`-nd prime; `sympy.isprime` confirms it is prime. As a further
   cross-check, the sieve of `grind2.c` counts `79 451 833` primes below `1.6·10^9` and Lehmer
   returns the same `π(1.6·10^9) = 79451833`.
5. **The final step, by hand.** `567791839 + 1579691809 = 2147483648 = 2^31`, whose odd part is
   `1`. This arithmetic is checkable on paper; the only computational content is that
   `a(78 493 251) = 567 791 839` and that `1 579 691 809 = p_{78 493 252}`.

## 3. What this does and does not settle

* **Settled:** the answer to *"is `a(33900)` the last term equal to 1?"* is **no**. The
  formalized statement `∀ n > 33900, a n ≠ 1` is false.
* **Not settled:** whether `a(n) = 1` happens again beyond `n = 100 089 871`. That needs primes
  past `2.04·10^9` and is still open. The data suggests it is rare: exactly one such `n` in
  `(33900, 10^8]`.
* **Not a theorem.** This is a computation, not a proof. A kernel check of the witness would
  require `78 493 252` iteration steps inside Lean, which `decide` cannot do; `TugOfWar.lean`
  kernel-checks only the analogous small fragment for a different sequence.
* The OEIS entry is not wrong: its comment says explicitly that nothing else was found
  *below `10^7`*. The question was open, and this note answers it.

## 4. Two more attempts, which did not fire

Both are cheap "does this sparse set contain something outside the claimed range" questions. In
both the honest outcome is a longer verified range, not a counterexample.

* **OEIS A108569** — `φ(k) = φ(k + φ(k))`; conjecture (in `FormalConjectures/OEIS/108569.lean`):
  apart from `k = 1`, every such `k` is even. [`grind.c`](grind.c) sieves `φ` to `4·10^7` and
  tests every odd `k ≤ 2·10^7`: **no odd solution**, so the conjecture survives a large extension.
* **OEIS A108864** — `{n : perfect deficiency of n ≤ 10}`; question: is `1155` the last odd
  member? `grind.c` runs the greedy divisor subtraction for every odd `n ≤ 10^7`: the largest odd
  member is still **1155** (10 odd members in total). No counterexample; range extended.
* A fourth candidate, **OEIS A109908** (`a(n) > 0` for all `n > 3`, the greatest prime
  `k(n-k) - 1`), was not run: heuristically every `n` has many such primes, so there is no
  prospect of a counterexample and the computation would prove nothing.

## 5. Reproduce

```sh
gcc -O2 -o grind  grind.c  -lm && ./grind  A 2040000000    # 2.5 s: n <= 100089871, lists all a(n)=1
gcc -O2 -o grind2 grind2.c -lm && ./grind2    1600000000     # 3.2 s: independent sieve, same list
./grind2 p 1600000000                                        # pi(1.6e9) = 79451833
python3 lehmer.py                                            # pi(1579691809) = 78493252
./grind B 20000000                                           # A108569, phi(k)=phi(k+phi(k)), odd k
./grind C 10000000                                           # A108864, perfect deficiency <= 10, odd n
```
