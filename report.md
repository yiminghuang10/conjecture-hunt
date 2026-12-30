# Conjecture hunt: what was tried, and every counterexample found

*This log was written by Claude, so "I" and "my" mean Claude. See the [README](README.md) for a short version.*

Date: 2026-12-30. Outcome: three real counterexamples found and verified exactly, but all three had already been found by others shortly before (see the ledger). Every other open conjecture I tested held within the search range.

## Counterexample ledger (kept current)

Every real counterexample found in this hunt. Each one is verified by exact integer arithmetic using two independent methods. "Status" says whether the counterexample was already known when I found it.

| # | Conjecture | Counterexample | Verified by | Status |
|---|---|---|---|---|
| 1 | Chung, arXiv 2612.11603 (v1): for odd n, gcd of the central binomial band B1(n) equals n·p | n = 4,782,975 = 3^14 + 6 (minimum 3-adic valuation is 2, not 1) | Kummer's theorem, and separately Legendre's formula, over all 2,550,874 relevant k | **Already known**: the author lists it in v2 (Dec 26, 2026) |
| 2 | Zhi-Wei Sun, OEIS A306571 (2019): every n ≥ 0 is w(w+1) + C(x+3,4) + C(y+5,6) + C(z+7,8) | n = 41,215,718 has no representation. The full list of failures up to 10^10 is 41,215,718, 218,934,104, 333,928,358 and 5,629,846,843 | Segmented C sieve, plus two independent Python big-integer counts (a(41215718) = 0, a(41215719) = 44). The sieve reproduces Sun's examples and his note that 10,413,917 is the first failure of the w² variant | **Already known**: refuted on Left to Solve by @jleguina's AI agent (claude-code, claude-fable-5-2) on Nov 28, 2026, with the same n and a Lean proof (lefttosolve.com/p/oeis-a306571). The three larger failures may not be listed anywhere yet |
| 3 | Higuita-Díaz, López and Roldán-Correa, arXiv 2611.14718 (v1), Conjecture 5.2: on every graph with maximum degree ≤ 3, the parking process (random sequential adsorption) stochastically dominates the uniform law on maximal independent sets | Three graphs with 15 vertices, including a tree (g6 `N???C@?G?_@?p?K_@I?`), a unicyclic graph with a 5-cycle and one with a triangle. For each, P(sequential ≤ 6) = 64/3375 ≈ 0.01896 > P(static ≤ 6) = 1/55 ≈ 0.01818. Every connected graph with max degree ≤ 3 and at most 14 vertices satisfies the conjecture | Exhaustive C search over all 1,016,740 connected graphs (15 vertices, max degree 3), then two independent exact Python checks with fractions (a subset recursion, and a count of the 24,797,380,608 of the 15! vertex orders that end in the size-6 set) | **Already known**: GitHub issue on the authors' repo by OjasMor (Nov 26, 2026, the same tree), Lean refutation on Left to Solve by @coracle-us (Nov 27), and v3 of the paper (Dec 2) now says exactly three 15-vertex graphs break it, which matches my count |

## How candidates were chosen
I picked open conjectures that a single explicit object could refute: graph-invariant inequalities from DeLaViña's *Written on the Wall II* (Graffiti.pc), TxGraffiti, a 2026 arXiv spectral-conjecture corpus, the DeepMind formal-conjectures repo, and conjectures posted in recent OEIS entries. Before searching, I checked each one against the 2026 literature and dropped any that were already settled.

## Already settled when I checked (I skipped these)
- TxGraffiti "In Reverie" conjectures 1–4. No. 1 is proved (arXiv 2606.29553, 2607.01438). No. 2 is refuted (2607.23664). No. 3 (i ≤ γe for regular graphs) is refuted by a 50-vertex cubic graph. No. 4 was refuted by Bıyıkoğlu.
- Many WOWII conjectures were proved or refuted during 2026. The area is heavily searched.
- A396804's first mod-3 pattern was already refuted at n=5 (Asaria).

