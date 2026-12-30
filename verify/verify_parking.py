"""Check a counterexample to Conjecture 5.2 of arXiv:2611.14718v1.

The parking process (random sequential adsorption) goes through the vertices
of a graph in uniformly random order and keeps each vertex that has no kept
neighbour. The result is a maximal independent set. The conjecture said that
on graphs with maximum degree <= 3 its size stochastically dominates the size
of a uniformly random maximal independent set, so P(parking size <= m) should
never exceed P(uniform size <= m).

On the 15-vertex tree below it does, at m = 6. The parking probability is
computed exactly in two ways:
  A. recursion on the set of vertices that can still be kept;
  B. for each maximal independent set S with |S| <= 6, counting the vertex
     orders (out of 15!) that produce S.
Standard library only.
"""
from fractions import Fraction
from functools import lru_cache
from math import factorial

GRAPH6 = "N???C@?G?_@?p?K_@I?"
M = 6


def decode(g6):
    n = ord(g6[0]) - 63
    bits = "".join(f"{ord(c) - 63:06b}" for c in g6[1:])
    pairs = ((i, j) for j in range(n) for i in range(j))
    return n, [e for e, bit in zip(pairs, bits) if bit == "1"]


N, EDGES = decode(GRAPH6)
ADJ = [0] * N
for i, j in EDGES:
    ADJ[i] |= 1 << j
    ADJ[j] |= 1 << i
FULL = (1 << N) - 1


def members(mask):
    return [v for v in range(N) if mask >> v & 1]


@lru_cache(None)
def size_law(free):
    """Law of how many more vertices are kept, as a tuple of fractions."""
    if not free:
        return (Fraction(1),)
    vs = members(free)
    law = [Fraction(0)] * (N + 1)
    for v in vs:
        for size, pr in enumerate(size_law(free & ~ADJ[v] & ~(1 << v))):
            law[size + 1] += pr / len(vs)
    while not law[-1]:
        law.pop()
    return tuple(law)


def maximal_independent_sets():
    for s in range(1, FULL + 1):
        nbrs = 0
        for v in members(s):
            nbrs |= ADJ[v]
        if not nbrs & s and nbrs | s == FULL:
            yield s


def orders_giving(s):
    """Vertex orders in which each vertex outside s follows a neighbour in s."""
    ways = [0] * (FULL + 1)
    ways[0] = 1
    for done in range(FULL):
        if ways[done]:
            for v in range(N):
                if not done >> v & 1 and (s >> v & 1 or ADJ[v] & s & done):
                    ways[done | 1 << v] += ways[done]
    return ways[FULL]


if __name__ == "__main__":
    seen, todo = {0}, [0]
    while todo:
        for v in members(ADJ[todo.pop()]):
            if v not in seen:
                seen.add(v)
                todo.append(v)
    max_degree = max(bin(a).count("1") for a in ADJ)
    assert (N, len(EDGES), len(seen), max_degree) == (15, 14, 15, 3)
    print(f"Tree with {N} vertices, maximum degree {max_degree}")

    sets = list(maximal_independent_sets())
    small = [s for s in sets if bin(s).count("1") <= M]
    uniform = Fraction(len(small), len(sets))
    by_recursion = sum(size_law(FULL)[:M + 1])
    by_orders = Fraction(sum(map(orders_giving, small)), factorial(N))
    assert by_recursion == by_orders == Fraction(64, 3375)
    assert uniform == Fraction(1, 55)
    print(f"P(parking size <= {M}) = {by_recursion} (both methods)")
    print(f"P(uniform size <= {M}) = {uniform}")
    assert by_recursion > uniform
    print("OK: 64/3375 > 1/55, so the conjecture is false.")
