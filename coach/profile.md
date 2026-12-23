# Coaching profile

Living assessment. Updated after each day's results. See `log.md` for the daily sets and `syllabus.md` for topic coverage.

## Level

- **Estimate (2026-11-30):** solves ~2000–2100 alone; 2200 needs a nudge; 2300+ needs the key idea handed over.
- **Goal for this block:** solve 2200 alone consistently, with 2300 reachable using 1 hint.

## Evidence so far

| problem | rating | result | notes |
|---|---|---|---|
| 2068E Porto vs Benfica | 2800 | AC with full explanation, then rebuilt from memory | understood every layer (tree-parent argument, generalized Dijkstra, small-to-large); rebuilt it with 2 hint rounds |
| 1574D The Strongest Build | 2000 | AC after one MLE | brute force + Zobrist hash was right; bug: hash set never filled |
| 2040E Control of Randomness | 2100 | AC on first submit, no WA | after a claim-checking discussion; disproved own wrong claim fast |
| 2114G Build an Array | 2200 | needed the full solution | had the pieces (odd part, neighbor interaction), couldn't put the formula together |
| 1342E Placing Rooks | 2300 | AC after hint 1 + discussion | reduction to surjections was theirs; stuck on counting "every chosen column used" exactly; 2 overcounting formulas, then 2 code bugs |
| 1083E Fair Nut and Rectangles | 2400 | AC after hint 1 | needed the DP state (last chosen rectangle); recognized the convex hull trick and the monotone deque from the recurrence |
| 1254C Point Ordering | 2300 | AC, idea alone, 0 hints | constructive interactive geometry; used the query limit to work out that areas must do the sorting, then split at the peak to make area monotone |
| 1139E Maximize Mex | 2400 | AC with guidance on the tool | matching was new: derived augmenting paths through guided questions; graph model and reversed days were theirs |
| 1202E You Are Given Some Strings... | 2400 | AC, idea alone, debugging help | Aho–Corasick learned for this problem; the reduction was instant, the link-total recurrence took several rounds |
| 1625D Binary Spiders | 2300 | AC, idea alone, 0 hints; 1 WA from 2 bugs | built the case split on the first differing bit vs k's top bit, then the grouping and the at-most-2-per-group bound |

## Strengths

- **Graphs, trees, data structures.** Takes in heavy machinery and can rebuild it.
- **Expected value on trees.** 2040E first try.
- **Counterexamples.** Kills own wrong claims quickly by building an adversarial case.
- **Rigor.** Asks *why* a technique works (Dijkstra non-oscillation, small-to-large bound), not just what.

## Weaknesses (technical gaps we're training)

1. **Modeling into structure**, especially constructive, arithmetic or bitwise problems: spots the right objects but can't turn them into a formula or rule (2114G, 1919D). Counterexample: 1254C, structured alone. Techniques: fix the pivot; reverse the process; brute-force small cases to find the pattern.
2. **STL semantics in edge cases:**
   - a `set` with a value-only comparator silently dedups;
   - `multiset::erase(key)` removes every equal element;
   - a container queried but never filled (1574D).

   - lazy memoization: values cached before the structure is complete, or a memo field read directly instead of through its getter (1202E).

3. **Classical counting identities not at hand:** surjections via inclusion–exclusion, the Stirling recurrence (multiplier on the wrong term), labeled vs unlabeled boxes (k!·S). Counting "exactly / every X covered" by picking a representative overcounts by a non-constant factor (1342E); the fix is inclusion–exclusion over the uncovered set.

## Coaching rules

- **Breadth mode** (user request, 2026-11-30): treat the user as a genius who needs little repetition.
  Cover every topic in `syllabus.md` as fast as possible:
  - Each day: 7 distinct topics, mostly new ones (raised from 5–6 on 2026-12-22 at the user's request).
  - No warm-ups.
  - One solid solo solve marks a topic done.
  - A failed topic gets one retry within 3 days, on a different problem.
  - Ratings: 2300–2600 from Day 3 on.
- List the day's topics shuffled and not mapped to problems. Working out which tool fits is part of the exercise. The mapping goes in `spoilers.md`.
- Coaching content is CP knowledge only: techniques, proofs, counterexamples, complexity, implementation details. No process, habit or mindset notes.
- Hints only, as a ladder (smallest hint first), unless the user explicitly asks for the solution. If a technique is new to them, the first hint may name it and link a primer.
- Don't explain why a problem was picked until it's solved.

## Backlog (picked earlier, not yet attempted)

- 2206C Upside Down Dijkstra (2200)
- 1938J There and Back Again (2100)
- 2129C3 Interactive RBS, hard version (2300; read C1/C2 first)
- 1993F1 Dyn-scripted Robot, easy version (2400)
