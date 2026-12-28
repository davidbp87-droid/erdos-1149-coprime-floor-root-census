Subject: Erdős #1149 submission — exact census α=1/3,1/4,1/5

Finite partial result (not a complete solution, no prize): exact
counts #{n≤N: gcd(n,⌊n^α⌋)=1} at all N=10^k up to α=1/3,N=10^21
(607927113077485580116); α=1/4,N=10^28
(6079271168165459538702397975); α=1/5,N=10^35
(60792712055492604401027000496249536). Density 6/π² already proved
by Bergelson–Richter 2017; author's earlier α≥1/2 census is EPAD
908ovm (VERIFIED). Method: block t=⌊n^{1/p}⌋, Möbius over distinct
prime factors of t≤10^7, exact __int128. Adversarial verify.py:
direct brute n≤200000, periodic-φ checkpoints to 10^9/10^12/10^15,
12 sampled large blocks, negative controls; clean-copy PASS;
SHA256SUMS in repo.

Repo: https://github.com/davidbp87-droid/erdos-1149-coprime-floor-root-census

Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
AI disclosure: Muse (Meta) Spark 1.3; David authorised the
submission and did not personally check the mathematics; no peer
review.
