Construction: Roux-type doubling with a twisted second copy. It gives CA(2q^3 - 2q^2 + q; 3, 2q, q) for every prime power q.
This is one result: the 7 files are its cases q = 9, 11, 13, 17, 19, 23, 25.
Built from: no array of anyone else. The idea starts from Theorem 3.4 of Colbourn, Martirosyan, Tran Van Trung and Walker (2006) with two
groups of columns, which gives 2q^3 - q^2 rows. The twist below saves q^2 - q of them. A related row-saving doubling, at 2(q^2+q+1) columns, is the 2-plication theorem of
K. Shokri (PhD thesis, University of Ottawa, 2026, Theorem 5.2.7).
Program: none needed, the recipe is complete. Columns 1..q are (x,0) and columns q+1..2q are (x,1), x = 0..q-1 in order. Rows:
1. the q constant rows;
2. for every a != 0 and all b, b': a*x+b in column (x,0) and a*x+b' in column (x,1);
3. for every A != 0 and all t, b: A*f_t(x)+b in column (x,0) and A*g_t(x)+b in column (x,1).
   q odd:  f_t(x) = (x+t)^2 and g_t(x) = n*(x+t)^2 with n a non-square.
   q even: f_t(x) = x^2+t*x and g_t(x) = x^2+t*x+c_t, where c_t is not of the form z^2+t*z for t != 0, and c_0 = 0.
Field elements of GF(p^e) are written as numbers a_0 + a_1*p + a_2*p^2 + ... for a_0 + a_1*x + a_2*x^2 + ...
- CA_1305_3_18_9.txt: field polynomial x^2 + 1 over GF(3); n = 4
- CA_2431_3_22_11.txt: arithmetic modulo 11; n = 2
- CA_4069_3_26_13.txt: arithmetic modulo 13; n = 2
- CA_9265_3_34_17.txt: arithmetic modulo 17; n = 3
- CA_13015_3_38_19.txt: arithmetic modulo 19; n = 2
- CA_23299_3_46_23.txt: arithmetic modulo 23; n = 5
- CA_30025_3_50_25.txt: field polynomial x^2 + 2 over GF(5); n = 5
Why it works: three columns in one copy are an interpolation by a polynomial of degree at most 2. For two columns in one copy and one in the
other, rows 2 cover the two values if they differ. If they are equal and the third differs, take t with f_t(x1) = f_t(x2); the twist makes
the value in the other copy differ from that common value, so A and b can be solved. The proof is written out in the linked note.
Files: the arrays are in twisted-doubling.zip and the proof in proofs/THEOREM.md of proofs-and-programs.zip, both in the Zenodo record doi:10.5281/zenodo.25620745; recipes/ there holds programs that write the arrays down from this recipe.
AI tools used: yes
