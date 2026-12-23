#!/usr/bin/env python3
"""Independent certificate check for Erdos #693 tables.
For each line "n a s" of a table for exponent k, check by direct divisor search that
  * s and s+a lie in [n, n^k] and each has a divisor d with n < d < 2n;
  * no integer strictly between s and s+a has such a divisor.
This proves the maximal gap is >= a (the sieve gives equality).  Usage: check_endpoints.py K FILE"""
import sys
from math import isqrt
PR = []
def primes_upto(m):
    s = bytearray([1])*(m+1); s[0:2] = b"\0\0"
    for i in range(2, isqrt(m)+1):
        if s[i]: s[i*i::i] = bytearray(len(s[i*i::i]))
    return [i for i in range(m+1) if s[i]]
def divisors(b):
    f = []; x = b
    for p in PR:
        if p*p > x: break
        if x % p == 0:
            e = 0
            while x % p == 0: x //= p; e += 1
            f.append((p, e))
    if x > 1: f.append((x, 1))
    ds = [1]
    for p, e in f: ds = [d*p**i for d in ds for i in range(e+1)]
    return ds
def has_div(b, n):
    # is there d with n < d < 2n and d | b ?  (full divisor list from trial-division factorisation)
    return any(n < d < 2*n for d in divisors(b))
K = int(sys.argv[1]); bad = 0; cnt = 0
PR = primes_upto(10**5 + 10)   # enough for b <= 10^10
for line in open(sys.argv[2]):
    n, a, s = map(int, line.split())
    if n < 2: continue
    e = s + a; hi = n**K
    ok = n <= s < e <= hi and has_div(s, n) and has_div(e, n) and not any(has_div(b, n) for b in range(s+1, e))
    cnt += 1
    if not ok: bad += 1; print("FAIL", n, a, s)
print(f"k={K}: {cnt} rows checked, {bad} failures")
