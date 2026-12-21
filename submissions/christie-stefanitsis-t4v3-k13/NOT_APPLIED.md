# Not added to the table

Checked again on main at fcd18feb; it did not pass. Delete this file to try again.

## Covering array submission check: `christie-stefanitsis-t4v3-k13`

**Result: PASS.** 1 of 1 claims passed.

Checked 2026-12-21 with `ca_verify` (ca_verify fcd18feb 2026-12-21 github-actions), 2 threads, budget 15.0 min per array, full check when its predicted time is at most 40 percent of that, otherwise a screen of 20 windows x 30 columns. An array that passes the full check is checked again by `ca_crosscheck`, a second exact check written apart from `ca_verify`. Total time 0.0 s.

| # | file | t | v | k | N | result | status | vs table | previous best | time |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | CA_183_4_13_3.txt | 4 | 3 | 13 | 183 | PASS | verified | exceeds_table | 195 | 0.0 s |

### Credit check

Flags for the maintainer's review of credit. They do not affect the result above; the maintainer reads the credit of every submission before merging.

No flags.

### Details

**1. CA_183_4_13_3.txt** (PASS)

- sha256 (canonical form): `620c1182b484d9b9e8d3800701140d7df69604e0399da6c957077be030aa3a98`
- construction: Constructive existence result; explicit construction via iterative refinement and constraint propagation, given as an explicit array
- verified exhaustively at strength 4 in 0.0 s
- constant rows: 3 of 3 can be made constant by permuting symbols within columns (computed in 0.0 s)
- table: exceeds_table; previous best 195 (row k=13, VERIFIED S7 pr-167: Python 3 (tested on 3.15.2): save the Python block in HOW.md as regenerate.py and run python3 regenerate.py 13 > CA_195_4_13_3.txt)
- similarity: no match (no known array with the same N, k and v)
- prior work to cite: the previous best is a VERIFIED row of this table (Python 3 (tested on 3.15.2): save the Python block in HOW.md as regenerate.py and run python3 regenerate.py 13 > CA_195_4_13_3.txt, entered 2026-12-05); K. Meagher and B. Stevens, Group construction of covering arrays, J. Combin. Des. 13 (2005) 70-77, doi:10.1002/jcd.20035; this table: C. Smolen, ca-tools, https://github.com/chrispbsmolen/ca-tools, with the commit used
- note: builds_on: 'explicit construction via iterative refinement and constraint propagation (explicit array, built from scratch)' is neither an id from table/references.csv nor 'new' with a link; the maintainer fills in the ids before the merge
- note: checked in its own job after the merge (submission-check.yml, run 50725950294); not checked again here
- recorded as `table/arrays/CA_183_4_13_3.txt`


**builds_on waits for the maintainer** (claims.csv line 2): it is written in words, not as ids from `table/references.csv`. The maintainer puts the ids in claims.csv; until then the rows are not added to the table.

Not applied: builds_on is not yet ids (above). Put the ids in claims.csv on main.
