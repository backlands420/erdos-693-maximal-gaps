#!/usr/bin/env python3
"""Print record values (first n where a_k(n) increases) and a_k(n)/log(n)^2 statistics. Usage: records.py FILE [FILE...]"""
import sys, math
rows = {}
for f in sys.argv[1:]:
    for l in open(f):
        n, a, s = map(int, l.split()); rows[n] = (a, s)
rec = 0
print("| n | a(n) | first gap starts at | a/log²n |"); print("|---|---|---|---|")
for n in sorted(rows):
    a, s = rows[n]
    if a > rec:
        rec = a; print(f"| {n} | {a} | {s} | {a/math.log(n)**2:.3f} |")
ns = [n for n in rows if n >= 100]
if ns:
    m = max(ns, key=lambda n: rows[n][0]/math.log(n)**2)
    print(f"max a/log²n over n>=100: {rows[m][0]/math.log(m)**2:.3f} at n={m}; n range {min(rows)}..{max(rows)}")
