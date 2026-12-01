/-
# OEIS A092243 — prime-gap "tug of war" (kernel-checked fragment)

`a(n)` is the score at stage `n`: the score is `0` at `n = 1`, and at stage `k > 1` it goes
`+1` if the `k`-th prime gap is greater than the `(k-1)`-st, `-1` if smaller, `0` if equal
(Joseph L. Pe, 2002; sequence A092243, step sequence A079054).

This file is Lean 4 **core only** — no Mathlib. It defines the score with the same indexing as
`FormalConjectures/OEIS/92243.lean` and kernel-checks its agreement with the published OEIS data
(first 105 terms) and one larger value, `a(1000) = 20`.

It deliberately does **not** kernel-check the witness `a(261150) = 1` for Question 1 of the entry:
that needs the 261150 primes below 3666539, which is out of reach for `decide` at this scale. The
witness is certified by the C scan and the two Python checks in this repository instead.
-/

namespace TugOfWar

/-- `sgnSub a b` is `sign (b - a)`, the increment used by A092243: `+1` when the gap grew,
`-1` when it shrank, `0` when it stayed the same. -/
def sgnSub (a b : Nat) : Int :=
  if a < b then (1 : Int) else if a = b then (0 : Int) else -1

/-- Trial-division primality test; correct for `n ≤ 10200`, since a composite there has a
factor at most `100`. -/
def isPrimeTrial (n : Nat) : Bool :=
  if n < 2 then false
  else
    (List.range 99).all (fun i =>
      let d := i + 2
      if d * d > n then true else decide (n % d ≠ 0))

/-- The primes below `N`, in increasing order. -/
def primesBelow (N : Nat) : List Nat := (List.range N).filter isPrimeTrial

/-- Consecutive differences of an increasing list. -/
def gapsOf : List Nat → List Nat
  | [] => []
  | [_] => []
  | a :: b :: t => (b - a) :: gapsOf (b :: t)

/-- `sign (gap (k+1) - gap k)` for `k = 1, 2, …`. -/
def stepsOf : List Nat → List Int
  | [] => []
  | [_] => []
  | a :: b :: t => sgnSub a b :: stepsOf (b :: t)

/-- Running partial sums. -/
def scanl (f : Int → Int → Int) : Int → List Int → List Int
  | _, [] => []
  | acc, x :: t => f acc x :: scanl f (f acc x) t

/-- `scores N` lists `a(1), a(2), …` computed from the primes below `N`. The score at
`n = 1` is `0` by definition, and the `k`-th entry of the scan is `sum` of the first `k`
steps, i.e. `a(k+1)`. -/
def scores (N : Nat) : List Int :=
  0 :: scanl (fun acc s => acc + s) 0 (stepsOf (gapsOf (primesBelow N)))

/-- The first 105 terms of A092243, as published in OEIS. -/
def oeisFirst105 : List Int :=
  [0,1,1,2,1,2,1,2,3,2,3,2,1,2,3,3,2,3,2,1,2,1,2,3,2,1,2,1,2,3,2,3,2,3,2,3,3,2,3,3,
   2,3,2,3,2,3,3,2,1,2,3,2,3,2,2,2,1,2,1,0,1,2,1,0,1,2,1,2,1,2,3,4,3,3,2,3,4,3,4,5,
   4,5,4,5,4,5,6,5,4,5,6,5,4,5,4,5,6,5,6,5,6,5,5,4,5]

set_option maxRecDepth 200000 in
set_option maxHeartbeats 4000000 in
/-- Kernel check: the definition reproduces the published OEIS data term by term. -/
theorem oeis_prefix : (scores 600).take 105 = oeisFirst105 := by
  decide +kernel

set_option maxRecDepth 200000 in
set_option maxHeartbeats 4000000 in
/-- Kernel check: `a(1000) = 20` (the independent NumPy scan also reports `a(1000) = 20`). -/
theorem a_1000 : ((scores 8000).drop 999).head? = some 20 := by
  decide +kernel

end TugOfWar
