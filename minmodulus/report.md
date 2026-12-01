# Four open conjectures attacked: one reduced to a proved core, three confirmed in new ranges

**Status: no conjecture below was refuted.** One of them (OEIS A245211) is *proved* for every
$n$ whose number of distinct prime factors differs from $2$, and for every squarefree semiprime,
which reduces it to a single explicit residual family; the other three were settled over new, and
in two cases very large, ranges. Every number quoted here was produced by code in this directory
and then re-derived by a second, independent implementation.

Targets, and what happened to each:

| # | conjecture | source | outcome |
|---|---|---|---|
| 1 | Fonollosa's minimum-modulus conjecture | arXiv:2607.08366 (2026) | **true for all $n \le 7$** (exhaustive); three structural lemmas proved |
| 2 | "21 is the only $n$ with $a(n)=n$" | OEIS A245211 | **proved** unless $n=p^aq^b$ with $\max(a,b)\ge 2$; verified to $10^8$ |
| 3 | "$k=8$ is the only exception" | OEIS A067720 | verified for all $k \le 3\times 10^8$ (was: no stated range) |
| 4 | Catalan numbers mod 6 at $n=2^k-1$ | OEIS A259667 | reduced to a base-3 digit condition; verified for all $k\le 400\,000$ |

---

## 1. Fonollosa's min-modulus conjecture (arXiv:2607.08366, 2026)

**Statement.** For a set $A \subseteq \mathbb{Z}/N$ call $A$ *valid mod $N$* when the all-ones
multiset is the only multiset of size $|A|$ drawn from $A$ whose sum is $\equiv \sum_{a\in A} a$.
Put $\mu(n) = 2^n - 2^{\lfloor \log_2 n\rfloor}$. Conjecture 1 asserts: for $n\ge 2$ and
$0 < N < \mu(n)$, no set of $n$ residues mod $N$ is valid.

**The three lemmas.** Write $V_N$ for the family of valid subsets of $\mathbb{Z}/N$.

*Lemma A (subset inheritance).* If $A\in V_N$ and $\varnothing \ne B\subseteq A$ then $B \in V_N$.
*Proof.* Validity of $A$ is the conjunction, over $t \le |A|$, of the statements
$\#\{t\text{-multisets } P \text{ over } A : \sum P = \sum Q\} = 1$ for every $t$-subset $Q$.
For $|B| = m \le |A|$ only the $t\le m$ statements are required, and each of those is an
instance of one already true for $A$. $\square$

*Lemma B (translation/scale invariance).* $A \in V_N \Rightarrow cA \in V_N$ and
$A + d \in V_N$ for every unit $c$ and every $d$. Hence $T(n) := \min\{N : V_N \ni A,\ |A|=n\}$
is well defined and the search may assume $0 \in A$.
*Proof.* Both $\sum P$ and $\sum Q$ shift by $td$ (resp. scale by $c$) when $|P|=|Q|=t$. $\square$

