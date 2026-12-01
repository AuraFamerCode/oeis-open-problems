# A245211, the residual case `n = p^a q^b`: the exponent-one family is one equation

[OEIS A245211](https://oeis.org/A245211) conjectures that `21` is the only `n` with `a(n) = n`,
where `a(n) = Σ_{d|n, d<n} d·τ(d)`. The earlier batch in
[`minmodulus/`](../minmodulus/report.md) proved this for every `n` with `ω(n) ≠ 2` and for squarefree
semiprimes, leaving `n = p^a q^b` with `max(a,b) ≥ 2`.

That leftover is not one family but two, and one of them collapses to a single equation in two unknowns
with a *finite* solution set for every exponent. Everything below is new to this repository; the earlier
three cases are only quoted.

## 1. The reduction, again

`id·τ` is multiplicative, so with `S_m(x) = Σ_{j=0}^{m} (j+1)x^j`,

```
Σ_{d|n} d·τ(d) = ∏_i S_{a_i}(p_i),      τ(n) = ∏_i (a_i + 1),
```

and `a(n) = n` is exactly

```
∏_i S_{a_i}(p_i)  =  (∏_i (a_i + 1) + 1) · n .                       (E)
```

For `n = p^a q^b` (`p < q` primes, `a, b ≥ 1`) this reads
`S_a(p) S_b(q) = ((a+1)(b+1)+1) p^a q^b`.

## 2. The case `min(a,b) = 1`: the equation is linear

Take `b = 1`, so `S_1(q) = 1 + 2q` and

```
S_a(p) (1 + 2q) = (2a + 3) p^a q      <=>      q = S_a(p) / den,      den = (2a+3) p^a − 2 S_a(p).
```

This is a *closed form*: `q` is determined by `(a, p)`, and the only question is whether it is an
integer prime. Two congruences sharpen it. Since `S_a(p) ≡ 1 (mod p)` and `den ≡ −2 (mod p)`,

```
q·den = S_a(p)  ⟹  −2q ≡ 1 (mod p)  ⟹  p | 2q + 1 ,
```

so write `2q + 1 = p·t`. Substituting `q = (pt−1)/2` into the equation gives `t` in closed form too:

```
t = (2a+3) p^(a−1) / den ,        q = (p t − 1) / 2 .                  (F)
```

Both `t` and `q` must be positive integers, `q` prime, `q ≠ p`, and the number found is `n = p^a q`.

## 3. Two bounds, so the search is finite for each `a`

With `U := S_{a−1}(p)`, `2S_a(p) = 2(a+1)p^a + 2U` and `U < a p^{a−1}·p/(p−1) < 2a p^{a−1}` for
`p ≥ 2`:

* **`den > 0` forces `p ≥ 2a + 2`.** Indeed `den ≥ p^a(1 − 2a/(p−1))`, which is positive only if
  `p − 1 > 2a`.
* **`t ≥ 1` forces `p ≤ 6a + 2`.** Indeed `t ≥ 1` is `2S_a(p) ≥ (2a+3)p^{a−1}(p−1)`, while
  `2S_a(p) < 2(a+1)p^a + 4a p^{a−1}`, so `(2a+3)(p−1) < 2(a+1)p + 4a`, i.e. `p < 2a + 3 + 4a`.

So for each `a ≥ 2` every solution of the exponent-one family has `2a + 2 ≤ p ≤ 6a + 2`, i.e. about
`4a/log a` candidates. `a = 1` is the squarefree semiprime case `{p, q} = {3, 7}`, already proved.

*Correction worth recording.* My first pass used the bound `p ≤ 2a+3`, from comparing `2S_a(p)` with
its leading term only. That bound is **not** justified: `2S_a(p) > 2(a+1)p^a`, so the leading-term
comparison does not control the inequality. Re-deriving with the lower-order term gives `p ≤ 6a+2`,
and the search below uses that. With the too-small bound the run still found `21` — but it would not
have been a complete search.

## 4. What the search found

`hunt.py` walks `1 ≤ a ≤ A` and `2a+2 ≤ p ≤ 6a+3`, computes `den`, `t`, `q` in exact integers, and
tests `q` for primality:

```
$ python3 hunt.py 2000
1 <= a <= 2000, 2a+2 <= p <= 6a+3: [(3, 1, 7, 21), (7, 1, 3, 21)]
distinct n: [21]
```

The two entries are the same number seen twice: `21 = 3·7`, with the exponent-one prime being `7` or `3`.
Nothing else appears up to `a = 2000`, in about two minutes.

Two independent checks in `verify.py`:

* **the closed form is the equation.** On all `3128` triples `a ∈ 1..4`, `p < 60`, `q < 200`, the
  original equation holds exactly when `q` equals `S_a(p)/den` — `0` mismatches.
* **the algebra is not being trusted blindly.** A divisor sieve computes `a(n)` for every `n ≤ 3·10^6`
  and finds `a(n) = n` only at `n = 21` (`a(21) = 21`), with no use of `S_m` at all.

The earlier batch's sieve went to `10^8` with the same answer, which is consistent.

## 5. What is still open

* **`a, b ≥ 2` is untouched.** Expanding `S_a(p) = (a+1)p^a + U` and `S_b(q) = (b+1)q^b + V` in (E)
  gives the exact identity

  ```
  (a+1) p^a V + (b+1) q^b U + U V = p^a q^b ,        U = S_{a−1}(p), V = S_{b−1}(q),
  ```

  hence, after dividing by `p^{a−1}q^{b−1}` and using `U ≥ a p^{a−1}`, `V ≥ b q^{b−1}`,

  ```
  (a+1) b p + (b+1) a q + a b  ≤  p q .                                (G)
  ```

  `(G)` is necessary but not contradictory: at `a = b = 2` it is `6p + 6q + 4 ≤ pq`, which fails for
  small `p, q` and holds for large ones. Note the sharpness at the known solution: at `a = b = 1` the
  same chain is `2p + 2q + 1 ≤ pq`, and `p = 3, q = 7` gives `21 = 21` — equality. So `(G)` is the
  right shape and is exactly tight on `21`, which is why it is worth recording and not yet a proof.
* **`a > 2000`** in the exponent-one family. The window is finite for each `a`, so a larger run is a
  matter of time, not of a new idea; the cost here grows like `a²/log a` big-integer operations.
* The case `b ≥ 2, a = 1` is *not* a separate family: `n = p q^b` with `p < q` is the same equation
  as `n = q^b p`, i.e. the exponent-one prime may be either the smaller or the larger prime, and the
  search above covers both (`q` is not assumed larger than `p`).

## 6. Reproduce

```sh
python3 a245211/hunt.py 2000        # the exponent-one family, a <= 2000: only n = 21, ~2 min
python3 a245211/verify.py 3000000    # equivalence grid + divisor sieve, ~7 s
```

## 7. What is not claimed

* This does **not** prove A245211. It removes nothing from `a, b ≥ 2` and leaves `a > 2000` unsearched.
* `(G)` is a necessary condition, not a contradiction; it is recorded because it is exact and tight at
  `21`, not because it closes the case.
* The search bound `p ≤ 6a+2` and the lower bound `p ≥ 2a+2` are proved here; the first pass's
  `p ≤ 2a+3` was wrong and is documented above rather than quietly replaced.
