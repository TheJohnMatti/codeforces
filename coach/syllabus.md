# Syllabus: every topic, one solid solve each

Mode: **breadth, minimal repetition.**
- A topic counts as done after one solo solve around 2200 or higher.
- A failed topic gets one retry within 3 days, on a different problem, and then we move on.
- Each day covers 7 distinct topics, mostly new ones.
- Ratings: 2300–2600 from Day 3 on.

Legend:
- ✅ solved alone
- 🟨 seen: solved with help, or in the repo without evidence
- 🎯 in today's set
- ⬜ not yet

## Techniques
- ✅ greedy with an exchange argument (2040E)
- ✅ randomized hashing / Zobrist (1574D)
- 🟨 small-to-large merging (2068E)
- 🟨 fix the pivot + prefix/suffix (2114G)
- ✅ interactive (1254C; 2193G in repo)
- 🟨 constructive: find the invariant or removal rule (1919D needed the code) 🎯 retry 963B
- ✅ reverse the process (1139E) (undo steps are local when forward steps have many choices)
- ⬜ binary search on the answer · ⬜ parallel binary search · ⬜ two pointers / sliding window
- ⬜ meet in the middle · ⬜ divide & conquer / CDQ · ⬜ sqrt decomposition
- ⬜ contribution technique · ⬜ offline sweep line · ⬜ ternary search

## Dynamic programming
- 🟨 bitmask DP (453B in repo) · 🟨 tree DP (2193H, 1338D in repo) · 🟨 slope trick (in repo)
- 🟨 SOS DP (165E: 2 hints, then wrote the superset version unprompted. No retry; mix it into a harder problem later, e.g. 1208F) · 🟨 convex hull trick (1083E: AC after a hint on the DP state; the hull part was theirs) · ⬜ Li Chao
- ⬜ digit DP · ⬜ rerooting · ⬜ interval DP · ⬜ broken profile
- ⬜ divide & conquer optimization · ⬜ Knuth optimization · ⬜ Aliens trick (WQS)
- ⬜ matrix exponentiation · ⬜ knapsack tricks (bitset, multiplicity)

## Data structures
- 🟨 DSU (506D in repo)
- ✅ xor trie + split on k's top bit (1625D: idea alone, 0 hints; WA was 2 implementation bugs)
- ⬜ Fenwick tree · ⬜ segment tree with custom merge · 🎯 lazy propagation · ⬜ segment tree beats
- ⬜ persistent segment tree · ⬜ merge-sort tree · ⬜ sparse table · ⬜ monotonic stack/queue
- 🎯 DSU with parity / rollback · ⬜ implicit treap · ⬜ Mo's algorithm · ⬜ pbds ordered set

## Graphs
- ✅ BFS trees · 🟨 Dijkstra and generalized Dijkstra (2068E)
- ⬜ 0-1 BFS · ⬜ MST and Kruskal tricks · ⬜ LCA / binary lifting · ⬜ Euler tour + segment tree
- ⬜ HLD · 🎯 centroid decomposition · ⬜ DSU on tree · ⬜ virtual tree
- ⬜ SCC / condensation · ⬜ 2-SAT · ⬜ bridges / articulation points / BCC · ⬜ Euler path
- ⬜ functional graphs · 🎯 max flow / min cut · 🟨 bipartite matching (1139E: Kuhn derived with guidance, AC) · ⬜ König / Hopcroft–Karp · ⬜ min-cost flow

## Strings
- 🟨 prefix function / KMP automaton (1721E: solution given) 🎯 retry 1015F
- ⬜ Z-function · ⬜ polynomial hashing · 🟨 Aho–Corasick (1202E: idea alone, debugging help; next step is DP over the automaton) · ⬜ Manacher
- 🎯 suffix array + LCP / suffix automaton (both explained 2026-12-04 from the suffix trie: SA+LCP = flattened suffix tree, SAM = minimized trie by endpos, link tree of SAM(S) = suffix tree of rev(S). Needs a solve.)

## Math
- ✅ expected value / probability on trees (2040E)
- 🟨 inclusion–exclusion / Stirling numbers (1342E: AC after hint 1 + discussion; derived the surjection sum and its (1−1)^m proof. Retry: an inc-exc count where the "bad events" aren't symmetric, or Stirling via NTT for a full row)
- ⬜ modular inverses and binomials · ⬜ sieve / factorization · 🎯 Möbius / divisor inclusion–exclusion
- ⬜ CRT · ⬜ Catalan / bijections · ⬜ Burnside · ⬜ linearity-of-expectation tricks
- 🎯 xor basis (GF(2)) · ⬜ Gaussian elimination · 🎯 FFT / NTT · ⬜ Sprague–Grundy games

## Geometry
- 🟨 circle and area formulas (2172I in repo)
- ✅ cross product / orientation (1254C) · ⬜ convex hull · ⬜ sweep-line geometry
