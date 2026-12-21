# Not added to the table

Checked again on main at fcd18feb; it did not pass. Delete this file to try again.

## Covering array submission check: `christie-stefanitsis-t2v8-k18`

**Result: PASS.** 1 of 1 claims passed.

Checked 2026-12-21 with `ca_verify` (ca_verify fcd18feb 2026-12-21 github-actions), 2 threads, budget 15.0 min per array, full check when its predicted time is at most 40 percent of that, otherwise a screen of 20 windows x 30 columns. An array that passes the full check is checked again by `ca_crosscheck`, a second exact check written apart from `ca_verify`. Total time 0.0 s.

| # | file | t | v | k | N | result | status | vs table | previous best | time |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | CA_93_2_18_8.txt | 2 | 8 | 18 | 93 | PASS | verified | exceeds_table | 104 | 0.0 s |

### Credit check

Flags for the maintainer's review of credit. They do not affect the result above; the maintainer reads the credit of every submission before merging.

No flags.

### Details

**1. CA_93_2_18_8.txt** (PASS)

- sha256 (canonical form): `879a46aa34b34c1f95c7f700a79712682944877f6970a4d27895c31874fca273`
- construction: Constructive existence result; explicit construction via iterative refinement and constraint propagation, given as an explicit array
- verified exhaustively at strength 2 in 0.0 s
- constant rows: 2 of 8 can be made constant by permuting symbols within columns (computed in 0.0 s)
- table: exceeds_table; previous best 104 (row k=18, CITED S1 colbourn-2024-11-ug: Fix 3 symbols (LCDST) postop TJ-SA)
- similarity: no match (no known array with the same N, k and v)
- prior work to cite: the previous best is an entry of the Colbourn tables (November 2024 status, preserved in the CAs package as colbournBigFrame), labelled "Fix 3 symbols (LCDST) postop TJ-SA"; J. R. Lobb, C. J. Colbourn, P. Danziger, B. Stevens and J. Torres-Jimenez, Cover starters for covering arrays of strength two, Discrete Math. 312 (2012) 943-956, doi:10.1016/j.disc.2011.10.026; this table: C. Smolen, ca-tools, https://github.com/chrispbsmolen/ca-tools, with the commit used
- note: builds_on: 'explicit construction via iterative refinement and constraint propagation (explicit array, built from scratch)' is neither an id from table/references.csv nor 'new' with a link; the maintainer fills in the ids before the merge
- note: checked in its own job after the merge (submission-check.yml, run 50723894663); not checked again here
- recorded as `table/arrays/CA_93_2_18_8.txt`


**builds_on waits for the maintainer** (claims.csv line 2): it is written in words, not as ids from `table/references.csv`. The maintainer puts the ids in claims.csv; until then the rows are not added to the table.

Not applied: builds_on is not yet ids (above). Put the ids in claims.csv on main.
