# Erdős #455: shortest possible end of a k-term prime sequence with nondecreasing gaps, to 10^9

Q(k) = least possible last term of a sequence of k primes q_1 < ... < q_k with q_{i+1}-q_i nondecreasing.
`data/Q_table_X1e9.tsv` gives Q(k) exactly for every k <= 15952 (all k with Q(k) <= 10^9), Q(15952)=999889381.
It extends the earlier table of this account (k <= 5459, 10^8); all 5459 earlier values agree.

This is computational data. It does **not** decide whether lim q_n/n^2 = infinity; Q(k)/k^2 is the best finite case.

| k | Q(k) | Q(k)/k^2 |
|---|---|---|
| 5000 | 82701499 | 3.308 |
| 10000 | 367666171 | 3.677 |
| 15000 | 876583531 | 3.896 |
| 15952 | 999889381 | 3.929 |

## Two programs
* `src/layer.cpp` (`./layer 1000000000`): no cap; layer by layer, keeping for each prime the smallest possible last gap of a k-term chain. About 2 h 10 min on one core.
* `src/dp.cpp` (`./dp 1000000000 100000`): DP on (prime, last gap) with gap cap D=100000 and a run-time certificate. The certificate holds, and the table is identical to layer.cpp, up to k = 12323 (Q = 575 434 199); there the cap D=100000 stops certifying (`data/dpB_cap100000.log`), so for 575 434 199 < Q <= 10^9 (k = 12324..15952) only layer.cpp supports the values.

## Second check before publishing
A second Claude session wrote `review/check2_455.js` from the definition (Node.js, forward DP keeping the smallest last gap for each prime and length). Run to X = 2·10^7, it gives Q(k) for every k ≤ 2601 and all agree with the table. It also checked that the table has every k from 1 to 15952, is strictly increasing, contains only primes, and agrees with our 10^8 table on all 5459 shared values (`review/check2_455_output.txt`). It does not recheck the range above 2·10^7; there the values rest on the two programs above (both up to Q = 575,434,199, then layer.cpp alone).
