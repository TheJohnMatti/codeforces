# codeforces

My Codeforces solutions, algorithm library, and a contest toolchain tuned for an Apple Silicon Mac
(Apple clang, no extra installs).

```
problems/     problemset solutions
contests/     contest solutions, one folder per round
lib/          algorithm library (#include "seg_tree.hpp"; inlined on submit)
templates/    solution / brute / generator templates
include/      local-only headers: <bits/stdc++.h> for clang, debug.h
cf            the toolchain (one stdlib-only Python file)
```

## Setup (once)

```bash
./cf install     # symlinks cf into ~/.local/bin
cf doctor        # checks compiler, precompiled headers, editor, listener port
```

Then install the **Competitive Companion** extension in Chrome. It sends problems and their sample
tests to `cf listen` (port 27121, its default), so there's nothing to configure.

## Contest flow

```bash
cf listen                    # leave running; click the (+) on the contest page
cd contests/<round>          # every problem is there with its samples
cf t a                       # test A: sanitizer build, all samples, diff on failure
cf w a                       # or: re-test on every save
cf sub a                     # tests pass → copy bundled code → open submit page, ⌘V
```

In VS Code, **⌘⇧B** tests the file you're editing; the other commands are under
*Tasks: Run Task* (`cf: watch`, `cf: stress`, `cf: submit`, …).

## Commands

| command | does |
|---|---|
| `cf listen` | receive problems from Competitive Companion → file from template + samples, opens it |
| `cf new 2043` | scaffold every problem in contest 2043 (via the Codeforces API; no samples) |
| `cf new name` | new `name.cpp` from the template |
| `cf t [prob]` | compile and run every test in `tests/<prob>/` (verdict, time, memory, diff) |
| `cf t -f [prob]` | same with `-O2` and no sanitizers: real timing, TLE/MLE checks |
| `cf t -k 2` | run only test 2 |
| `cf w [prob]` | watch mode: re-run on save |
| `cf r [prob]` | run with your keyboard as stdin (or `cf r a < input.txt`) |
| `cf a [prob]` | add a test case (paste input, then expected output) |
| `cf s [prob]` | stress test vs `<prob>.brute.cpp` with inputs from `<prob>.gen.cpp` (scaffolds both the first time) |
| `cf c [prob]` | bundle `lib/` includes, check it compiles like on Codeforces, copy to clipboard (`-p` prints) |
| `cf sub [prob]` | run tests, copy, open the submit page (`-y` skips tests) |
| `cf o [prob]` | open the problem statement |
| `cf clean` | delete `.cache/` |

`[prob]` defaults to the most recently edited `.cpp` in the current folder, and accepts a path, a
file name, or any unique prefix (`cf t c` → `c_sums_on_segments.cpp`; `cf t c1` for C1).

## What the local build does

- **`<bits/stdc++.h>` works.** Apple clang ships libc++, which doesn't have it; `include/bits/stdc++.h`
  provides it, plus `std::__lg` and signed `std::__gcd`, which libc++ lacks. Local only: Codeforces
  uses its own GCC copy.
- **Sanitizers by default.** `cf t` builds with AddressSanitizer + UBSan + libc++ debug hardening,
  so out-of-bounds indexing (even within a vector's capacity), signed overflow, use-after-free,
  dereferencing `end()`, and stack overflow stop with a message and *your* file:line instead of a silent WA.
- **Codeforces-size stack.** macOS gives 8 MB, so a 1e6-deep DFS crashes locally but passes on
  Codeforces. Builds link with a 256 MB stack (512 MB for the sanitizer build, which uses bigger frames).
- **Fast edit → result loop.** Precompiled `<bits/stdc++.h>` (compile ~0.25 s instead of ~0.9 s),
  binaries cached by content hash, and new binaries are pre-launched once so macOS's first-run check
  (~200 ms) doesn't land in test #1's timing. Cached re-runs take ~60–140 ms.
- **Fair comparison.** Tokens are compared ignoring whitespace, `YES`/`yes`/`Yes` are equal, and floats
  match within 1e-6.
- **Stress tests run in parallel** on every core (~700 tests/s for small cases); the first failing
  input is saved as a regular test (`tests/<prob>/stress-<seed>.in`).

`dbg(x, v, mp)` prints `[a.cpp:17] x = 5 | v = [1, 2, 3] | mp = {1: 2}` to stderr, and `dbgarr(a, n)`
prints the first n elements. It handles nested containers, pairs/tuples, `__int128`, bitset and
optional. Both compile to nothing on Codeforces.

## Library

`#include "seg_tree.hpp"` (etc.) right after the template prelude, which is the `using namespace std;`
and `using ll` lines. `cf c` / `cf sub` inline the headers so you submit one file. Some pairs define the
same names, so don't include both: `seg_tree` and `lazy_seg_tree` (`SegTree`), `ntt` and `arithmetic` (`modpow`).

## Config

Environment variables: `CF_STD` (default `c++20`), `CF_CXX` (default `clang++`), `CF_EDITOR`
(default `code`; `none` disables opening files). Flags and limits are at the top of `cf`.
Tests in `tests/` and the build cache in `.cache/` are git-ignored.