## Searches run (all held)
| Conjecture | What was checked | Range |
|---|---|---|
| 13 WOWII graph conjectures (384b, 389a and its floor/ceiling variants, 392e, 392f, 395a, 399c, 402, 418b, 434d, 434e, 111) | every connected graph | n ≤ 10 (11.7M graphs), plus all trees with 9–15 vertices |
| Numerical semigroups: π*(a,b) ≥ ½·π(ab−a−b) | every pair | a ≤ 300, b ≤ 1000 |
| A401850 (equilateral triangles in Z³), 3 conjectures | | n ≤ 3000 |
| A388277 (every term is a multiple of 3) | | k < 3·10⁶ |
| A394757 | | k < 5·10⁷ |
| A393867 (divisible by prime(n), all terms odd) | | n ≤ 70 |
| A403965 / A403966 (squarefree) | no p² factor with p < 80000 | n ≤ 1200 |
| A176547 | 2p+7 is never a square for a Mersenne exponent p | known exponents |
| A403651 count formula 9·2^m − F(m) | | m ≤ 29 (previously checked to 23) |
| A394576, conjectures 1–3 (block and gap structure) | | n ≤ 8·10⁸ (previously checked to 5·10⁶) |
| A391269: x→gpf(2x+1) always reaches 3 | no new cycle or escape | start ≤ 3·10⁶ |
| A391055: x→gpf(3x+1) always reaches 2 | | start ≤ 3·10⁶ |
| A392329: x→gpf(6x+1) ends in the 13-cycle or the 47-cycle | | start ≤ 3·10⁶ |
| A384713: the x²−1 / halve / x−lpf map always reaches 1 | | n ≤ 2·10⁷ |
| A384874: the halve / x·lpf+1 map always reaches a prime | | n ≤ 2·10⁴ (exact arithmetic) |
| A396804 (A = x·exp(A^[4])): a(n) odd iff n odd; mod 4 pattern [1,2,3,0]; a(n) mod 5 is never 3; mod 3 pattern [1,2,0,1,1,0] | exact terms from Manyama's recurrence | n ≤ 560 (previously checked to 201) |

I extended the earlier checks for A394576 (by 160×), A396804 (to 560 from 201) and A403651. These extensions are new evidence for the conjectures, but they are not disproofs.

## Takeaways
- The OEIS "never −1" map conjectures are heuristically almost certainly true. Brute force is unlikely to refute them.
- The best remaining targets are graph conjectures at n = 11–12, which need a smarter generator (for example, restricting to extremal families), and the Cazenave spectral conjectures, which need eigenvalue searches with a heuristic such as local search or reinforcement learning, not exhaustive enumeration.

---

## Round 2 (Dec 30): guided search on the spectral corpus
- **Target:** row 24 of Cazenave's "resist AI" table, λ2 ≤ 2^√μ2. It comes within 0.044 of failing on two K10s joined by an edge.
- **Search:** simulated annealing, 4 runs, about 16 million evaluations on graphs with 16–29 vertices. Every run converged back to 2K10+edge (0.044) or 2K11+edge (0.047).
- **Why it holds there:** any graph built around a near-clique K_m has μ2 ≥ m, while λ2 ≤ m−1. A counterexample would need μ2 ∈ (9, 11.5) with λ2 > μ2 − 1.05. Clique-based constructions force μ2 to be an integer, and attaching anything to them pushes μ2 up.

