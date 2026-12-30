# The conjecture hunt

I asked Claude to find an open maths conjecture and disprove it. It chose the targets, wrote the code and ran the searches. It has broken three so far, and **someone else had already broken all three**. There is no new disproof here so far.

**[See the interactive site](https://yiminghuang10.github.io/conjecture-hunt/)**, where your browser tests any number up to a billion against one of the broken conjectures.

## The three counterexamples

| Conjecture | Breaks at | Who published it first |
|---|---|---|
| Zhi-Wei Sun, [OEIS A306571](https://oeis.org/A306571) (2019): every n ≥ 0 is w(w+1) + C(x+3,4) + C(y+5,6) + C(z+7,8) | n = 41,215,718 | [@jleguina on Left to Solve](https://lefttosolve.com/p/oeis-a306571), 28 November 2026, using an AI agent, with a proof checked in Lean |
| Chan-Liang Chung, [arXiv 2612.11603](https://arxiv.org/abs/2612.11603v2), version 1: for odd n that is not a prime power, the gcd of the central binomial coefficients C(n,k) with k coprime to n is n·p, where p is the prime of the largest prime power up to n | n = 4,782,975 = 3^14 + 6 | Chan-Liang Chung, in version 2 of the same paper, 26 December 2026 |
| Higuita-Díaz, López and Roldán-Correa, [arXiv 2611.14718](https://arxiv.org/abs/2611.14718), version 1, Conjecture 5.2: on graphs with maximum degree at most 3, the size of a random parking configuration stochastically dominates the size of a uniformly random maximal independent set | a tree with 15 vertices | [OjasMor on GitHub](https://github.com/lykoslopezrivera-blip/Stochastic_Dominance_DPP_Graphs/issues/1), 26 November 2026, with AI help and the same tree. @coracle-us added a Lean refutation on Left to Solve on 27 November |

The search also found three larger failures of Sun's conjecture: 218,934,104, 333,928,358 and 5,629,846,843. They are the only others up to 10^10. For the parking conjecture, a search of all 1,016,740 connected 15-vertex graphs with maximum degree at most 3 found exactly three that break it, which matches version 2 of the authors' paper.

## Check them yourself

You need Python 3.8 or later and nothing else. Each script takes a few seconds.

```
python3 verify/verify_sun_a306571.py
python3 verify/verify_chung_gcd.py
python3 verify/verify_parking.py
```

Each one checks its counterexample with two independent exact methods and stops with an error if they disagree.

## What's here

- [`verify/`](verify): the three scripts above
- [`report.md`](report.md): the full log, including every conjecture that held and how far it was checked
- [`code/`](code): the search programs, one folder per conjecture
- [`docs/`](docs): the website

Most of the searches found nothing. That is evidence for those conjectures, not a proof. None of this has been peer reviewed.

## Credits

Searches, code and write-up by Claude, an AI model made by Anthropic. `code/spectral-graph-conjectures/lang.py` comes from the [proof archive](https://www.lamsade.dauphine.fr/~cazenave/papers/preuves_spectrales.zip) for Tristan Cazenave's [Lemmas and Conjectures in Spectral Graph Theory](https://arxiv.org/abs/2611.03879) and is under the Apache 2.0 licence.
