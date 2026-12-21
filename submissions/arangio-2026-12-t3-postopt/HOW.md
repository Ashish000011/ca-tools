Construction: Five strength-3 covering arrays (v = 3, 4) obtained by column extension, greedy row deletion, Nurmela-style Hamming-1 focused tabu repair (Nurmela 2004; Nayeri, Colbourn and Konjevod 2013), and parallel-tempering mixed-move simulated annealing (Cohen, Gibbons, Mugridge and Colbourn 2003).

Built from:
- `CA_140_3_33_4.txt` builds on `CA(128; 3, 32, 4)` from `table/arrays/CA_128_3_32_4.txt` (S7 VERIFIED, PR #300, Giovanni Arangio, `sha256: 08f56e8eb17aa1e24086bdc5f899f39a30a28d9edf822eed7634bce611dad105`; `builds_on: group-ms2005;starter-lcdst2012`).
- `CA_144_3_34_4.txt` builds on `CA_140_3_33_4.txt` (this submission), derived from `CA(128; 3, 32, 4)` (PR #300).
- `CA_116_3_18_4.txt` builds on `CA(112; 3, 17, 4)` from `table/arrays/CA_112_3_17_4.txt` (S7 VERIFIED, PR #314, Giovanni Arangio, `sha256: ab9807e1edf50b13035a3688664be2e78f18c11109423c425243256e153f0b6e`; `builds_on: group-ms2005;starter-lcdst2012;caex-tjaa2021`).
- `CA_78_3_30_3.txt` builds on `CA(76; 3, 29, 3)` from `table/arrays/CA_76_3_29_3.txt` (S7 VERIFIED, PR #214, Anders Houlberg, Oleksii Kukuiev and Bai XunDi, `sha256: 01702e51dfad77de984473e2a92f7664ce47a3dcd9ea31c2dedb178d82b6c3ce`; `builds_on: postop-nck2013;tabu-n2004;sa-cgmc2003;caex-tjaa2021;lfsr-sm2025;deposit-bai2026;ck-ck2002`).
- `CA_80_3_31_3.txt` builds on `CA_78_3_30_3.txt` (this submission), derived from `CA(76; 3, 29, 3)` (PR #214).

Program: Stochastic local search in C (`ca_gen_repair.c`, Hamming-1 focused Nurmela tabu repair with column extension and greedy row deletion; and `ca_gen_sa.c`, parallel-tempering simulated annealing with single-cell, pair-swap, and row-resample moves). Because the search uses randomized wall-clock runs, the array files themselves are the exact reproducible records:
- `CA_140_3_33_4.txt`: extend `CA(128; 3, 32, 4)` from `k=32` to `k=33`, then delete rows down to `N=140` with `ca_gen_repair.c` (improves previous best `152` at `k=38` by 12 rows).
- `CA_144_3_34_4.txt`: extend `CA(140; 3, 33, 4)` to `k=34` at `N=151`, then iteratively delete rows `151 -> 150 -> ... -> 144` with `ca_gen_repair.c` (improves previous best `152` at `k=38` by 8 rows).
- `CA_116_3_18_4.txt`: extend `CA(112; 3, 17, 4)` to `k=18`, then delete rows `123 -> 120 -> 118 -> 117 -> 116` with `ca_gen_repair.c` (improves previous best `124` at `k=18` by 8 rows).
- `CA_78_3_30_3.txt`: extend `CA(76; 3, 29, 3)` to `k=30` at `N=78` with `ca_gen_repair.c` (4 missing triples) followed by `ca_gen_sa.c` (0 missing in 1.61 s; improves previous best `79` at `k=30`, VERIFIED S7, by 1 row).
- `CA_80_3_31_3.txt`: extend `CA(78; 3, 30, 3)` to `k=31` at `N=80` alternating `ca_gen_sa.c` (9 missing) -> `ca_gen_repair.c` (5 missing) -> `ca_gen_sa.c` (1 -> 0 missing in 14.83 s; improves previous best `81` at `k=32` by 1 row).

All five arrays were also checked with `ca_verify.c`, an independent Python stdlib verifier (with corruption tests), and standalone Lean 4.32.1 kernel proofs (not included in this submission folder per rule 7). No optimality is claimed.

AI tools used: yes

These five arrays were found with an AI-assisted autonomous research agent (Antigravity / A.M.Y) directed by the submitter. The submitter takes responsibility for the submission.

## SHA-256

```text
8968ce9581b52ab773e249b696367e98e5fef7ced54387e7e552f7392055e1b4  CA_140_3_33_4.txt
91416d72df184a2d78370b5c71fa08cdf5ca9596e6ce8936c357036b1144c53e  CA_144_3_34_4.txt
8fb5f7dde38c098617baaded46ff5ede2d7ea986ced67e56b022ff0e896bc4fe  CA_116_3_18_4.txt
1a8c0586713a6e9be6eb9a0b76494491985910a09d3ab08e82e9ba89a96fa6f4  CA_78_3_30_3.txt
e86a436d3a9671b510e43a6f8f6add608f5240586c8c670bfba0729c52b54e0e  CA_80_3_31_3.txt
```
