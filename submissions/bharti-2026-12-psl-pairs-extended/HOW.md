Construction: One to three more columns for the PSL(2,q') arrays of submission psl-pairs-t3-v6-v16-2026-12 by Jayden Ling. All rows of the starting array CA(v + q'(q'^2-1)/4; 3, q'+1, v),
v = (q'+1)/2, are kept; new columns are added and filled, and a few more row orbits are added and deleted again as far as possible. Single cells of the starting rows that cover at most
LIM triples alone may change as well (LIM = 6 unless source_detail says otherwise).
Built from: the arrays CA(336; 3, 12, 6), CA(1720; 3, 20, 10) and CA(4928; 3, 28, 14) made by Jayden Ling (submission psl-pairs-t3-v6-v16-2026-12, pull request 349); all credit for them belongs to Jayden Ling.
The program generates them itself from PSL(2,q') with q' = 11, 19 and 27, following Jayden Ling's construction.
Program: ext3.c (6 symbols) and ext5.c (10 and 14 symbols), at doi:10.5281/zenodo.25620745 (in proofs-and-programs.zip).
Calls: ext3 q' c NX seconds T0 T1 seed outdir;  ext5 q' c NX seconds T0 T1 seed outdir LIM nG   (c = number of new columns, NX = number of row orbits added at the start; see source_detail).

How the search works: the group of order v that fixes the pairing of PSL(2,q') permutes the symbols and maps the row set to itself, so new cells and rows are handled in orbits of
this group (ext5 also uses a cyclic symmetry of odd order nG on the columns). Pick an uncovered triple, change a new cell, a cell of an added row or one of the movable cells of the starting rows to a value that covers it, chosen
with probability proportional to exp((newly covered - newly uncovered)/T) with falling T; whenever everything is covered, delete an added row orbit. The program checks every triple of
columns at the end, and all arrays were checked again with vcheck.c and gemini_check.rs.
The programs were written with AI assistants (Claude, and gemini_check.rs with Gemini).
AI tools used: yes
