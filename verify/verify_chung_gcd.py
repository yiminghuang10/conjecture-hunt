"""Check the counterexample to the odd-n conjecture in arXiv:2612.11603v1.

Write n = p^e + b with p^e the largest prime power <= n. B1(n) is the set of
C(n,k) with b < k < n-b and gcd(n,k) = 1. The conjecture said that
gcd B1(n) = n*p for odd n that are not prime powers.

At n = 4,782,975 = 3^14 + 6 the 3-adic valuation of the gcd is 2, while
v_3(n*p) = 1, so the gcd is not n*p. The minimum valuation is computed over
every relevant k in two ways: Kummer's theorem (count borrows in base q) and
Legendre's formula (valuations of factorials). Standard library only.
"""
from math import gcd

N = 3 ** 14 + 6


def factor(m):
    out, d = {}, 2
    while d * d <= m:
        while m % d == 0:
            out[d] = out.get(d, 0) + 1
            m //= d
        d += 1
    if m > 1:
        out[m] = out.get(m, 0) + 1
    return out


def kummer(n, k, q):
    """Number of borrows when k is subtracted from n in base q."""
    borrows = borrow = 0
    while n:
        borrow = int(n % q < k % q + borrow)
        borrows += borrow
        n //= q
        k //= q
    return borrows


def factorial_valuations(n, q):
    """v[m] = v_q(m!) for m <= n, using v_q(m!) = m//q + v_q((m//q)!)."""
    v = [0] * (n + 1)
    for m in range(q, n + 1):
        v[m] = m // q + v[m // q]
    return v


if __name__ == "__main__":
    pe = N
    while len(factor(pe)) != 1:
        pe -= 1
    (p, e), = factor(pe).items()
    b = N - pe
    ks = [k for k in range(b + 1, N - b) if gcd(N, k) == 1]
    print(f"n = {N:,} = {factor(N)}, p^e = {p}^{e}, b = {b}, {len(ks):,} values of k")
    assert (p, e, b, len(ks)) == (4_782_971, 1, 4, 2_550_874)

    expected = {3: 2, 5: 2, 63_773: 1, p: 1}
    for q, want in expected.items():
        by_kummer = min(kummer(N, k, q) for k in ks)
        v = factorial_valuations(N, q)
        by_legendre = min(v[N] - v[k] - v[N - k] for k in ks)
        conjectured = factor(N).get(q, 0) + (q == p)
        assert by_kummer == by_legendre == want
        note = "" if want == conjectured else "   <-- differs"
        print(f"v_{q}(gcd) = {want}, conjecture predicts {conjectured}{note}")
    print("OK: 9 divides the gcd but not n*p, so the conjecture is false.")
