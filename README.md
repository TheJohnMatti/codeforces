# codeforces

My Codeforces solutions, algorithm library, and a contest toolchain that runs on macOS (Apple
clang) and Windows (MinGW g++) from the same checkout, with no installs beyond a compiler.

```
problems/     problemset solutions
contests/     contest solutions, one folder per round
lib/          algorithm library (#include "seg_tree.hpp"; inlined on submit)
templates/    solution / brute / generator templates
include/      local-only headers: <bits/stdc++.h> shim, debug.h
cf            the toolchain (one stdlib-only Python file)
```

## Setup (once)

**macOS** — nothing to install; Apple clang is enough.

```bash
./cf install     # symlinks cf into ~/.local/bin
cf doctor        # checks compiler, precompiled headers, editor, listener port
```

**Windows** — needs MinGW-w64 g++ (`winget install BrechtSanders.WinLibs.POSIX.UCRT` or MSYS2) and
Python 3.9+, both on PATH.

```bash
python cf install   # writes cf.cmd + a Git Bash shim into %USERPROFILE%\.local\bin
                    # and adds that folder to your user PATH
cf doctor           # in a NEW terminal, so the PATH change is live
```

Then install the **Competitive Companion** extension in Chrome. It sends problems and their sample
tests to `cf listen` (port 27121, its default), so there's nothing to configure.

## Contest flow

```bash
cf listen                    # leave running; click the (+) on the contest page
cd contests/<round>          # every problem is there with its samples
cf t a                       # test A: hardened build, all samples, diff on failure
cf w a                       # or: re-test on every save
cf sub a                     # tests pass → copy bundled code → open submit page, ⌘V / Ctrl+V
```

In VS Code, **⌘⇧B** / **Ctrl+Shift+B** tests the file you're editing; the other commands are under
*Tasks: Run Task* (`cf: watch`, `cf: stress`, `cf: submit`, …).

## Commands

| command | does |
|---|---|
| `cf listen` | receive problems from Competitive Companion → file from template + samples, opens it |
| `cf new 2043` | scaffold every problem in contest 2043 (via the Codeforces API; no samples) |
| `cf new name` | new `name.cpp` from the template |
| `cf t [prob]` | compile and run every test in `tests/<prob>/` (verdict, time, memory, diff) |
| `cf t -f [prob]` | same with `-O2` and no hardening: real timing, TLE/MLE checks |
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

- **`<bits/stdc++.h>` works everywhere.** Apple clang ships libc++, which has no such header;
  `include/bits/stdc++.h` provides it, plus `std::__lg` and signed `std::__gcd`, which libc++
  lacks. Under libstdc++ (MinGW) it shadows the real header, so its include list is kept a
  superset of it. Local only: Codeforces uses its own GCC copy.
- **The debug build catches what a WA won't tell you.** `cf t` turns on everything the toolchain
  has, so out-of-bounds indexing (even within a vector's capacity), use-after-free, dereferencing
  `end()` and iterator misuse stop with a message instead of a silent wrong answer:
  - macOS: AddressSanitizer + UBSan + libc++ hardening, reporting *your* file:line.
  - Windows: `_GLIBCXX_DEBUG`, which covers container bounds and iterator misuse. MinGW ships no
    sanitizer runtime, so signed overflow and use-after-free go uncaught there; `cf doctor` says
    so. (`_GLIBCXX_DEBUG` changes `std::vector`'s layout, which upsets `__gnu_pbds` —
    `CF_NO_GLIBCXX_DEBUG=1` downgrades it to plain `_GLIBCXX_ASSERTIONS`.)
- **Codeforces-size stack.** macOS gives 8 MB and Windows 1 MB, so a 1e6-deep DFS crashes locally
  but passes on Codeforces. Builds link with a 256 MB stack (512 MB for a sanitizer build, whose
  frames are bigger).
- **Crashes are named, not numbered.** A POSIX signal or a Windows NTSTATUS becomes "stack
  overflow: infinite recursion, or a huge local array" rather than `0xC00000FD`.
- **Fast edit → result loop.** Precompiled `<bits/stdc++.h>` (clang `.pch`, GCC `.gch`), binaries
  cached by content hash, and on macOS new binaries are pre-launched once so the first-run check
  (~200 ms) doesn't land in test #1's timing. Cached re-runs take ~60–140 ms.
- **Fair comparison.** Tokens are compared ignoring whitespace, `YES`/`yes`/`Yes` are equal, and floats
  match within 1e-6.
- **Stress tests run in parallel** on every core (~700 tests/s on macOS, ~200/s on Windows, where
  spawning a process costs more); the first failing input is saved as a regular test
  (`tests/<prob>/stress-<seed>.in`).

`dbg(x, v, mp)` prints `[a.cpp:17] x = 5 | v = [1, 2, 3] | mp = {1: 2}` to stderr, and `dbgarr(a, n)`
prints the first n elements. It handles nested containers, pairs/tuples, `__int128`, bitset and
optional. Both compile to nothing on Codeforces.

## Library

`#include "seg_tree.hpp"` (etc.) right after the template prelude, which is the `using namespace std;`
and `using ll` lines. `cf c` / `cf sub` inline the headers so you submit one file. Some pairs define the
same names, so don't include both: `seg_tree` and `lazy_seg_tree` (`SegTree`), `ntt` and `arithmetic` (`modpow`).

## Config

Environment variables: `CF_STD` (default `c++20`), `CF_CXX` (default `clang++` on macOS, `g++`
elsewhere), `CF_EDITOR` (default `code`; `none` disables opening files), `CF_PCH=0` (skip
precompiled headers), `CF_NO_GLIBCXX_DEBUG=1` (see above). What the compiler supports is probed
once and cached in `.cache/toolchain-*.json`; the rest of the flags are at the top of `cf`.

Tests in `tests/` and the build cache in `.cache/` are git-ignored. The precompiled headers are
big — around 150 MB each, so ~300–450 MB once debug, fast and the submit check have all run.
`cf clean` deletes the lot.
