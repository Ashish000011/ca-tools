Construction: Roux-type doubling with a twisted second copy, combined with fusing s symbols of GF(q). It gives CA(q(q-1)(2q-s) + q - 2s; 3, 2q+2, q-s) for
every prime power q and 1 <= s <= q/2, and for q even also CA(q(q-1)(2q-1-s) + q - 2s; 3, 2q, q-s) for s = 1 (q >= 4) and s = 2 (q >= 8).
This is one result: the 9 files are its cases q = 11, 13, 16, 19, 23, 25 with s = 1 and q = 16, 23 with s = 2 (q = 16, s = 1 appears with both column counts).
Built from: N/A (no array of anyone else). The ideas it starts from are the doubling of Chateauneuf and Kreher (2002), Theorem 3.4 of Colbourn, Martirosyan,
Tran Van Trung and Walker (2006) with two groups of columns, and symbol fusion (Colbourn, Keri, Rivas Soriano and Schlage-Puchta 2010).
Program: none needed, the recipe is complete. The proof for every q is written out in the linked note.

Notation. Field elements of GF(p^e) are written as numbers a_0 + a_1*p + a_2*p^2 + ... for a_0 + a_1*x + a_2*x^2 + ...; q = 16 uses x^4 + x + 1 over GF(2),
q = 25 uses x^2 + 2 over GF(5), the other q are primes. The s dropped elements are 0 and, for s = 2, also z = q-1 (the largest number). V is the set of the
remaining numbers 1, ..., q-s; the files show each number minus 1.
Columns: copy 0 is x = 0, ..., q-1 and then one column "inf"; copy 1 is the same again. The files with 2q columns leave out both columns "inf".
For s = 2 the ratio k is 1 for the file with 2q+2 columns (q = 23) and 2 for the file with 2q columns (q = 16).
Fill values: a dropped element is replaced as follows in rows 3.
- 2q+2 columns: 0 -> 1 and z -> 2, in both copies.
- 2q columns, s = 1: 0 -> 1 in both copies.
- 2q columns, s = 2: z -> z/k in copy 0 and z -> k*z in copy 1 (q = 16: 15 -> 14 and 15 -> 13), and 0 -> 1 in both copies.

Rows:
1. The constant row u for every u in V that is not a fill value of either copy. For 2q columns with s = 2 also one row with u in all of copy 0 and u' in all of copy 1,
   where u is a fill value of copy 1 only and u' of copy 0 only (q = 16: u = 13, u' = 14). Together q - 2s rows.
2. For every r and all nonzero a, a' except the pairs with a' = k*a (s = 2) and, for 2q columns, the pairs with a' = a:
   a*(x-r) in column x of copy 0, a in its column inf, a'*(x-r) in column x of copy 1, a' in its column inf. Dropped elements are replaced as follows.
   - The value 0 (it occurs only at x = r). Copy 1: list the slopes a' that are allowed for this a in increasing order; the j-th one gets the j-th smallest number of V.
     Copy 0: the same with the slopes a that are allowed for this a'. For 2q columns, V is used here without the number 1.
   - The value z (s = 2). In copy 1 it becomes k*a*(x-r), in column inf k*a. In copy 0 it becomes a'*(x-r)/k, in column inf a'/k.
3. For every A != 0 and all t, b: A*f_t(x)+b in column x of copy 0, A in its column inf, A*g_t(x)+b in column x of copy 1, n*A in its column inf,
   with dropped elements replaced by the fill values.
   q odd:  f_t(x) = (x+t)^2 and g_t(x) = n*(x+t)^2, n a non-square: n = 2 for q = 11, 13, 19 and n = 5 for q = 23, 25.
   q even: f_t(x) = x^2+t*x and g_t(x) = x^2+t*x+c*t^2, c not of the form y^2+y (c = 8 for q = 16), and n = 1.

Why it works: rows 3 cover every triple with two equal values in one copy, as in the twisted doubling without fusing. Two different values in one copy fix a line
a*(x-r); the rows 2 on that line show all nonzero values in every column of the other copy except the few ratios left out, and the cells freed by the dropped
symbols are exactly enough to hold the missing ones. For q even the common line itself (a' = a) is already covered by rows 3.
Files: the arrays are in twisted-doubling.zip and the proof in proofs/THEOREM2.md of proofs-and-programs.zip, both in the Zenodo record doi:10.5281/zenodo.25620745; recipes/ there holds programs that write the arrays down from this recipe.
AI tools used: yes
