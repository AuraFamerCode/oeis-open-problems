### Describe the misformalization

`FormalConjectures/OEIS/238281.lean`, theorem `conjecture_2`:

https://github.com/google-deepmind/formal-conjectures/blob/main/FormalConjectures/OEIS/238281.lean

```lean
theorem conjecture_2 (n : ℕ) (hn : 1 < n) (h8 : n ≠ 8) :
    ∃ k : ℕ, 0 < k ∧ k < n ∧ (2 * k + 1).Prime ∧
      Nat.primeCounting (k * n) - Nat.primeCounting ((k - 1) * n) =
      Nat.primeCounting ((k + 1) * n) - Nat.primeCounting (k * n)
```

The statement is **false**: it fails at `n = 14` and at `n = 286`.

The definition of `a` in the same file is fine — it reproduces the OEIS data line `a(1..80)`
exactly — so this is not a problem with the sequence, only with `conjecture_2`.

### Trivial proof/disproof

`n = 14` is a counterexample, and the disproof is a table of 15 interval counts. Write

`f(j) = π(14j) − π(14(j−1))`, the number of primes in `(14(j−1), 14j]`. Then

```
j :   1   2   3   4   5   6   7   8   9  10  11  12  13  14  15
f :   6   3   4   3   3   4   2   4   1   4   2   3   3   2   2
```

The hypothesis `Nat.primeCounting (k * n) - Nat.primeCounting ((k - 1) * n) =
Nat.primeCounting ((k + 1) * n) - Nat.primeCounting (k * n)` is `f(k) = f(k+1)`. For
`0 < k < 14` the only equalities are at `k = 4` and `k = 12`:

```
f(4)  = π(56) − π(42)  = 16 − 13 = 3 = f(5)  = π(70) − π(56)  = 19 − 16
f(12) = π(168) − π(154) = 39 − 36 = 3 = f(13) = π(182) − π(168) = 42 − 39
```

and both are excluded by the conjunct `(2 * k + 1).Prime`:

```
2·4 + 1 = 9 = 3²        2·12 + 1 = 25 = 5²
```

`14 ≠ 8`, so the negation of `conjecture_2` holds at `n = 14`:

```lean
example : ¬ ∀ n : ℕ, 1 < n → n ≠ 8 →
    ∃ k : ℕ, 0 < k ∧ k < n ∧ (2 * k + 1).Prime ∧
      Nat.primeCounting (k * n) - Nat.primeCounting ((k - 1) * n) =
      Nat.primeCounting ((k + 1) * n) - Nat.primeCounting (k * n) := by
  intro h
  obtain ⟨k, hk0, hk14, hpr, heq⟩ := h 14 (by norm_num) (by norm_num)
  -- k ∈ {4, 12}, so 2k+1 ∈ {9, 25}, neither prime
  sorry
```

(I have not run this in the project; the 15 interval counts above are the whole content, and the
finite case check `k = 1..13` can be closed by `decide` once `Nat.primeCounting` is available at
those arguments. The same computation at the external checkpoint `n = 286` gives 15 equalities,
every one of them with composite `2k+1`.)

### Suggested fix

The interval indices are shifted by one. `a(n)` counts the `k` for which the pairs
`(k*n, (k+1)*n)` and `((k+1)*n, (k+2)*n)` agree; the conjecture, as written in OEIS and here,
names `((k-1)*n, k*n)` and `(k*n, (k+1)*n)` instead. With the pairs shifted to match `a`:

```lean
theorem conjecture_2 (n : ℕ) (hn : 1 < n) (h8 : n ≠ 8) :
    ∃ k : ℕ, 0 < k ∧ k < n ∧ (2 * k + 1).Prime ∧
      Nat.primeCounting ((k + 1) * n) - Nat.primeCounting (k * n) =
      Nat.primeCounting ((k + 2) * n) - Nat.primeCounting ((k + 1) * n)
```

With this reading the only `n ≤ 6000` for which no such `k` exists is `n = 8` — the single
exception the statement already carries. So the fix is one shift, and it makes the stated exemption
exactly right, which is strong evidence that this is the intended reading.

Note the file's own comment about open versus half-open intervals at `n = 2` is correct and
unrelated: at `n = 14` the two interval conventions coincide (14k is never prime for `k ≥ 1`), so
this counterexample survives either convention.

### Additional context

Verified three independent ways (C bit-sieve; Python bytearray sieve; Python trial division with no
sieve at all), and `a(1..80)` matches the OEIS data line exactly, so the definitions used are the
file's own. The reproduction is at
`oeis-open-problems/a238281/` (`report.md`, `screen.c`, `shifted.py`, `trial_div_check.py`).

Secondary checks in the same run, not refuted: `a(n) > 0` for `1 < n ≤ 30000` (this file's
`conjecture_1`), and `conjecture_3` (the 4-term arithmetic progression claim) for `5 ≤ n ≤ 3000`.

### Choose either option

- [ ] I plan on working on this issue
- [x] This issue is up for grabs: I would like to see this misformalization fixed by somebody else
