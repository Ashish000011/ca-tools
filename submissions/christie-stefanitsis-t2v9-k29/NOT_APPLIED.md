# Not added to the table

Checked again on main at fcd18feb; it did not pass. Delete this file to try again.

## Covering array submission check: `christie-stefanitsis-t2v9-k29`

**Result: PASS.** 1 of 1 claims passed.

Checked 2026-12-21 with `ca_verify` (ca_verify fcd18feb 2026-12-21 github-actions), 2 threads, budget 15.0 min per array, full check when its predicted time is at most 40 percent of that, otherwise a screen of 20 windows x 30 columns. An array that passes the full check is checked again by `ca_crosscheck`, a second exact check written apart from `ca_verify`. Total time 0.0 s.

| # | file | t | v | k | N | result | status | vs table | previous best | time |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | CA_122_2_29_9.txt | 2 | 9 | 29 | 122 | PASS | verified | exceeds_table | 144 | 0.0 s |

### Credit check

Flags for the maintainer's review of credit. They do not affect the result above; the maintainer reads the credit of every submission before merging.

No flags.

### Details

**1. CA_122_2_29_9.txt** (PASS)

- sha256 (canonical form): `432abe3b903a322606274c533b3338fea74ec266b609a861cac4364b01d1c6ee`
- construction: Constructive existence result; explicit construction via iterative refinement and constraint propagation, given as an explicit array
- verified exhaustively at strength 2 in 0.0 s
- constant rows: 4 of 9 can be made constant by permuting symbols within columns (computed in 0.0 s)
- table: exceeds_table; previous best 144 (row k=81, VERIFIED S7 pr-300: HOW.md of this submission: rebuild from p=3, s=2, m=4 and the 16 listed map indices)
- similarity: no match (no known array with the same N, k and v)
- prior work to cite: the previous best is a VERIFIED row of this table (HOW.md of this submission: rebuild from p=3, s=2, m=4 and the 16 listed map indices, entered 2026-12-19); K. Meagher and B. Stevens, Group construction of covering arrays, J. Combin. Des. 13 (2005) 70-77, doi:10.1002/jcd.20035; J. R. Lobb, C. J. Colbourn, P. Danziger, B. Stevens and J. Torres-Jimenez, Cover starters for covering arrays of strength two, Discrete Math. 312 (2012) 943-956, doi:10.1016/j.disc.2011.10.026; this table: C. Smolen, ca-tools, https://github.com/chrispbsmolen/ca-tools, with the commit used
- note: builds_on: 'explicit construction via iterative refinement and constraint propagation (explicit array, built from scratch)' is neither an id from table/references.csv nor 'new' with a link; the maintainer fills in the ids before the merge
- note: checked in its own job after the merge (submission-check.yml, run 50725583870); not checked again here
- recorded as `table/arrays/CA_122_2_29_9.txt`


**builds_on waits for the maintainer** (claims.csv line 2): it is written in words, not as ids from `table/references.csv`. The maintainer puts the ids in claims.csv; until then the rows are not added to the table.

Not applied: builds_on is not yet ids (above). Put the ids in claims.csv on main.
