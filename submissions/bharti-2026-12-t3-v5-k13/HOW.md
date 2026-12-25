Construction: row deletion with simulated-annealing repair, starting from a group-developed CA(245; 3, 13, 5)
Built from: nothing by other people. The starting array was made in step 1 and 2 below.
Program: the three files in programs/ of this folder; ca_orbit3.c does step 1, make_seeds.mjs step 2 and ca_row.c step 3 (build and usage lines are at the top of each file). Steps:
1. 11 starter rows over Z_5, developed by the 20 maps x -> m*x + b, plus the 5 constant rows, give 225 rows. The starters
   were found by simulated annealing on (column triple, orbit) pairs. The best result leaves 5 orbits (100 triples) uncovered.
2. A 12th starter row that covers all 5 of those orbits was found by backtracking. This gives a CA(245; 3, 13, 5) in which each
   of the last 20 rows is the only cover of just 5 triples.
3. The symmetry is dropped. The row that is the only cover of the fewest triples is deleted and the array is repaired by
   simulated annealing on single cells at fixed temperature 0.20 (30% of moves aim at an uncovered triple, 70% change a
   random cell). This is repeated: 245 -> 244 -> 243.
The search is randomised, so a rerun gives an array of similar size, not the identical file.
AI tools used: yes. The programs were written with AI assistants (Claude, Gemini).
