Construction: group construction with one starter row, in the line of Chateauneuf, Colbourn and Kreher (1999) and Chateauneuf and Kreher (2002). Columns are the points of the projective line over GF(q), q = 3 mod 4. The symbols are the (q+1)/2 pairs of points swapped by z(x) = -1/x. For each g in PSL(2,q) there is a row that holds, in column x, the pair that contains g(x); g and zg give the same row. The (q+1)/2 constant rows are added. N = (q+1)/2 + q(q^2-1)/4, k = q+1, v = (q+1)/2.
Built from: N/A
Program: fold_psl.py in this folder (Python 3, standard library only). It is a direct construction, so there is no search and no seed:
  python3 fold_psl.py 11 > CA_336_3_12_6.txt
  python3 fold_psl.py 19 > CA_1720_3_20_10.txt
  python3 fold_psl.py 23 > CA_3048_3_24_12.txt
  python3 fold_psl.py 27 > CA_4928_3_28_14.txt
  python3 fold_psl.py 31 > CA_7456_3_32_16.txt

AI tools used: yes

Why it covers: PSL(2,q) with q = 3 mod 4 moves any three points to exactly the ordered triples with the same
sign chi(det(a,b)det(b,c)det(c,a)), once each, so one triple of columns decides all of them. A combination a,a,b can
be shown by 4 point triples in 2 rows, and swapping the two points of a pair flips the sign, so exactly one row shows it.
A combination a,b,c of different symbols has 8 point triples in 4 rows, and the product of the 4 signs is -1, so one or
three rows show it. a,a,a is shown by the constant rows.

What it builds on: the size formula v + (2v-1)v(v-1) at k = 2v, starter rows with every symbol twice, and the constant
rows are from the two papers above. Their starter has 2v - 1 rows, one for each factor of a one-factorization, and
their group acts on the symbols (v = 3, 4, 5). Here there is a single starter row, and the group acts on the columns.
Here the group PSL(2,q) acts on the columns and the symbols are not permuted by it. The first one we found
(336 rows) was found with an AI-written search program that tries many symmetry groups; the general form and the proof came
from studying it, also with AI tools. We compared the sizes with the live table on 2026-12-22 (commit a0f2f55) and, for 336 rows,
with the published bounds we could find. We do not claim the construction is new; if it is already published, please tell us
and we will cite it.

Checked with ca_verify.c, ca_verify.py and tools/ca_crosscheck.c of this repository and with a separate checker of our own.
Files: CA_336_3_12_6.txt, CA_1720_3_20_10.txt, CA_3048_3_24_12.txt, CA_4928_3_28_14.txt, CA_7456_3_32_16.txt

Related work: Fisher and Meagher (2013), Constructions for covering arrays, use PSL(2,q), q = 3 mod 4, and
one-factorization starters for strength 3, with the group acting on the symbols.

Not checked: Chateauneuf's 2000 PhD thesis and some paid papers are unread. The proof was checked by OpenAI Codex
(an AI), which also rebuilt and tested the arrays for q = 7, 11, 19, 23 and 27 with its own code. No human expert has
checked the proof.
