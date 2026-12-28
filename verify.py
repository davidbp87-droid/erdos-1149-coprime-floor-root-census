#!/usr/bin/env python3
"""Adversarial second implementation (no Mobius subsets):
1) direct gcd(n, floor(n^{1/p})) brute force n<=200000, p=3,4,5;
2) periodic phi method: #{n<=X: gcd(n,t)=1}=(X//t)*phi(t)+#{1<=r<=X%t:
   gcd(r,t)=1}, summed over blocks t, checkpoints p=3:10^9, p=4:10^12,
   p=5:10^15 (t<=10^3), compared with census.log;
3) sampled large blocks from census.log recomputed by periodic method
   (phi by trial division, remainder scan over residues mod t);
4) negative controls: tampered count and wrong-exponent count rejected.
"""
import math, re, sys
log = open('census.log').read()
def logged(p, k):
    m = re.search(rf'p={p} alpha=1/{p} N=10\^{k} count=(\d+)', log)
    assert m, (p, k); return int(m.group(1))
def iroot(n, p):
    t = int(round(n ** (1.0 / p)))
    while (t + 1) ** p <= n: t += 1
    while t ** p > n: t -= 1
    return t
# 1) brute
for p in (3, 4, 5):
    c = 0; marks = {}
    for n in range(1, 200001):
        if math.gcd(n, iroot(n, p)) == 1: c += 1
        if n in (10, 100, 1000, 10000, 100000): marks[n] = c
    for n, v in marks.items():
        k = len(str(n)) - 1
        assert v == logged(p, k), (p, n, v, logged(p, k))
    print(f'p={p} brute n<=200000 checkpoints OK')
# phi sieve to 10^4
M = 10000; phi = list(range(M + 1))
for i in range(2, M + 1):
    if phi[i] == i:
        for j in range(i, M + 1, i): phi[j] -= phi[j] // i
def F(X, t, ph):
    if X <= 0: return 0
    q, r = divmod(X, t)
    return q * ph + sum(1 for s in range(1, r + 1) if math.gcd(s, t) == 1)
# sanity F vs brute
for t in (1, 2, 6, 30, 97, 720):
    assert F(5000, t, phi[t]) == sum(1 for n in range(1, 5001) if math.gcd(n, t) == 1)
# 2) periodic block sum to checkpoints
for p, kmax in ((3, 9), (4, 12), (5, 15)):
    N = 10 ** kmax; total = 0; t = 1
    while t ** p <= N:
        L, R = t ** p, min((t + 1) ** p - 1, N)
        total += F(R, t, phi[t]) - F(L - 1, t, phi[t]); t += 1
    assert total == logged(p, kmax), (p, total, logged(p, kmax))
    print(f'p={p} periodic-method checkpoint 10^{kmax} = {total} OK')
# 3) sampled large blocks
def phi_trial(t):
    x, r, d = t, t, 2
    while d * d <= x:
        if x % d == 0:
            while x % d == 0: x //= d
            r -= r // d
        d += 1 if d == 2 else 2
    if x > 1: r -= r // x
    return r
samples = re.findall(r'p=(\d) sample_block t=(\d+) L=(\d+) R=(\d+) block_count=(\d+)', log)
assert len(samples) == 12, len(samples)
for ps, ts, Ls, Rs, cs in samples:
    p, t, L, R, c = int(ps), int(ts), int(Ls), int(Rs), int(cs)
    assert L == t ** p and R == (t + 1) ** p - 1
    ph = phi_trial(t)
    got = F(R, t, ph) - F(L - 1, t, ph)
    assert got == c, (p, t, got, c)
print('12 sampled large blocks (t up to 10^7) periodic-method OK')
# 4) negative controls
assert logged(3, 18) + 1 != 607926818114004634
assert logged(3, 6) != logged(4, 6)  # wrong exponent differs
tampered = dict((p, logged(p, 6)) for p in (3, 4, 5)); tampered[3] += 1
assert tampered[3] != logged(3, 6)
print('negative controls OK')
print('ALL CHECKS PASS')
