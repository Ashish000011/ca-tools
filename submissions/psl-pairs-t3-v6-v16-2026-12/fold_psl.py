#!/usr/bin/env python3
"""CA(v + q(q^2-1)/4 ; 3, q+1, v) with v = (q+1)/2, for a prime power q = 3 mod 4. Standard library only, no search.

  fold_psl.py q > array.txt        (q = 3, 7, 11, 19, 23, 27, 31, 43, 47, ...)

Columns are the q+1 points of the projective line over GF(q): 0..q-1 and infinity.
z(x) = -1/x swaps the points in v = (q+1)/2 pairs (it fixes no point because -1 is not a square). The pairs are the symbols.
Row g, for g in PSL(2,q): the entry in column x is the pair that contains g(x). The rows g and z*g are equal, so there are
q(q^2-1)/4 different rows. The v constant rows are added.
"""
import sys

def field(q):
    """addition and multiplication tables of GF(q); q prime, or 27 = 3^3 with x^3 = x + 2 (x^3 - x + 1 = 0)"""
    if all(q % p for p in range(2, int(q ** .5) + 1)):
        return [[(a + b) % q for b in range(q)] for a in range(q)], [[a * b % q for b in range(q)] for a in range(q)]
    if q != 27: raise SystemExit('field not built in')
    dig = lambda a: [a % 3, a // 3 % 3, a // 9]; num = lambda d: d[0] % 3 + 3 * (d[1] % 3) + 9 * (d[2] % 3)
    def mul(a, b):
        r = [0] * 5
        for i, x in enumerate(dig(a)):
            for j, y in enumerate(dig(b)): r[i + j] += x * y
        for i in (4, 3): r[i - 2] += r[i]; r[i - 3] += 2 * r[i]
        return num(r)
    return [[num([x + y for x, y in zip(dig(a), dig(b))]) for b in range(q)] for a in range(q)], [[mul(a, b) for b in range(q)] for a in range(q)]

def build(q):
    A, M = field(q); inf = q; neg = [r.index(0) for r in A]; inv = [None] + [M[a].index(1) for a in range(1, q)]
    squares = sorted({M[a][a] for a in range(1, q)}); assert len(squares) == (q - 1) // 2 and neg[1] not in squares
    z = [inf] + [neg[inv[x]] for x in range(1, q)] + [0]
    symbol = [None] * (q + 1); v = 0
    for x in range(q + 1):
        assert z[x] != x and z[z[x]] == x
        if symbol[x] is None: symbol[x] = symbol[z[x]] = v; v += 1
    rows = set()
    # every element of PSL(2,q) is x -> s x + b, or x -> b - s/(x + d), with s a nonzero square
    for s in squares:
        for b in range(q):
            line = [A[M[s][x]][b] for x in range(q)] + [inf]; rows.add(tuple(symbol[y] for y in line))
            for d in range(q):
                g = [inf if A[x][d] == 0 else A[b][neg[M[s][inv[A[x][d]]]]] for x in range(q)] + [b]
                rows.add(tuple(symbol[y] for y in g))
    assert len(rows) == q * (q * q - 1) // 4, len(rows)
    return sorted(rows | {(s,) * (q + 1) for s in range(v)})

if __name__ == '__main__':
    out = '\n'.join(' '.join(map(str, r)) for r in build(int(sys.argv[1]))); print(out)