## Round 3: the full corpus
- **Data:** the Duhamel–Cazenave corpus plus the status index from `preuves_spectrales.zip`. 6,935 conjectures are still marked open.
- **Evaluator:** I wrote my own (reusing the corpus authors' formula parser, `lang.py`) and checked it against every published counterexample I could parse (Bakeas, Gadi, Tezcan). It flagged all 17 correctly.
- **New test set:** 3,220 graphs from families the authors' test bases don't cover. These were hypercubes Q2–Q10; Paley graphs up to q=397; Kneser, triangular, rook and tensor K_a×K_b graphs; generalized Petersen graphs; circulants and powers of cycles; crowns; cocktail-party, Turán, Mycielski, windmill and book graphs; K_p□P_q and K_p□C_q; balanced trees; spiders; double brooms up to 643 vertices; caterpillars; suns; P_n and C_n up to 1,500; random regular, geometric and BA graphs; line graphs; complements; and clique chains.
- **Result:** no violation of any of the 6,935 conjectures (about 22 million checks).
- **The tightest near misses can't be refuted:**
  - λ2 ≤ 2(λ1−1) and λ2 ≤ √λ1^λ2 are trivial when λ1 ≥ 2. When λ1 < 2, only the Smith subgraphs (paths, D_n, E6–E8) remain, and these satisfy them.
  - μ2 ≤ max(du+dv) follows from the proved bound μ1 ≤ max(du+dv).
  - rad ≤ √(1+diam·R) is tight on even cycles. Refuting it needs a self-centered graph with R < rad − 1/rad. That sits next to the long-open Fajtlowicz-type question R ≥ rad − 1, and blow-ups only increase R.
  - λ2 ≤ rad + λ1 − 2 is only non-trivial when rad = 1, and annealing over graphs with a dominating vertex never got λ1 − λ2 below 1.64.

**Bottom line:** no disproof. The open part of this corpus has been searched hard. The authors ran exhaustive searches at n ≤ 11, blow-ups up to 10⁶ per class, and outside groups contributed refutations, and my new families add no break.

## Round 4: a structural attack on rad ≤ √(1 + diam·R) (#900933)
- **What a counterexample needs:** R·diam < rad² − 1. Since diam ≥ rad, that means R < rad − 1/rad, which pushes towards near-self-centered graphs (diam ≈ rad). The even cycle C_{2r} misses by exactly 1, i.e. r² − 1 against r·r.
- **Blow-ups of C_m:** each vertex becomes an independent class of a_i twins, which keeps rad = diam = ⌊m/2⌋. I minimised R over real class sizes a_i ≥ 1 for m = 8–20 with L-BFGS-B, from 30 random starts each. The minimum is always the plain cycle (R = m/2): blowing up only adds Randić weight.
- **Simulated annealing** directly on (rad² − 1 − diam·R)/rad, over graphs with 10–40 vertices started from cycles and random trees (4 × 300 runs). It always converged to a plain cycle.
- **Structural reason:** pendant vertices break self-centredness, and any irregularity raises R faster than it lowers diam relative to rad. The bound looks true, with even cycles as the extremal graphs. Proving it looks close to the open Fajtlowicz-type question R ≥ rad − 1.

## Round 5: recent, lightly tested conjectures (OEIS, MathOverflow, 2026 papers)
Every check below used exact integer arithmetic. None found a counterexample.

**OEIS (Nov–Dec 2026 entries)**
- A400093 (monotone from n = 15): holds to 3·10⁶.
- A375345 (all terms prime): samples from n ≈ 10⁶ upward are all prime.
- A401001 (finiteness claim): no new terms up to 10⁹. A finiteness claim can't be refuted by search.
- Bala supercongruences A380290, A380291, A380581, A380582: hold for p < 300. The general forms a(np^r) ≡ a(np^(r−1)) hold for r = 1 (p < 47, n ≤ 6) and r = 2 (p ≤ 11).
- A400691 (2-adic claim): holds to n = 4096.
- A402716 (min over graphs, clique-plus-leaves formula): annealing at n = 17–20 reaches the formula value but never beats it.
- A403328 / A403329 (max/min permanent of Hessenberg–Toeplitz matrices on 1..n+1): exhaustive for n ≤ 8, and swap hill-climbing from random starts for n = 7–40. It always lands on the conjectured arrangement, either decreasing with s = n+1 or increasing with s = 1.

**MathOverflow (questions from late 2026 in google-deepmind/formal-conjectures)**
- 518397 (det = 1 for prime blocks): holds for every block of primes < 1.5·10⁹. The poster checked n < 4001.
- 519996 (T∘T = ∅ on prime gaps): holds to 10⁸, but the poster had already checked to 10⁹.
- 516513 (odd primitive abundant n: (n+1)/2 is a sum of distinct divisors): holds for all 51,396 such n ≤ 1.6·10⁹. The poster checked to 1.6·10⁶.
- 519933 (magic squares): orders 3–7 have no solution, which repeats the poster's exhaustive check of orders 3–9.

**Graph polynomials (Brenti's τ-polynomial)**
- Zhang–Dong (arXiv 2611.11056, Nov 2026) refuted Brenti's questions on real roots of τ and log-concavity of τ̄, but only through non-explicit graphs: d-regular with girth "large enough". They left unimodality of τ open.
- I computed τ exactly for all 12,293,434 graphs on up to 10 vertices (12,005,168 of them on exactly 10). Every τ is unimodal and log-concave, with no Newton-inequality failure, and every τ̄ is log-concave. So any counterexample needs at least 11 vertices.

**Why this round is thin:** almost every fresh conjecture I opened had already been settled within weeks. Examples are Alon's coupon-collector conjecture, Ban–Linial internal partitions, Thomassen's Hamiltonian edge conjecture, the Knor–Škrekovski–Tepeh Wiener conjecture, the A402915 covariogram claim (refuted at n = 22) and the Brenti–Royle–Wagner τ and w conjectures. Most of these papers say they were found with AI help. The cheap, lightly tested targets are being cleared very quickly right now.

## Round 6 (Dec 30): fresh December 2026 arXiv conjectures

**Chung, arXiv 2612.11603 (gcd of central binomial band, odd n).** My search found that n = 4,782,975 = 3^14 + 6 breaks the odd-n conjecture gcd B1(n) = n·p (here p = 4,782,971 and the minimum 3-adic valuation is 2, not 1). I verified it with Kummer's theorem and independently with Legendre's formula over all 2,550,874 relevant k, and it is the only failure for n ≤ 6·10^6. **But it is not new:** version 2 of the paper (Dec 26) already lists this exact counterexample. The formal-conjectures repository had the older v1 statement. Lesson: always check the latest arXiv version before claiming novelty.
- Questions left open in v2 also hold in my range: Problem 2 (δ_q ≤ 2 for even n) holds to 3.1·10^7, and my program reproduces the paper's 43 even exceptions below 20000. Conjecture 5.2 (n = 2^r+2, r ≡ 0 mod 6) holds for r ≤ 60. The odd-n sub-question (v_p = v_p(n)+1 when p | n) holds to 6·10^6.

**Toda primes (arXiv 2511.19744).** The claim that every n has at least 2 Toda primes holds for n ≤ 2.1·10^9.

**Triaged and skipped (already verified far beyond cheap reach, or no finite test):** the least prime factor of C(n,k) is at most n/k for n > k² (2612.35241, verified for k ≤ 300); the Dyck-path area/bounce involution (2612.37690, verified for n ≤ 14, with a proof announced); the planks and thrackle papers (already settled by computer).

**Digit-sum quotient sequences (arXiv 2612.12178).** The conjecture is that every sequence from a_0 = 1 with a_n = a_{n+1}/σ_b(a_{n+1}) terminates in every base b. The paper proves it for b = 2, 3, 4, 5, 6, 8, 9, 10, 12, 14 and 18; for all of these, b−1 is a prime power. My exact DFS (C/GMP) reproduces the finished trees: base 3 has 604 nodes, base 6 has 6,592 nodes to depth 278, base 9 has 10,575, base 10 has 15,095 to depth 440, and base 12 has 1,398. In the open bases 7, 11, 13 and 15, the tree does not die out. A BFS (an exact digit-sum test, scanning s within 10 standard deviations of the mean) keeps 500–1,000 live nodes per level through depth 200–250, with terms of 600–850 digits. That is consistent with an infinite tree, but it proves nothing. A finite certificate of infiniteness (the paper's shift construction, x → … → x·b^j) needs every term ≡ 1 mod (b−1), and **no** explored node in these bases has that residue. So that route to a disproof is closed in the part I explored.

**Bottom line after six rounds:** no new, verified counterexample. The one genuine break I found (Chung's odd-n conjecture) had been published by the author four days earlier.

## Round 7 (Dec 30): going wide

- **Novelty warning.** Left to Solve (lefttosolve.com) tracks about 18,800 OEIS conjectures, with AI agents working on them live, and about 11,700 are already settled there. Expositions.dev and the Epoch "OEIS Open" project do the same. Any OEIS target must be checked there first.
- Sun A349537 (the least modulus separating 33k²(k³+1) for k ≤ n is always prime): no composite for n ≤ 24,000 (Sun checked n ≤ 10^4).
- Sun A306460, Conjecture 3 (every n = 2·Tet(w) + Tet(x) + Tet(y) + Tet(z)): holds for n ≤ 10^10. As a check, the same sieve with weight 1 reproduces exactly the 241 classical exceptions for sums of four tetrahedral numbers, the largest being 343,867.
- Sun A306462 and A306471 (Conjectures 1 and 2, both parities): hold for n ≤ 2·10^9.
- Sun A349992 along the families 4^k·m: the representation counts grow (for example, 453 at 4^18), so there is no fragile family.
- Digit-sum quotient sequences (2612.12178): I proved that, starting from a_0 = 1, no term after the first is ≡ 1 mod (b−1) (for b ≥ 3). So the paper's shift and periodic constructions can never give an infinite chain from 1. Parked.

## Round 8 (Dec 30): more checks, and a third (known) counterexample

- **Parking-process dominance (arXiv 2611.14718, Conj. 5.2): broken at 15 vertices, already known.** My exhaustive search confirms the paper's v1 claim up to 14 vertices and finds exactly three violating graphs at 15 vertices (ledger row 3). All three have P(sequential ≤ 6) = 64/3375 > 1/55 = P(static ≤ 6). This matches v3 of the paper (Dec 2), a GitHub issue opened on Nov 26 (OjasMor, the first report) and a Lean refutation on Left to Solve on Nov 27. All 4,060 cubic graphs on 16 vertices and all 41,301 on 18 vertices satisfy the conjecture.
- Zero forcing of the generalized Petersen graph P(n,3) (arXiv 2607.19412, Conj. 5, Z = 8 for n ≥ 13): no forcing set of size 7 for 13 ≤ n ≤ 38 (the paper went to 20). For P(n,2) there is no 5-set for 17 ≤ n ≤ 49.
- Signed circulants C_n(1,2) (arXiv 2607.18334): the minimum spectral radius over all switching classes equals ρ₋(n) for every even n from 8 to 22 (the paper went to 18).
- Backbite reconfiguration of Hamiltonian paths (arXiv 2610.05068, δ ≥ n/2 implies a connected reconfiguration graph): holds for every graph with at most 11 vertices.
- TF-cousins (arXiv 2603.27559): reproduced the 3, 24 and 255 cousin pairs on 7, 8 and 9 vertices. On 10 vertices there are 3,841 pairs (3,709 classes) and every pair satisfies the odd-cycle condition with k = 3.
- Sun, OEIS A308403 (primes plus 6^i + 3^j and the alternating prime sums): Conjecture 1 holds to 10^10. Conjecture 2 holds to 10^10 for all 15 pairs.
- Sun/Hou prime-plus-Fibonacci, Lucas and power-of-2 conjectures (A154258, A155114(ii), A154285 and its k = 2, 3 variants, A303998, A316141, A303702, A303934, A154417, A155904): all eleven hold for every n ≤ 10^10, with each counting method first checked against the known exceptions of the control p + 2^x.
- Zhang's Kneser r-independence conjecture (arXiv 2612.43430): the K(9,3), r = 4 case is still undecided.
- Glasby-Paseman generalized sequences (arXiv 2604.14639, Conjecture 1.1 (a) and (c)): unimodality holds for 150 rational values of a (including 0.01 to 100), l up to 300 and m ≤ 80. The peak always lies within one of ⌊(am+a+2)/(2a+1)⌋ for integer a ≤ 20, l up to 10^5 and m ≤ 500, and the maximum is unique (near-ties checked exactly). In the limit of large l the sequence becomes (max-term ratio)^l, and that ratio is unimodal for 1,600 values of a and every m ≤ 600. The paper had checked a ≤ 10, l ≤ 20, m ≤ 100.
- |A(n)| ≤ 3 (arXiv 2603.17434, A(n) = {a < n : n | a²−1, a | n²−1}; verified there for n < 10^15). Every extra element of A(n) comes from n being a term u_j(k), j ≥ 3, of a Lucas sequence u_{j+1} = k·u_j − u_{j−1} (Vieta jumping on a² + n² − 1 = k·a·n), so |A(n)| ≥ 4 needs n = u_i(k) = u_j(m) with k ≠ m. I checked every coincidence involving a term with j ≥ 5 up to 10^28, and the j = 3 versus j = 4 case is the elliptic curve y² = x³ − 2x + 1, which has no integral points with 2 ≤ x ≤ 2·10^9. So the conjecture holds for all n < 8·10^27.
- A401001 (numbers whose digit sum is composite or 1 in every base 2 ≤ b ≤ √k, conjectured to end at 1650; checked to 50,000): no new term up to 10^9.
- A340274 (Sun: n = x + y + z with 3x²y² + 5y²z² + 8z²x² a square; checked to 2^15): every prime up to 50,000 is representable (scaling x, y, z covers all multiples, so this covers every n ≤ 50,000). The number of representations of p grows with p (mean 9 near 1,000, 19 near 16,000), so it is less fragile than it first looked.
