# Training log

## Day 1 · 2026-11-30 · six topics, no warm-up

Topics (shuffled, not mapped to problems): convex hull trick · SOS DP · prefix-function automaton · xor trie · inclusion–exclusion / Stirling numbers · constructive removal rule

| # | problem | rating | result | time | hints | WAs |
|---|---|---|---|---|---|---|
| 1 | [1919D 01 Tree](https://codeforces.com/problemset/problem/1919/D) | 2100 | solution given | | hint 1: run it in reverse; debug: equal merge + set dedup; hint 2: priority queue of ready elements; then full code | |
| 2 | [165E Compatible Numbers](https://codeforces.com/problemset/problem/165/E) | 2200 | AC | fast once it clicked | hint 1: answer every mask at once; hint 2: the recurrence | 0 |
| 3 | [1721E Prefix Function Queries](https://codeforces.com/problemset/problem/1721/E) | 2200 | solution given | | hint 1: key the table by content (hashing route); hint 2: table[state][letter]; binary search on border length refuted; then full explanation + code | |
| 4 | [1625D Binary Spiders](https://codeforces.com/problemset/problem/1625/D) | 2300 | AC (idea alone; WA from 2 bugs, found by stress test) | | 0 | 1 |
| 5 | [1342E Placing Rooks](https://codeforces.com/problemset/problem/1342/E) | 2300 | AC (reduction theirs; surjection count recalled as Stirling, then derived by inclusion–exclusion) | | hint 1: what "every empty cell attacked" forces; then discussion: overlap of the two cases, column-choice weights depend on occupied count, why both closed-form attempts overcount | several (2 overcounting formulas, then 2 bugs) |
| 6 | [1083E The Fair Nut and Rectangles](https://codeforces.com/problemset/problem/1083/E) | 2400 | AC | | hint 1: DP over the last chosen rectangle in x order; then named the convex hull trick themselves | not reported |

The topic for each problem is in `spoilers.md`. Read a line only after you've solved that problem.

Replaced before starting: 1946D, 1934D1 and 1849E (too much overlap with each other and with yesterday).

Notes:
- 1919D: first modeled it without the one-0-edge/one-1-edge constraint. Correct move: delete x when a neighbor is x−1, largest first, with a priority queue of ready elements.
- 165E: the push/pull popcount idea missed the low-popcount × low-popcount case. After the recurrence hint, wrote the superset-direction SOS on their own (store at ~a, push down, query a) and trimmed the bit width to max(a). Understood the technique, not just copied it.
- 1625D: found the whole structure alone: group by bits above k's top bit h (across groups xor > k), and at most 2 per group (3 in a group means two agree on bit h too, xor < 2^h). Pair inside a group by a max-xor trie walk. WA came from a leftover debug print (`v == 14`) and from skipping the group with key 0 when it had no valid pair (it still contributes 1).
- 1342E: reduction was theirs: one rook per row (×2 for k > 0; the overlap is all n! permutation placements, all at k = 0), pairs = n − occupied columns, so c = n − k columns, answer 2·C(n,c)·surj(n,c). Two wrong closed forms first: C(n,c)·cⁿ (counts maps that miss chosen columns) and "lock a representative per column" (counts each placement Π sᵢ times, not a constant, so it can't be divided out). Misremembered the Stirling recurrence (correct: S(n,k) = k·S(n−1,k) + S(n−1,k−1)) and labeled vs unlabeled (surj = k!·S). Code bugs: binomial index off by one after shifting the loop variable; k! applied twice. Also `int k` overflows (k ≤ n(n−1)/2 ≈ 2e10).
- 1721E: plain KMP continuation TLEs (rollback breaks the amortization; s = a^1e6, t = b). Needs the automaton table[state][letter], or the hashing route.
- 1083E: refuted several greedies first (angle sort, reversed, static and dynamic contribution scores, pop-the-top). After the DP hint, saw the max over j as lines with slope -x_j and intercept f_j queried at decreasing y_i, so a deque works. The back-pop test needs `__int128`.

## Day 2 · set 2026-12-22 · six topics, two of them retries

Topics (shuffled, not mapped to problems): xor basis · min cut · constructive removal order (retry) · suffix array / suffix automaton · DP with lazy segment tree · automaton DP (retry)

| # | problem | rating | result | time | hints | WAs |
|---|---|---|---|---|---|---|
| 1 | [963B Destruction of a Tree](https://codeforces.com/problemset/problem/963/B) | 2000 | | | | |
| 2 | [1015F Bracket Substring](https://codeforces.com/problemset/problem/1015/F) | 2300 | | | | |
| 3 | [833B The Bakery](https://codeforces.com/problemset/problem/833/B) | 2200 | | | | |
| 4 | [1101G (Zero XOR Subset)-less](https://codeforces.com/problemset/problem/1101/G) | 2300 | | | | |
| 5 | [123D String](https://codeforces.com/problemset/problem/123/D) | 2300 | | | | |
| 6 | [1082G Petya and Graph](https://codeforces.com/problemset/problem/1082/G) | 2400 | | | | |

## Day 3 · set 2026-12-22 · seven topics, all new, harder (user asked for more aggressive)

Day 2 results not reported yet when this was set.

Topics (shuffled, not mapped to problems): centroid decomposition · Aho–Corasick · orientation / cross product · DSU with rollback · FFT / NTT · bipartite matching · Möbius / divisor inclusion–exclusion

| # | problem | rating | result | time | hints | WAs |
|---|---|---|---|---|---|---|
| 1 | [1254C Point Ordering](https://codeforces.com/problemset/problem/1254/C) | 2300 | AC (idea alone; asked only to verify it) | | 0 | not reported ("easy ac") |
| 2 | [1139E Maximize Mex](https://codeforces.com/problemset/problem/1139/E) | 2400 | AC | | graph model and day reversal theirs; Kuhn's algorithm derived with guidance; library header given | not reported ("pretty easy ac") |
| 3 | [1202E You Are Given Some Strings...](https://codeforces.com/problemset/problem/1202/E) | 2400 | AC | | full idea alone (forward + reversed automaton, sum over the split point); debugging help on the counts, last line of the fix given | several, one on test 15 |
| 4 | [914E Palindromes in a Tree](https://codeforces.com/problemset/problem/914/E) | 2400 | | | | |
| 5 | [1251F Red-White Fence](https://codeforces.com/problemset/problem/1251/F) | 2500 | | | | |
| 6 | [1043F Make It One](https://codeforces.com/problemset/problem/1043/F) | 2500 | | | | |
| 7 | [1140F Extending Set of Points](https://codeforces.com/problemset/problem/1140/F) | 2600 | | | | |

Notes:
- 1254C: split by the side of line 1-2, take the largest-area point on each side as the peak, split again by the sign against the peak, sort each piece by area. At most 3n-7 queries. Got there from the query budget: signs alone would need n log n.
- 1139E: modeled values vs clubs unprompted and knew Hall's theorem, but not how to compute with it. First idea (sort values by edge count) is sufficient but not necessary: counts miss overlap between neighborhoods. Derived augmenting paths from a small example, then found the reversal alone (adding edges keeps a matching valid, removing doesn't). O((min(n,m) + d) * E).
- 1202E: saw the reduction right away. The bugs were all in the count of patterns ending at a node: (1) totals and links computed during insertion, so memoized links went stale; (2) only pattern ends inherited counts; (3) duplicates re-added the link's count; (4) followed one link instead of the whole chain; (5) read the raw memo field before it was computed; (6) used the parent's link total instead of the link's own. Correct: total(v) = cnt(v) + total(link(v)), after the trie is complete.
