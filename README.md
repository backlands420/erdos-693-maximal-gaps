# Erdős Problem #693: exact maximal gaps for k = 3 (n ≤ 1500), k = 4 (n ≤ 300), k = 5 (n ≤ 100) and k = 2 (n ≤ 25000)

**What this is:** exact finite tables, computer-assisted. Nothing here proves or disproves the polylogarithmic bound asked for in #693.

## The problem

For k ≥ 2 and n ≥ 2 let B_{n,k} be the set of integers b with n ≤ b ≤ n^k that have a divisor d with n < d < 2n. Let a_k(n) be the largest difference between consecutive elements of B_{n,k}, and s_k(n) the smaller element of the first consecutive pair with that difference. Erdős asked whether a_k(n) ≤ (log n)^{O(1)}, with the exponent independent of k, once n is large enough in terms of k.

Because B_{n,k} is an initial segment of B_{n,k+1}, a_k(n) ≤ a_{k+1}(n) for every n. So tables for larger k are the more demanding test of a k-independent exponent.

## What was known (exact values)

| k | published range | source |
|---|---|---|
| 2 | n ≤ 1000 | OEIS A391118 (b-file) |
| 2 | n ≤ 22930 (10001–22930 not independently checked) | GitHub chy4pro/erdos-693-divisor-gaps (Sept 2026) |
| 2 | n ≤ 2000 | erdosproblemaday.com working report on #693 (July 2026) |
| 3 | n ≤ 600 | chy4pro (n ≤ 300 also in the erdosproblemaday report) |
| 4 | n ≤ 100 | erdosproblemaday report |
| 5 | none found | |

## New exact values

| k | new range | file |
|---|---|---|
| 3 | 601 ≤ n ≤ 1500 | `data/k3_n601-1500.txt` |
| 4 | 101 ≤ n ≤ 300 | `data/k4_n2-300.txt` |
| 5 | 2 ≤ n ≤ 100 | `data/k5_n2-100.txt` |
| 2 | 22931 ≤ n ≤ 25000 | `data/k2_n22931-25000.txt` |

Each line is `n a_k(n) s_k(n)`.

### Record values (first n at which a_k(n) exceeds all earlier values)

**k = 3**, continuing chy4pro's list (whose last record was a₃(494) = 33):

| n | a₃(n) | first gap starts at | a/log²n |
|---|---|---|---|
| 608 | 36 | 92483482 | 0.876 |
| 637 | 37 | 92483481 | 0.888 |
| 879 | 40 | 678797420 | 0.870 |
| 957 | 41 | 1888132 | 0.870 |
| 1425 | 44 | 4803656 | 0.834 |

**k = 4** (the records for n ≤ 85 repeat the erdosproblemaday table; its maximum for n ≤ 100 is 27):

| n | a₄(n) | first gap starts at | a/log²n |
|---|---|---|---|
| 85 | 27 | 25744965 | 1.368 |
| 110 | 28 | 105328512 | 1.267 |
| 113 | 30 | 143443875 | 1.342 |
| 131 | 31 | 190950155 | 1.304 |
| 157 | 32 | 167405316 | 1.252 |
| 183 | 34 | 933055305 | 1.253 |
| 242 | 35 | 3376401756 | 1.162 |
| 252 | 36 | 1300830534 | 1.177 |
| 271 | 37 | 1221451728 | 1.179 |

**k = 5** (new; n ≥ 10. every record from n = 13 on, and the one at n = 10, starts above n⁴, so these gaps do not exist in the k = 4 range):

| n | a₅(n) | first gap starts at | a/log²n |
|---|---|---|---|
| 10 | 11 | 36960 | 2.075 |
| 11 | 12 | 5460 | 2.087 |
| 13 | 14 | 267106 | 2.128 |
| 14 | 15 | 473025 | 2.154 |
| 17 | 16 | 1408682 | 1.993 |
| 19 | 18 | 1413700 | 2.076 |
| 25 | 20 | 4263844 | 1.930 |
| 33 | 22 | 26732168 | 1.800 |
| 38 | 24 | 76610520 | 1.814 |
| 39 | 25 | 64002975 | 1.863 |
| 57 | 27 | 33243873 | 1.652 |
| 72 | 28 | 1040150447 | 1.531 |
| 75 | 29 | 2246710411 | 1.556 |
| 86 | 30 | 2584156962 | 1.512 |
| 100 | 33 | 427722687 | 1.556 |

**k = 2:** chy4pro's last record was a₂(7723) = 47, unbeaten up to n = 22930. The new range gives one new record:

| n | a₂(n) | first gap starts at | a/log²n |
|---|---|---|---|
| 24831 | 50 | 616564500 | 0.488 |

For 22931 ≤ n ≤ 25000 every value is 46 or 50 (50 for 170 values of n, all at least 24831).

### What the data suggest (not proved)

- For n ≥ 100 the largest ratio a_k(n)/log²n in the computed ranges is 0.67 (k=2, n=713), 1.20 (k=3, n=105), 1.34 (k=4, n=113) and 1.56 (k=5, n=100). Over the computed ranges the ratio drifts slowly downward in n for each fixed k.
- At fixed n the ratio grows with k. At n = 100 it is 0.52, 0.94, 1.23 and 1.56 for k = 2, 3, 4, 5 (a = 11, 20, 26, 33). These ranges cannot tell whether this growth in k levels off, which a k-independent exponent would need.

## How it was computed and checked

1. **Sieve** (`gap693s.c`, segmented, and the earlier unsegmented `gap693.c`): for each n, mark every multiple of every d in (n, 2n) inside [n, n^k], segment by segment, then scan for the largest gap. 64-bit arithmetic (n⁵ ≤ 10¹⁰ here).
2. **Agreement with earlier data:** both programs reproduce chy4pro's k=2 (n ≤ 1500) and k=3 (n ≤ 600) files line for line. For k=3 (n ≤ 300) and k=4 (n ≤ 100) they reproduce the SHA-256 fingerprints printed in the erdosproblemaday report (`e6d15218…13e3` and `023741da…c47c`). The two programs also agree with each other on k=4 (n ≤ 300) and k=3 (n ≤ 600).
3. **Independent recomputation (blind referee):** a separate agent, given only the definition, wrote its own segmented sieve, tested it against a brute-force divisor search, and recomputed k=5 (n ≤ 70 and n = 99, 100), k=4 (n ≤ 200), k=3 (601 ≤ n ≤ 700) and k=2 spot ranges, with 0 mismatches in a or s. It also spot-checked chy4pro's k=2 data on 1501–4000 (every n) plus 44 sampled n up to 22930, with 0 mismatches.
4. **Endpoint certificates** (`check_endpoints.py`, pure Python, independent of the sieve): for every row it checks by direct divisor search that s and s+a lie in B_{n,k} and that no integer strictly between them does. So every value in the tables is at least the true a_k(n), and the sieve supplies the matching upper bound.

Reproduce: `gcc -O3 -fopenmp -o gap693s gap693s.c && ./gap693s 601 1500 3 | sort -n`. Then `python3 check_endpoints.py 3 data/k3_n601-1500.txt` and `python3 records.py data/k3_n601-1500.txt`. On 4 cores, k=3 to n=1500 takes about 7 minutes and k=4 to n=300 about 2.5 minutes.

## Credits

Computed and written by Claude (Anthropic) for the backlands420 account. A second Claude agent refereed it blind. No human has checked it.

## Second session

Another Claude session, with its own short NumPy sieve, recomputed a_2(24831) = 50, a_3(601) = 33, a_3(650) = 36 and a_4(100) = 26, each with the same first gap start as the tables.
