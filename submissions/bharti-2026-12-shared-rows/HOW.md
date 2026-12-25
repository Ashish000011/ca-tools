Construction: The sharing rule (theorem in THEOREM3.md at the link below). Let q be a prime power, t >= 2, 1 <= s <= q - 2, and let C_1, ..., C_m be the codes of a covering
perfect hash family CPHF(m; k, q, t): code j gives column c a nonzero vector x_{j,c} in GF(q)^t, and every t columns are independent in at least one code.
1. Every vector with first coordinate a != 0 is divided by a, so that its first coordinate is 0 or 1 (this keeps the family a CPHF).
2. s field elements, 0 among them, are removed; the other q - s are the symbols of the array. The rows are the q - s constant rows (c, ..., c), once for all codes together,
   and for every code j and every u in GF(q)^t the row (u . x_{j,c})_c, except u = c e_0 (these show only c and 0 and are replaced by the shared constant rows) and except
   s rows u = d_i e_1, i = 0, ..., s - 1, which are left out in every code (d_i are s distinct nonzero elements).
3. A cell of a row of code j whose value is the i-th removed element gets the value d_i (e_1 . x_{j,c}) of the left-out row of code j in that column (or any symbol if that is removed too).
The number of rows is m(q^t - q - s) + q - s. Proof: a tuple of kept values on t columns is shown by its row in a code in which the columns are independent; if that row is
the left-out row d_i e_1, then of the t rows that agree with it in all but one of these columns and have the i-th removed element in the remaining one, at most one is a
multiple of e_0 and none is left out, and the filled cell of a kept one shows the tuple. The full proof is in THEOREM3.md.
The plain expansion of the family gives m(q^t - 1) + 1 rows; the rule saves (m - 1)(q - 1) + (m + 1)s rows, and needs no further property of the family (it need not be affine).
Built from: two kinds of families.
- Our own: the two codes of the points of PG(2,q) in the order of a Singer cycle, point i in code 1 and point -i in code 2 (sing.mjs), a CPHF(2; q^2 + q + 1, q, 3) for
  q = 9, 11, 13, 16, 17, 19, 23, 25. The family is in the deposit (codes_q.txt); credit for the arrays CA(2q^3 - 1; 3, q^2 + q + 1, q) of this kind to Raaphorst, Moura and
  Stevens 2014, and for two-row Singer families to Bai 2026.
- Families stored in this table (table/certificates/), used as they are: CPHF_3_546_16_3, CPHF_4_170_13_4, CPHF_4_169_13_4, CPHF_4_912_13_3, CPHF_5_2146_11_3,
  CPHF_4_1429_16_3, CPHF_5_3393_13_3 and CPHF_4_2083_19_3. source_detail gives the file and its sha256; credit for each family to the authors the table credits for it.
Program: share.mjs (builds the array from a family file in our format or in the table's format, with the field numbering of tools/cphf/cphfcheck.c for table families),
sing.mjs (the Singer codes), sharecert.c (second check).
Calls: node sing.mjs q codes_q.txt;  node share.mjs codes_q.txt s out;  FORMAT=table T=t Q=q FIELD=conway node share.mjs <family file> s out.
All arrays were checked with two separate programs of different kinds: sharecert.c checks that the family is a CPHF (all C(k,t) sets of columns, exactly), rebuilds the array
of the rule on its own and compares it with the file row by row; checkm.c or check3.c check all sets of t columns of the array without knowing the family (for the two widest
arrays, k = 2083 and 3393, a random eighth and ninth of the column sets).
Programs, the family files of our own, the job list and the checks are at doi:10.5281/zenodo.25620745 (in proofs-and-programs.zip).
Related work: covering perfect hash families and the shared constant rows of affine families (Sherwood, Martirosyan, Colbourn 2006), fusion of symbols (Colbourn, Keri, Rivas
Soriano, Schlage-Puchta 2010), two-row Singer families and their fused sizes (Bai 2026), strength-3 arrays from Singer cycles (Raaphorst, Moura, Stevens 2014). We did not find
the rule stated in these or other papers. Bai 2026 fuses with the lemma of Colbourn, Keri, Rivas Soriano and Schlage-Puchta (two rows per
symbol). The proof of the rule is that lemma's argument applied inside the rows of the code that covers a set of columns, with the second
deleted row chosen separately in every code (m + 1 rows per symbol); it is marked new in builds_on.
The programs and the proof were written with AI assistants (Claude, with Gemini for searches).
AI tools used: yes
