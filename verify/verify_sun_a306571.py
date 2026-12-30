"""Check the counterexamples to Zhi-Wei Sun's conjecture in OEIS A306571.

Conjecture (2019): every n >= 0 can be written as
    n = w(w+1) + C(x+3,4) + C(y+5,6) + C(z+7,8)   with w,x,y,z >= 0.

Two independent exact counts are compared for each n:
  A. loop over (x,y,z) and test whether the remainder r is w(w+1),
     which happens exactly when 4r+1 is a perfect square;
  B. loop over (w,x) pairs and look the remainder up in a table of the
     possible values of C(y+5,6) + C(z+7,8).
Standard library only.
"""
from collections import Counter
from math import comb, isqrt

FAILURES = [41_215_718, 218_934_104, 333_928_358, 5_629_846_843]


def values(f, limit):
    out, i = [], 0
    while f(i) <= limit:
        out.append(f(i))
        i += 1
    return out


def pieces(n):
    return (values(lambda x: comb(x + 3, 4), n),
            values(lambda y: comb(y + 5, 6), n),
            values(lambda z: comb(z + 7, 8), n))


def count_by_square_test(n):
    xs, ys, zs = pieces(n)
    total = 0
    for c in zs:
        for b in ys:
            for a in xs:
                r = n - a - b - c
                if r < 0:
                    break
                s = 4 * r + 1
                total += isqrt(s) ** 2 == s
    return total


def count_by_lookup(n):
    xs, ys, zs = pieces(n)
    table = Counter(b + c for b in ys for c in zs)
    total = 0
    for w2 in values(lambda w: w * (w + 1), n):
        for a in xs:
            r = n - w2 - a
            if r < 0:
                break
            total += table.get(r, 0)
    return total


if __name__ == "__main__":
    checks = [(n, 0) for n in FAILURES]
    # Control: the neighbours' counts published on Left to Solve.
    checks += [(41_215_717, 15), (41_215_719, 44)]
    for n, expected in checks:
        a, b = count_by_square_test(n), count_by_lookup(n)
        assert a == b == expected, (n, a, b, expected)
        print(f"n = {n:>13,}: {a} representations (both methods)")
    print("OK: the four listed n have no representation, so the conjecture is false.")
