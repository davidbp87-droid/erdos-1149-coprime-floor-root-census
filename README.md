# Erdős #1149 — exact census for α=1/3, 1/4, 1/5

**Result (finite partial, not a new solution).** Exact values of
C_α(N) = #{1≤n≤N : gcd(n,⌊n^α⌋)=1} at every N=10^k up to

- α=1/3, N=10^21: C = 607927113077485580116 (deviation from 6/π²: +1.122e-08)
- α=1/4, N=10^28: C = 6079271168165459538702397975 (dev +1.496e-08)
- α=1/5, N=10^35: C = 60792712055492604401027000496249536 (dev +1.870e-08)

Full table (all powers of ten), ratios, deviations, sampled block
counts and FNV-1a64 hashes of the per-block count streams:
`census.log` (hashes e87e5829653f2c79 / 21e45fb230944958 /
e0210ac0d5ad6714 for p=3/4/5).

The density 6/π² for every non-integer α>0 was already proved by
Bergelson–Richter (2017, arXiv:1611.08044); a Lean formalisation was
registered Dec 2026 (Palomar PALOMAR-2026-12-22-000092, declared, not
rechecked here). This package adds exact finite counts for exponents
α<1/2 only; it does not reprove the theorem, is not a complete
solution, and claims no prize (#1149 has no prize in the sources
checked). The author's earlier census (Erdős Problem a Day 908ovm,
VERIFIED 26 Dec 2026) covered α=1/2, 3/2 to 10^9 and α=5/2 to
50,859,008; those exponents are not recomputed here.

## Method

For α=1/p (p=3,4,5), ⌊n^{1/p}⌋=t iff t^p≤n<(t+1)^p. On each block
[t^p,(t+1)^p−1] (t≤10^7) the count of n coprime to t is computed
exactly by Möbius inversion over the distinct prime factors of t
(smallest-prime-factor sieve): Σ_{d|rad(t)} μ(d)(⌊R/d⌋−⌊(L−1)/d⌋).
Checkpoints N=10^k inside a block use the same formula with R=N.
All arithmetic is exact in unsigned __int128 (N≤10^35<2^127);
floating point is used only for the printed ratio/deviation.
Run: `nice -n 10 ./census1149 10000000` (~23s wall on a shared
machine; per-p times in log).

## Verification (adversarial second implementation)

`verify.py` uses no Möbius subsets:
1. direct gcd(n,⌊n^{1/p}⌋) brute force n≤200000, checkpoints
   10^1..10^5 for each p (6043/6227/6167 at 10^4);
2. periodic-φ method #{n≤X:gcd(n,t)=1}=(X//t)φ(t)+#{1≤r≤X mod t:
   gcd(r,t)=1} summed over blocks, reproducing checkpoints
   α=1/3 N=10^9 (608323534), α=1/4 N=10^12 (608456769695),
   α=1/5 N=10^15 (608589425221826);
3. all 12 sampled large blocks in `census.log` (t=720720, 999983,
   9999999, 10000000 for each p) recomputed by the periodic method
   with φ by trial division;
4. negative controls (tampered count, wrong exponent) rejected.
`verification.log`: ALL CHECKS PASS. Clean-copy `./run.sh` rebuilds,
reruns the census at Tmax=10000, diffs checkpoints against
`census.log`, and runs `verify.py` (see `clean_copy.log`).

## Novelty check (2026-12-28, before computing and repeated before publishing)

EPAD: only the author's own 908ovm (α≥1/2). OEIS: term/description
searches (e.g. 616, 6043) located no matching sequence, b-file or
Links entry for these counts. Zenodo/DataCite searches by problem
number located no #1149 census record (Yi Yu survey 24762577 covers
#1056–1209 in range; inclusion of #1149 unconfirmed, declared).
teorth/web: Bergelson–Richter theorem and Dec-2026 Lean
formalisation, no α<1/2 table located. These are dated negative
searches, not a priority proof.

## Reproduce

```
./run.sh
gcc -O2 -o census1149 census1149.c -lm
nice -n 10 ./census1149 10000000 > census.log
python3 verify.py
```

Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
AI disclosure: Muse (Meta) Spark 1.3 carried out the computation and
writing; David authorised the submission and did not personally
check the mathematics; no peer review.
