# Conjecture hunt: search and verification code

Code behind `../report.md`. C programs compile with `gcc -O3 -march=native -fopenmp file.c -lm` (add `-lgmp` where `gmp.h` is included). Python needs `sympy`, `networkx`, `numpy` and, for the Kneser case, `ortools`. Graph enumeration uses nauty (`nauty-geng`, `nauty-labelg`, `nauty-pickg`). Each folder name says which conjecture it tests. Outputs and downloaded data are not included.

These are research scripts, kept as they were run apart from a few file paths. For a clean check of the three counterexamples, use `../verify/` instead.

## The counterexamples (all three turned out to be already known)

The parking-process one is in `parking-process-dominance/`, listed further down.

### 01-chung-binomial-gcd: Chung, arXiv 2612.11603 v1 (odd n, gcd of B1(n))
- `cb.c`, `cbe.c`: fast search over n for the gcd of the binomial row. They compute p-adic valuations from base-q digit sums (Kummer), so no big integers are needed. This search found n = 4,782,975 = 3^14 + 6.
- `cb2.py`: checks the paper's Conjecture 5.2 (n = 2^r + 2 with 6 | r) for r ≤ 60, using base-q digit sums.
- `ver.py`: checks the counterexample n = 4,782,975 exactly: it factors n and its neighbours and uses Legendre's formula to find the smallest 3-adic valuation over all 2,550,874 relevant k.
- `toda.c`: a helper for a related prime-count check from the same round.

### 02-sun-A306571-and-tetrahedral: Sun, OEIS A306571 (and A306460, A306462, A306471)
- `pr.c`: segmented bitset sieve for n = w(w+1) + C(x+3,4) + C(y+5,6) + C(z+7,8). Mode 0 is A306571 itself. Modes 1 and 2 are the square and triangular variants. It finds the failures 41,215,718, 218,934,104, 333,928,358 and 5,629,846,843 below 10^10.
- `verify571.py`: two independent exact Python methods (big integers, no floating point) confirming a(41215718) = 0 and a(41215719) = 44.
- `tet.c`: c·Tet(w) + three tetrahedral numbers (A306460 Conjecture 3). Validated by reproducing the 241 known exceptions for c = 1.
- `bs.c`: modes 1–4 for A306462, A306471 and its Conjecture 2 (r = 0, 1).

## Other searches (none found a counterexample except `parking-process-dominance`)
- `prime-plus-sparse-set-A308403-etc/`: `ps.c` covers A308403 and its 15 variant pairs {a,b}, using alternating prime sums. `gs.c` is a generic "prime + sparse sumset" bitset tool for A154258, A154285 (and its k = 2, 3 variants), A155114, A303702, A303934, A303998, A316141, A154417 and A155904. Mode 13 is a control that reproduces the known de Polignac exceptions 127, 149, 251…. `brute.py` is an independent brute-force cross-check. `runall.sh` is the 10^10 batch.
- `zero-forcing-petersen/zf.c`: exhaustive zero-forcing search on the generalized Petersen graph P(n,k) (arXiv 2607.19412). It reproduces the paper's table and finds no 7-vertex forcing set of P(n,3) for 13 ≤ n ≤ 37.
- `signed-circulants/sc.py`: exhaustive minimum spectral radius over all 2^(n+1) switching classes of C_n(1,2) (arXiv 2607.18334).
- `parking-process-dominance/rsa.c`: exact laws of random sequential adsorption against the uniform maximal-independent-set law (arXiv 2611.14718). It reproduces the paper's counts (2 and 33 exceptions on 6 and 7 vertices) and checks every max-degree-3 graph.
- `parking-process-dominance/exact.py` and `exact2.py`: **counterexample verifiers** (ledger row 3). Usage: `python3 exact.py 'N???C@?G?_@?p?K_@I?'`. exact.py computes both laws with fractions; exact2.py counts the vertex orders that end in the smallest maximal independent set and enumerates every subset. Both give 64/3375 > 1/55 at k = 6.
- `backbite-reconfiguration/bb.c`: connectivity of the backbite reconfiguration graph of Hamiltonian paths for graphs with minimum degree ≥ n/2 (arXiv 2610.05068). It skips graphs that contain a squared Hamiltonian path, which the paper's theorem already covers.
- `tf-cousins-cdc/`: `cdc.c` builds canonical double covers, `pairs.sh` groups graphs by canonical CDC (reproducing the paper's 3 / 24 / 255 TF-cousin pairs on 7 / 8 / 9 vertices), and `check.py` tests the odd-cycle conjecture of arXiv 2603.27559 on every pair.
- `kneser-r-independent/`: `kn.py` and `kn2.py` compute exact r-independence numbers of Kneser graphs with CP-SAT, for Zhang's conjectures in arXiv 2612.43430.
- `A349537-least-modulus/`: `lm3.c` is the parallel least-modulus search for A349537. `lm.c` and `lm2.c` are earlier versions.
- `A349992-families/sc.c`: representation counts along 4^k·m families for A349992, A349661, A350012 and A349942.
- `digit-sum-quotient/`: exact DFS (`ds.c`, GMP) and window BFS (`bf.c`, `ds2.c`) for the digit-sum quotient trees of arXiv 2612.12178.
- `spectral-graph-conjectures/`: the graph zoo, blow-ups and simulated annealing used on the Cazenave spectral conjecture corpus (arXiv 2611.03879), with sanity checks. `lang.py` is not ours: it is copied unchanged from the authors' archive under the Apache 2.0 licence (see `third_party_LICENSE_Apache-2.0.txt`). To run these, unzip [preuves_spectrales.zip](https://www.lamsade.dauphine.fr/~cazenave/papers/preuves_spectrales.zip) in this folder.
- `early-rounds-*`: scripts from rounds 1–5 (OEIS and MathOverflow conjectures, the Brenti τ-polynomial, covering and magic-square problems). File names give the OEIS A-number or MathOverflow question id. See the matching round in `../report.md`. `early-rounds-tau-families/` calls a small chromatic-polynomial program, `chrom`, whose source was not kept, so those scripts do not run as they are.
- `A-of-n-lucas-coincidences/an.py` and `curve.c`: the |A(n)| ≤ 3 conjecture (arXiv 2603.17434), reduced to coincidences between Lucas-sequence terms (an.py) and integral points on y² = x³ − 2x + 1 (curve.c).
- `glasby-paseman/`: screens of Conjecture 1.1 in arXiv 2604.14639 (gp.py for unimodality, gpc.py for the peak position, gph2.py for the large-l limit, exactgp.py for exact checks of near-ties).
- `prime-plus-sparse-set-A308403-etc/a401.c` and `s340.c`: A401001 and A340274.