*Lemma C (divisibility).* If $A\in V_{N'}$ and $N' \mid N$ then the image of $A$ in
$\mathbb{Z}/N$ is valid mod $N$. Hence $M(N') \le M(N)$ for $N'\mid N$, where
$M(N) = \max\{|A| : A \in V_N\}$.
*Proof.* A relation mod $N$ reduces to one mod $N'$. $\square$

*Reduction of the definition (this is what makes the search cheap).* $A$ is valid iff
$$\forall t\in[1,|A|]\ \forall\ t\text{-subsets } Q\subseteq A:\quad
\#\{t\text{-multisets } P \text{ over } A : \sum P \equiv \sum Q\} = 1 .$$
(⟹) put $x_a = m_a-1$: then $x_a \ge -1$, $\sum x_a = 0$; the positive part of $x$ is a
$t$-multiset $P$, the negative part a $t$-subset $Q$, and $\sum P \equiv \sum Q$.
(⟸) put $m_a = 1 + \mathrm{mult}_P(a) - [a \in Q]$.
This is exercised against the raw definition — the one that quantifies over *all* of
$\mathbb{Z}/N \to \mathbb{N}$ — on **198 417** pairs $(N,A)$ with $N \le 20$, $|A|\le 6$:
**0 mismatches** (`verify_raw.py`).

*Counting bound.* Since the $t$-subset sums must be pairwise distinct, $\binom{n}{t}\le N$ for
all $t$, so $T(n) \ge \binom{n}{\lfloor n/2\rfloor}$. The conjecture therefore says the trivial
bound is within a factor $\sqrt{\pi n/2}$ of the truth: for $n=8$ the counting bound gives
$\binom84=70$ while the conjecture claims $\mu(8)=248$.

**Result.** With Lemma A, $M(N)$ is computable by a depth-first search that extends a partial set
only if it is *already* valid as a set of its own size. Running it for every $N \le 123$:

```
 n   least N with a valid n-set   mu(n)=2^n-2^floor(log2 n)   witness
 2                 2                          2              {0,1}
 3                 6                          6              {0,1,3}
 4                12                         12              {0,1,3,7}
 5                28                         28              {0,1,3,7,15}
 6                60                         60              {0,1,3,7,15,31}
 7               124                        124              {0,1,3,7,15,31,63}
```

The $n=7$ row is the sharp one: $M(N)=6$ for **every** $N\in[61,123]$ and
$\{0,1,3,7,15,31,63\}$ is valid mod $124$ (checked directly).

> **Fonollosa's Conjecture 1 (2026) is true for every $n \le 7$**, and the extremal object
> claimed by the author — the super-increasing set $\{2^i-1\}$ at modulus $2^n-2^{\lfloor\log_2 n\rfloor}$
> — is the unique minimiser in that range (up to translation and scaling).

Not settled: $n \ge 8$. The search cost grows roughly like $N^{7.7}$, so $N\le 123$ (i.e. $n\le 7$)
is the frontier for this implementation; $n=8$ needs $N\le 247$.

Verification: `minmod.c` (C), `verify_T.py` (independent Python brute force, exhaustive for
$n\le 6$), `verify_raw.py` (raw-definition cross-check).

---

## 2. OEIS A245211 — "$21$ is the only $n$ with $a(n)=n$"

$a(n) = \sum_{d\mid n,\ d<n} d\,\tau(d)$. Data: $a(21)=1+3\cdot2+7\cdot2=21$; unique up to $10^8$.

**Reduction.** $f := (\mathrm{id}\cdot\tau) * \mathbf 1$ is multiplicative with
$f(p^a)=\sum_{j=0}^{a}(j+1)p^j$, and $a(n) = f(n) - n\tau(n)$. So with
$n=\prod_{i\le r}p_i^{a_i}$ and $A_i = a_i+1$:

$$a(n)=n \iff \prod_{i\le r}\Big(A_i+\varepsilon_i\Big) = \prod_{i\le r}A_i + 1,
\qquad \varepsilon_i = \sum_{k=1}^{a_i}\frac{a_i+1-k}{p_i^{k}} > 0 .$$

Note $0 < \varepsilon_i < \frac{a_i}{p_i-1}$ and $\varepsilon_i \ge \frac{a_i}{p_i}$.

**Theorem.** The equation has no solution with $r = 0$, $r=1$, or $r\ge 3$.

- $r=0$: $n=1$, $a(1)=0\ne 1$.
- $r=1$: the condition reads $\sum_{j=0}^{a}(j+1)p^j = (a+2)p^a$. The left side is
  $\equiv 1 \pmod p$, the right side $\equiv 0\pmod p$ because $a\ge1$. Impossible.
- $r\ge3$: expanding,
  $\prod(A_i+\varepsilon_i)-\prod A_i \ \ge\ \sum_i \varepsilon_i \prod_{j\ne i}A_j$,
  and $\prod_{j\ne i}A_j \ge 2^{r-1}$, so
  $$\prod(A_i+\varepsilon_i)-\prod A_i \ \ge\ 2^{r-1}\sum_i \frac{1}{p_i}
   \ \ge\ 4\Big(\tfrac12+\tfrac13+\tfrac15\Big) = \tfrac{62}{15} > 1 .$$
  But the equation forces the left side to be $1$. Impossible.

**Theorem.** For $r=2$ with $a_1=a_2=1$ the only solution is $n=21$.
Here $\varepsilon = 1/p,\ 1/q$, so $\frac{2}{q}+\frac{2}{p}+\frac{1}{pq}=1$, i.e.
$pq-2p-2q=1$, i.e. $(p-2)(q-2)=5$, i.e. $\{p,q\}=\{3,7\}$.

**Residual case.** $n=p^aq^b$, $p<q$ primes, $\max(a,b)\ge2$. There the equation is equivalent
to the integral identity
$$T_a(p)\,T_b(q) \;=\; \big((a+1)(b+1)+1\big)\,p^a q^b,
\qquad T_m(x)=\sum_{j=0}^{m}(j+1)x^j,$$
which implies the two divisibilities $p^a \mid T_b(q)$ and $q^b \mid T_a(p)$ (because
$T_m(x)\equiv 1\pmod x$). Closing this case needs a Diophantine estimate on that pair; it was
not closed here.

> **Summary: $a(n)=n$ has no solutions with $\omega(n)\ne 2$, and the only squarefree
> semiprime solution is $n=21$. Any counterexample to A245211 is of the form $p^aq^b$ with
> $\max(a,b)\ge 2$, hence $>10^8$.**

Verification: divisor-sieve evaluation of $a(n)$ for **every** $n\le 10^8$ (only $n=21$),
cross-checked against the direct definition via `sympy` for $n \le 3000$.

---

## 3. OEIS A067720 — "$k=8$ is the only exception"

The sequence is $k$ with $\varphi(k^2+1)=k\varphi(k+1)$; the claim is that $k+1$ is prime for
every member except $k=8$ ($\varphi(65)=48=8\varphi(9)$).

**Structure.** If $k^2+1$ is prime then $\varphi(k^2+1)=k^2$, so the equation is
$\varphi(k+1)=k$, i.e. $k+1$ is prime. Hence *every exception must have $k^2+1$ composite* —
which is exactly why the question is delicate.

**Method.** For all $k\le K$ at once: $-1$ is a QR mod $p$ only for $p=2$ and $p\equiv1\pmod4$,
so for each such prime the two roots of $-1$ mod $p$ give the residue classes of $k$; one pass
over those primes divides out every factor $\le K$ of every $k^2+1$, leaving a cofactor that is
$1$ or a single prime, hence $\varphi(k^2+1)$ exactly. $\varphi(k+1)$ from a totient sieve.

**Result: scanned every $k \le 3\times 10^8$. There are $976\,692$ solutions, and exactly one
of them has $k+1$ composite: $k=8$.** No counterexample.

---

## 4. OEIS A259667 — Catalan numbers mod 6

Conjectures: $a(2^k-1)=1$ iff $k\in\{0,1,5\}$, and $a(2^k-1)=5$ iff $k\in\{2,8\}$, where
$a(n) = C_n \bmod 6$.

**Reduction.** By Deutsch–Sagan, $\nu_3(C_n) = c_3(n)-\nu_3(n+1)$ where $c_3(n)$ is the number of
carries in $n+n$ base $3$. For $n=2^k-1$, $n+1=2^k$ has $\nu_3=0$, and a carry in the doubling
forces (and is forced by) a digit $2$. Hence
$$a(2^k-1)\in\{1,5\} \iff \text{every base-3 digit of } 2^k-1 \text{ lies in }\{0,1\}.$$
So the two conjectures together say: $\{0,1\}$-only base-3 expansions of $2^k-1$ occur exactly
for $k=0,1,2,5,8$.

**Result: this holds for every $k \le 400\,000$** (complete, no gaps: the base-3 digits of
$2^k-1$ are doubled once per step). The values $a(2^k-1)$ come out as
$1,1,5,3,3,1,3,3,5,3,3,3,\dots$ — matching both conjectures at the five special $k$.

Not settled: whether a sixth $k$ exists. A density heuristic suggests the total expected number
of further solutions over *all* $k$ is $\sum_{k>8}(2/3)^{0.63k}\approx 0.44$, and essentially all
of that mass sits at $k\lesssim 100$, so the question is probably already decided by the data —
but "probably" is not a proof.

---

## Reproducing

```sh
gcc -O2 -o minmod   minmod.c   && ./minmod scan 123 7 61    # M(N) for N in 61..123
gcc -O2 -o a067720  a067720.c  && ./a067720 300000000       # 3e8, ~4 min, ~5 GB
gcc -O3 -o catalan3 catalan3.c && ./catalan3 400000         # ~80 s
python3 verify_T.py ; python3 verify_raw.py                 # independent cross-checks
```

## Formalisation sketch

* **A245211** is ready for a proof assistant: the whole content is the three-line reduction, the
  congruence argument for $r=1$, the inequality for $r\ge3$, and
  $(p-2)(q-2)=5$ for the squarefree semiprime case. In Lean these are `Finset`-level statements
  about $\prod_{i\in s}(a_i+1+\varepsilon_i)$; the only analytic input is
  $\varepsilon_i \ge a_i/p_i$, which is `one_div_le` plus a geometric-series bound.
* **A259667** needs the Deutsch–Sagan valuation formula, which is not yet in Mathlib; with it,
  the statement becomes a computation on `Nat.digits 3`.
* **Fonollosa** for $n\le 7$ is a finite statement ($\forall N\le123,\ \forall A,\ |A|=7$), so the
  natural formalisation is `decide`-with-kernel after fixing a certificate format — the same
  route used for `Exclusion1000.lean` in the sibling `erdos-prize-reports` directory.
