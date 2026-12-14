# Contributing to xstd-misc

## Workflow

When adding or changing a public utility:

1. Add or update the relevant header under `include/xstd/`.
2. Add or update matching tests under `test/src/`, at the header's path; CMake creates one test executable per `.cpp`
   file in that directory. [Test suite requirements](#test-suite-requirements) has the layout.
3. Build and test locally (see below).
4. Update the feature table and examples in [README.md](README.md) when the public API changes. Each ```` ```cpp ```` block
   there is compiled as a test, so an example includes what it uses and declares what it names.
5. Give a new public entity its row in the relation table of [`doc/reference/index.md`](doc/reference/index.md), in the
   working draft's order, and a new header its reference page under `doc/reference/`, listed in `mkdocs.yml`'s `nav`.
6. Give a new header's reference page an `### Example` section before *See also*: a short program of typical use, at
   `examples/<group>/<header>.cpp`, and what it prints, at `<header>.out` beside it, which is written by running the
   example, never by hand. The page pulls both in with a `--8<--` line, so no code is copied into it. An entity with a
   counterpart on cppreference.com ports that page's example instead; see [License](#license).

## What a PR must satisfy before it can merge

This repository enforces its quality bar through CI rather than through review discretion. A PR is mergeable once every required check below is green; none of these are aspirational:

- **Every compiler/platform leg passes.** See the table in [README.md](README.md) for the current matrix (GCC, MinGW, s390x, Clang, Clang libc++, Android, Emscripten, Apple Clang, iOS, Clang-CL, MSVC). Every leg a pull request runs is required, including every `Development` leg (`17-SVN`, `24-SVN`, `2026-Preview`), the `libc++` legs and the `Clang-CL` VS 2022 legs: xstd tracks the development channel deliberately and none of these are advisory. On a pull request each ladder builds only its floor and ceiling rungs, in Debug, while the single-purpose legs beside it run as they are; the weekly canary builds every rung and build type on `main`. [The CI matrix](#the-ci-matrix) says which legs run beyond the table, and which a pull request does not run.
- **`clang-tidy` is clean.** The [Clang-Tidy workflow](.github/workflows/clang-tidy.yml) runs the checks in [`.clang-tidy`](.clang-tidy) with `WarningsAsErrors: '*'` over the public headers, so any finding fails the job outright - there is no "advisory, fix later" mode.
- **MSVC's `/analyze` is clean.** The [MSVC-Analyze workflow](.github/workflows/msvc-analyze.yml) fills the same role on the MSVC side, on the three rungs the `msvc` ladder covers.
- **Line and branch coverage stay at 100%, project-wide and for the PR's own diff.** [`codecov.yml`](.github/codecov.yml) sets both the `project` and `patch` Codecov status checks to a 100% target with zero tolerance, backed by the [Coverage workflow](.github/workflows/coverage.yml)'s own `gcovr --fail-under-line 100 --fail-under-branch 100` gate. New code needs a test that exercises every line and branch it adds; existing coverage may not regress.

  Excluded from that bar, by the shared workflow: `assert(...)` contract checks, whose failure path is undefined behavior by design; compiler-synthesized `= default;` members, to which gcov cannot attribute a hit counter however often they run; the exception-unwinding branches gcov attaches to any call that could throw; and a line holding nothing but a closing brace, which carries no code of yours, only the unwind resume for a function with a local to destroy.

  **Code that cannot be tested does not get an exemption; it gets commented out.** If you cannot reach a line from a test, comment it out and say why, so that whoever uncomments it has to write the test. Where a line is reachable but leaves no coverage data behind, as the death test's abort in `format/detail/throw_format_error.hpp` does, a `GCOVR_EXCL_START`/`GCOVR_EXCL_STOP` pair around it, or a `GCOVR_EXCL_LINE` on it, drops it from the denominator rather than counting it as reached, with a comment saying why. A `GCOVR_EXCL_LINE` marker has to sit on the line it excludes, above or below it does nothing, and `grep -rn GCOVR_EXCL include/` is the whole list of such concessions. Keep it short.

  Keep an `assert` on a line of its own, as the library does. The workflow drops assert branches by matching the start of a line, so an assert sharing a line with real code keeps a branch no test can take.

  Write a conditional across lines rather than packing it onto one. gcov counts per line, so a single-line `if`/`else` can only read as wholly covered or wholly uncovered, and a half-tested one reads as covered.
- **No sanitizer failures.** The [Sanitizers workflow](.github/workflows/sanitizers.yml) runs ASan+LSan, UBSan and the implicit-conversion sanitizer, against both libstdc++ and libc++. Leak detection is on.
- **The standard libraries' own tests pass.** The `std_test_suites` legs of the [GCC](.github/workflows/gcc.yml), [Clang libc++](.github/workflows/clang-libc++.yml) and [MSVC](.github/workflows/msvc.yml) workflows run libc++'s, libstdc++'s and the MSVC STL's tests of `to_underlying` and the hashes against xstd's, the MSVC STL's alone under MSVC - see [Standard library test suites](#standard-library-test-suites) below.
- **The public headers stay self-sufficient.** Each header is compiled as its own translation unit (see `test/CMakeLists.txt`); don't rely on include order from another header.
- **A public header's compile cost does not grow unremarked.** The [Compile budget workflow](.github/workflows/compile-budget.yml) compiles each public header on its own under Clang, on a pull request that changes `include/`, and compares it with the base: it fails when a header's preprocessed lines, class template instantiations or function template instantiations grow by more than 5%, and reports the frontend's time beside them without gating on it. It is not a required check: growth the change earns is said so in the pull request, and the table in the job's summary shows which header grew and by how much.
- **The README's examples compile.** `test/CMakeLists.txt` writes each ```` ```cpp ```` block of [README.md](README.md) to a translation unit of its own, `readme.example<n>`, built with the tests' warnings on every leg.
- **The reference's examples print what their pages show.** [`examples/CMakeLists.txt`](examples/CMakeLists.txt) builds each example written here, and [`examples/cppreference/CMakeLists.txt`](examples/cppreference/CMakeLists.txt) each one ported from cppreference.com, with the tests' warnings on every leg. CTest runs each as `example.<group>.<header>` or `example.cppreference.<page>`, and [`examples/check_output.cmake`](examples/check_output.cmake) compares what it prints with the `.out` beside it, line endings aside. The site build fails on a header page with no Example section and on an example no page shows.
- **The documentation site builds.** The [Pages workflow](.github/workflows/pages.yml) runs `mkdocs build --strict` over the README and `doc/`, which fails on a link to a page or an anchor that does not exist, and deploys the site from `main`.
- **The library stays a leaf.** `test/CMakeLists.txt` fails the configure step if any public header includes `<xstd/ints/...>` or `<xstd/bits/...>`. A facility that needs one of them belongs in that library, not here.
- **What no compiler checks holds.** The [Audit workflow](.github/workflows/audit.yml) runs cpp-ci's audit: every workflow stub is what [`.github/cpp-ci.toml`](.github/cpp-ci.toml) renders, and every other workflow is listed there as this repository's own; every name an include's trailing comment lists is one its file uses; and every `ranges::` says whose ranges it means. Edit the manifest, never a rendered stub, and render with `python3 -I "$(tools/cpp-ci.sh)/.github/actions/audit/stubs.py" --write`. `tools/ci-local.sh audit` runs the whole audit.
- **The headers are layered.** The same job runs [rhalbersma/cpp-ci](https://github.com/rhalbersma/cpp-ci)'s layering action over [`tools/layering.toml`](tools/layering.toml), which names each folder's kind. It fails if the shared `include/xstd/misc/detail/` includes a public xstd-misc header, if two folders under `include/xstd/misc/` include each other's headers, directly or through others, if any header but an umbrella includes a public header, or if a folder's own `detail/` header is included from another folder, and on a folder the configuration does not classify.
- **`clang-format` is clean.** The [Clang-Format workflow](.github/workflows/clang-format.yml) runs `clang-format --dry-run --Werror` over every header, test source and example against [`.clang-format`](.clang-format), so any diff fails the job. Run `clang-format -i` on changed files before pushing, with **version 22 or newer**: before 22, clang-format reads `{ a * b }` in a requires-expression as a pointer declaration. The style file is the one xstd-ints, xstd-misc and xstd-bits share, byte for byte. The repository-wide reformats are listed in [`.git-blame-ignore-revs`](.git-blame-ignore-revs); `git config blame.ignoreRevsFile .git-blame-ignore-revs` makes a local `git blame` skip them, which GitHub's blame view does unasked.
- **Workflow files pass `actionlint`.** The [Actionlint workflow](.github/workflows/actionlint.yml) validates GitHub Actions syntax and expressions.
- **The documented consumption methods work.** The [Consumption workflow](.github/workflows/consumption.yml) builds a consumer using `find_package`, `add_subdirectory`, and `FetchContent`.
- **CodeQL analysis is clean.** The [CodeQL workflow](.github/workflows/codeql.yml) runs the C/C++ `security-extended` query suite.

Match the surrounding code's style by eye where `.clang-format` doesn't have an opinion, including the Boost Software License header comment at the top of every source and workflow file.

## The CI matrix

The matrix follows the channel model used by [apt.llvm.org](https://apt.llvm.org/): **stable** is the established
release, **qualification** the newest release still being qualified, and **development** the current development
branch. These are tested across the three main compiler families, the three main standard libraries and the three
main desktop platforms, with MinGW, Apple Clang and Clang-CL filling out the remaining combinations. The
[README](README.md#continuous-integration) records the versions assigned to each channel.

`Apple Clang` has no `Development` entry because Apple doesn't publish Apple Clang dev snapshots the way LLVM does; that row tests the latest stable Xcode release from each of the two supported series. `MinGW` has none either: WinLibs publishes no GCC trunk build between stable branches, and the shared workflow drops that rung with a notice rather than failing, so the row names the two that actually run.

The `s390x` row is the one big-endian leg: GCC 15's s390x cross compiler, in Debug, with the
tests run under QEMU's user-mode emulator. Emulation is several times slower than native, yet
it runs on every pull request, and the weekly canary dispatches it on `main`.

The `Android` row builds with NDK r30 for arm64-v8a at API 35, 36 and 37, Android 15, 16 and 17, in Debug at
`-O1`: each level's bionic declarations and the NDK's libc++, with the tests statically linked and run under QEMU's
user-mode emulator rather than on a device. The `iOS` row builds for the iOS Simulator at the deployment targets of
iOS 18, 26 and 27, which turn libc++'s availability markup on, each with the newest Xcode on the macOS image that
carries that release's simulator, and runs the tests on that release's own runtime. Both run on every pull request,
and the weekly canary dispatches them on `main`.

The `Web` row runs one Emscripten release on the stable rung, in Debug: wasm32 under node,
where `size_t` is 32 bits but 64-bit integers keep their 8-byte alignment. The GCC workflow
adds a second 32-bit leg, i686 with GCC `-m32`, where `size_t` is 32 bits and there is no
`__int128`. The MSVC workflow adds a third, x86 with VS 2026 in Debug, where `size_t` is 32
bits and 64-bit members keep their 8-byte alignment under MSVC's own ABI.

The GCC, Clang with libc++ and MSVC workflows each add a `std_test_suites` leg, on the stable rung in Debug, that runs
the standard libraries' own tests of the entities with a counterpart: see
[Standard library test suites](#standard-library-test-suites).

## Test suite requirements

Keep a focused test source for each public function, concept, and trait, mirroring its header path under `test/src/`. A source matching an umbrella header (for example, `concepts.cpp`, `type_traits.cpp`, or `utility.cpp`) tests only identities that span several focused facilities.

The library itself needs no dependency. Its opt-in hashing headers need the header-only [Boost.Hash2](https://www.boost.org/doc/libs/latest/libs/hash2/) 1.89+, which [`vcpkg.json`](vcpkg.json) lists and the test suite finds. The suite has a few more, and none of those are needed to *use* xstd-misc:

| Tool | Needed for | Notes |
| :--- | :--------- | :---- |
| A conforming C++20 compiler | everything | Same requirement as the library; see the table in [README.md](README.md) for the versions under CI |
| [CMake](https://cmake.org/) 3.30+ | configuring and building | `cmake_minimum_required` in [`CMakeLists.txt`](CMakeLists.txt); CTest ships with it. Noble's is 3.28; `setup-toolchain.sh` installs the version the workflows pin, from [`tools/cmake-requirements.txt`](tools/cmake-requirements.txt) |
| [Boost.Test](https://www.boost.org/doc/libs/latest/libs/test/) 1.70+ | the unit tests under `test/src/` | The floor the CMake project asks for, shared with the other xstd repositories; declared in the checked-in [`vcpkg.json`](vcpkg.json) manifest, the `*-vcpkg` presets pick it up from a `VCPKG_ROOT`-configured vcpkg, or install it with your system package manager |
| [Boost.Unordered](https://www.boost.org/doc/libs/latest/libs/unordered/) | the tests running `xstd::hasher` in an open-addressing container | Found quietly: without it those tests compile to a placeholder, so CI installs it through the [`vcpkg.json`](vcpkg.json) `test` feature |
| [gcovr](https://gcovr.com/) | reproducing the coverage gate | `setup-toolchain.sh` installs the coverage job's version, hash-pinned in cpp-ci's `install-gcovr` action |
| `clang-tidy` and `run-clang-tidy` | reproducing the clang-tidy gate | Only for the workflow below |
| `clang-format` 22+ | the formatting gate | Run `clang-format -i` on changed files before pushing; older versions read `{ a * b }` in a requires-expression as a pointer declaration |
| [MkDocs Material](https://squidfunk.github.io/mkdocs-material/) | building the documentation site | Hash-pinned in [`tools/mkdocs-requirements.txt`](tools/mkdocs-requirements.txt); `ci-local.sh`'s site leg installs it into a virtual environment of its own |

### Layout and naming

The test tree mirrors the header tree, and `test/CMakeLists.txt` fails configuration if it ever stops doing so: `include/xstd/misc/functional/digest.hpp` is answered by `test/src/misc/functional/digest.cpp`. The rule runs one way: every public header needs a source, `detail/` excepted, being machinery rather than interface, exercised through the public header that includes it. It does not forbid a source that answers no header.

**Suites nest directory-wise.** One `BOOST_AUTO_TEST_SUITE` per path component under `test/src/`, the file stem included, each component PascalCased. That makes the suite path the CTest target id, so a failing target says where to look: `test/src/misc/functional/digest.cpp` is the target `misc.functional.digest`, in the suites `Misc` / `Functional` / `Digest`.

**Cases are declarative.** A case name is a sentence about what holds, with the thing under test as the implied subject: `TheDefaultAlgorithmIsXxh3_128InLittleEndianBytes`, `SeedsAreExplicit`, `ADigestIsNotAHashAlgorithm`. A name that only says which members were exercised (`Observers`, `Operators`, `Constructors`) names where the test looked rather than what it claims, and reads as nothing at all in a failure log. A conformance check may be the predicate itself, since that already is the claim: `IsRegular`, `IsTrivial`.

## Getting a toolchain

Ubuntu 24.04 ships GCC 13, clang 18, CMake 3.28 and Boost 1.83, and none of them is what CI builds with: GCC 13
rejects `-std=c++2c`, `CMakeLists.txt` asks for CMake 3.30, clang-format before 22 reads `{ a * b }` in a
requires-expression as a pointer declaration, so it calls files dirty that are clean against
[`.clang-format`](.clang-format), and Boost 1.83 has no Boost.Hash2, which the library itself needs.
[`tools/setup-toolchain.sh`](tools/setup-toolchain.sh) brings a container as close to the GitHub Actions ladders as
an Ubuntu box gets, every rung of [README.md](README.md)'s matrix and the Boost CI resolves. It runs cpp-ci's own
`tools/setup-toolchain.sh`, from a checkout at the commit the workflows pin that [`tools/cpp-ci.sh`](tools/cpp-ci.sh)
fetches once into `~/.cache/cpp-ci`, so the rungs come from the same toolchain table CI's jobs read, and adds what is
this repository's own:

- GCC 15 and 16 from the Ubuntu toolchain PPA, and the GCC trunk snapshot the development rung uses, as `g++-17`;
- clang 22, 23 and trunk, as `clang++-24`, each with its clang-tidy, and clang-format 22 and libc++ 22, from apt.llvm.org;
- GCC 15's 32-bit multilib, for the i686 leg;
- the same clang-format 22 as an unversioned `clang-format`, CMake and the coverage job's gcovr, from PyPI, pinned by
  hash;
- actionlint at the release the actionlint job installs, and vcpkg at the commit CI's jobs check out, for
  `CI_LOCAL_DEPS=vcpkg`;
- Boost 1.92's Hash2, Test and Unordered, the libraries [`vcpkg.json`](vcpkg.json) asks for, built by GCC 15 from
  Boost's CMake release tarball, checked against the SHA-256 Boost publishes, into `/usr/local`.

```sh
tools/setup-toolchain.sh
```

apt's libc++ packages exclude one another, so libc++ stays at 22; the script names the command that swaps in another
for a libc++ leg of a newer rung. The script is idempotent, so re-running it on a warm container is safe.

In a [Claude Code cloud](https://code.claude.com/docs/en/claude-code-on-the-web) session, the repository's
SessionStart hook, [`.claude/hooks/session-start.sh`](.claude/hooks/session-start.sh), runs it before the session
starts, so every session starts with the rung in place and nothing has to be configured. Its output goes to
`/tmp/xstd-setup-toolchain.log`. An environment's setup script can run it too, once per container before any session,
and the hook then finds the rung installed. That field holds a script rather than a command, and it runs from outside
the checkout, so it needs a shebang and an absolute path:

```sh
#!/usr/bin/env bash
set -euo pipefail
for dir in /home/user/*/; do
        script="${dir}tools/setup-toolchain.sh"
        if [ -x "$script" ]; then
                exec "$script"
        fi
done
echo "setup-toolchain.sh not found in any checkout under /home/user" >&2
exit 1
```

The field is configured on the environment, not in this repository, and one environment serves every repository it
opens — so each of them needs this script at this path.

## Building and testing locally

Two paths, and which one you want depends on whether you are developing xstd-misc or only checking that it configures,
installs and consumes. The library is header-only, so without the tests there is nothing to find and nothing to compile:

```sh
cmake --preset no-tests
cmake --build --preset no-tests
```

The full suite needs Boost.Test, from the table above, and a compiler from the ladders. Name it: on Ubuntu 24.04 the
default `c++` is GCC 13, which rejects `-std=c++2c`. With what `setup-toolchain.sh` installs, no vcpkg is needed:

```sh
cmake -S . -B build -DCMAKE_CXX_COMPILER=g++-15
cmake --build build --parallel
ctest --test-dir build --output-on-failure --parallel
```

The repository also provides CMake presets for common local configurations. They name no compiler, so `CXX` picks it
on the first configure:

```sh
CXX=g++-15 cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

The `*-vcpkg` presets additionally resolve the Boost dependency through vcpkg, using the toolchain at `VCPKG_ROOT`:

```sh
CXX=g++-15 cmake --preset dev-vcpkg
cmake --build --preset dev-vcpkg
ctest --preset dev-vcpkg
```

The Boost.Test that `setup-toolchain.sh` builds is GCC 15's, and serves the released rungs, GCC 15 and 16 and clang 22
and 23. A compiler on another standard library, on the trunk snapshot's libstdc++ or on a 32-bit target needs a
Boost.Test built for it: linked with libc++ or with GCC 17's libstdc++, GCC 15's fails before the first test, on a
corrupted parameter. CI gets one from vcpkg, which builds Boost with the compiler under test. Locally, cpp-ci's `tools/boost-test.sh` builds
the framework from the installed headers with the compiler and flags given, in about a minute, and prints the `-D` that
makes the suite use it; `ci-local.sh` does this for each such leg:

```sh
cmake -S . -B build-libcxx -DCMAKE_CXX_COMPILER=clang++-22 -DCMAKE_CXX_FLAGS=-stdlib=libc++ -DCMAKE_EXE_LINKER_FLAGS=-stdlib=libc++ \
      "$("$(tools/cpp-ci.sh)/tools/boost-test.sh" build-boost-test-libcxx clang++-22 -stdlib=libc++)"
```

Before a push, [`tools/ci-local.sh`](tools/ci-local.sh) runs the GitHub Actions jobs' Linux legs on what
`setup-toolchain.sh` installs, so a change is green here before it waits on CI's runners. The legs from cpp-ci's shared
workflows run through cpp-ci's `tools/ci_local.py`, from the same pinned checkout, which reads them from this
repository's workflow stubs, so a leg a stub adds or drops is added or dropped here too; this repository's own legs,
audit, draft and site, run in `ci-local.sh` beside them:

- the suite on GCC 15, 16 and 17-SVN, and on clang 22, 23 and 24-SVN, each clang on its own rung's libstdc++;
- the libc++ 22 leg, and the i686 leg, at `-m32` in Debug;
- libc++'s, libstdc++'s and the MSVC STL's tests of what xstd-misc mirrors, on GCC 15 and on clang 22;
- the coverage gate, the suite on GCC 15 with `--coverage`, held to 100% of lines and branches by the coverage job's
  `gcovr` command;
- clang-tidy 22, 23 and 24-SVN, each on GCC 15's libstdc++ as the clang-tidy job compiles, with that job's passes:
  the generated per-header units, each public header on its own, and the test sources;
- the sanitizer ladder's legs on the stable rung: ASan and LSan, and UBSan, on GCC 15; ASan on clang 22 with libc++;
  UBSan and implicit conversions on clang 22;
- the three consumption models, the format gate, actionlint and the audit's checks;
- the draft check, which no workflow runs: it fetches the working draft the headers cite from
  [cplusplus/draft](https://github.com/cplusplus/draft), at that draft's tag, and `tools/check-draft-wording.py` checks
  that each definition copied from it still reads as the cited paragraph does, token for token;
- the site, built as the Pages workflow builds it.

Legs run cheapest first, and the run stops at the first failure; `--keep-going` runs them all regardless. `--quick`
is the set to pass before a commit, and a full run is the one to pass before a push. Each leg logs to
`build/ci-local/<leg>.log`, and the run ends in one line per leg. The suite legs build in Debug where the stub lists
it, as the pull-request ladders do.

The dependencies come from what `setup-toolchain.sh` installs, the Boost in `/usr/local`, and a leg on libc++, on the
trunk snapshot's libstdc++ or on i686 builds a Boost.Test of its own first. That works on a machine whose network
refuses the source archives vcpkg's Boost ports download, as a Claude Code cloud container's does. `CI_LOCAL_DEPS=vcpkg`
resolves them through vcpkg instead, as CI does. `CPP_CI_DIR` runs a cpp-ci checkout of your own in place of the pinned
one.

```sh
tools/ci-local.sh --quick                        # before a commit
tools/ci-local.sh                                # before a push or a pull request
tools/ci-local.sh gcc-17-svn clang-tidy-24-svn   # the legs named
tools/ci-local.sh --list                         # every leg, in the order a full run takes them
```

MinGW, Android, Emscripten, Apple Clang, iOS, clang-cl and MSVC have no Linux equivalent, and the libc++ and sanitizer
legs of the rungs above the stable one stay CI's; `--list` names the legs a full run takes. CodeQL is CI's alone. The
coverage and clang-tidy gates are also given on their own below.

### Reproducing the coverage gate

```sh
tools/ci-local.sh coverage
```

The leg builds and runs the suite on GCC 15 at `-O0` with `--coverage`, then runs cpp-ci's own gate,
`.github/actions/gcovr/gcovr.sh`, checked out at the commit the workflows pin. The exclusion patterns and bars are
therefore the Coverage workflow's, not a copy of them.

### Reproducing the clang-tidy gate

`tools/ci-local.sh clang-tidy-22` runs the clang-tidy job's passes on the stable rung. By hand, over the generated
per-header units:

```sh
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
run-clang-tidy -quiet -p build "$PWD/build/test/header_self_sufficiency/.*"
```

### Building the documentation

[`mkdocs.yml`](mkdocs.yml) serves the README as the site's index and the pages under `doc/` beside it, and
[`tools/mkdocs_hooks.py`](tools/mkdocs_hooks.py) points each relative link, written for GitHub, at the page the site
serves for it, or at its file on GitHub. The hook also fails the build on a citation left unlinked in prose: a section
of the working draft, such as `[utility.underlying]/1`, links to it at [eel.is/c++draft](https://eel.is/c++draft/), a
WG21 paper to its [cplusplus/papers](https://github.com/cplusplus/papers) issue (`wg21.link/P1682/github` finds it),
and a paper without one, or an N-numbered document, to `wg21.link`. A Boost library links to its documentation under
`boost.org/doc/libs/latest/`. The hook warns, which `--strict` makes a failure, on a list item, or a block continuing
one, indented one to three spaces, which the site would render outside the list it belongs to. To preview the site as it is edited:

```sh
python3 -m venv build/mkdocs && build/mkdocs/bin/pip install --require-hashes -r tools/mkdocs-requirements.txt
build/mkdocs/bin/mkdocs serve --strict
```

## Standard library test suites

libc++, libstdc++ and the MSVC STL each test their `to_underlying` and their hashes against the same paragraphs this
library's tests are written to. With `-DXSTD_MISC_BUILD_STD_TEST_SUITES=ON`, [`test/std-test-suite/`](test/std-test-suite/)
fetches those tests at the stable rung's tags, through cpp-ci's `std_test_suite` module at the commit the workflows pin,
rewrites them onto `xstd::to_underlying` and `xstd::hash`, and registers each as a CTest test labelled
`std-test-suite`. [`mapping.toml`](test/std-test-suite/mapping.toml) holds what is taken, how it is rewritten, and each
departure with the reason for it. The `std_test_suites` jobs of the GCC, Clang with libc++ and MSVC workflows build them on
every pull request, on the stable rung in Debug, since what is under test is the mapping rather than the compiler; MSVC
builds the MSVC STL's alone, the other two needing a GCC- or Clang-style driver.

| Suite | Tag | Tests | Under GCC 15 | Under Clang 22 with libc++ |
| :---- | :-- | :---- | :----------- | :------------------------- |
| libc++ | `llvmorg-22.1.8` | `to_underlying`, and the hash of every key the standard specializes `std::hash` for | 28 run, 2 expected not to compile | 28 run, 4 tests of diagnostics, 2 expected not to compile |
| libstdc++ | `releases/gcc-15.3.0` | `to_underlying`, the hash of every key the standard specializes `std::hash` for, and its distribution | 22 run, 7 compiled only, 3 expected not to compile | skipped: its support headers include libstdc++'s internal ones, such as `<bits/c++config.h>` |
| MSVC STL | `vs-2022-17.14` | `to_underlying`, and the hashes of strings, floating-point values, `shared_ptr<T[]>` and `coroutine_handle` | 5 run, 1 expected not to compile | the same |

The departures are of three kinds, and `mapping.toml` names each one with the line it drops or the test it expects to
fail:

- **`xstd::hash` is unconstrained.** For a key Hash2 cannot hash, or a cv-qualified one, it constructs and is
  invocable, and only a call fails to compile. The checks that such a hash is disabled are dropped, and the tests made
  of them, libc++'s `non_enum.pass.cpp`, libstdc++'s `unique_ptr/hash/90388.cc` and the MSVC STL's
  `P0513R0_poisoning_the_hash`, are expected not to compile.
- **A value or layout the standard library computes itself**, such as an integer's hash being that integer, a
  `type_index`'s being its `hash_code()`, or the size of a class deriving from several of libstdc++'s hashes, is not
  one `xstd::hash` reproduces.
- **A key customizes its hash through Hash2's `tag_invoke`**, not through a specialization of `xstd::hash`, so a test
  that specializes the hash for a type of its own has that part dropped.

The rest are particular to one library, and an entry that holds on one standard library alone says so with a `when`:
libstdc++'s internal `std::__shared_ptr`, the MSVC STL reading `long double` as the 8 bytes its own has, its
`coroutine_handle<>::done()` being `noexcept` where libc++'s is not, and libc++ enabling `shared_from_this` for a
`shared_ptr<T[]>`, which [[util.smartptr.shared.const]](https://eel.is/c++draft/util.smartptr.shared.const) does not.
Clang names `monostate` qualified in `xstd::hash`'s diagnostics, so two expected errors are respelled.

Tests of diagnostics run under the compiler whose output they read: libc++'s `.verify.cpp` under Clang's `-verify`,
libstdc++'s `dg-error` lines against GCC's. A test that no rewrite reaches, and one whose requirements the build does
not meet, such as C++26, is skipped with that reason in the build tree's `manifest.json`. A mapping entry whose file has
changed upstream fails configuration, so a moved pin is reviewed.

```sh
cmake -S . -B build/suites -G Ninja -DCMAKE_CXX_COMPILER=g++-15 -DXSTD_MISC_BUILD_STD_TEST_SUITES=ON
cmake --build build/suites --target std-test-suite-libcxx std-test-suite-libstdcxx std-test-suite-msvc-stl
ctest --test-dir build/suites -L std-test-suite
```

The [Test-suite trunk workflow](.github/workflows/std-test-suite-trunk.yml) runs libstdc++'s at GCC trunk weekly, with
`-DXSTD_MISC_STD_TEST_SUITE_RUNG=development`, against the same mapping, as an early warning of what the next release's
tests change; it reports an entry trunk has edited rather than failing configuration, and is no gate.

## Mutation tests

Full coverage says a line ran, not that a test would fail if it were wrong, and a concept or a requires-clause
emits no code for a mutation tester such as [Mull](https://github.com/mull-project/mull) to change. [`tools/delete-clauses.py`](tools/delete-clauses.py)
makes those mutants itself:

- for every concept and requires-clause in a header, it deletes, one at a time, each operand of an `and`
  or an `or`, each `not`, and each requirement of a requires-expression;
- it then compiles every test source, without running it, on GCC 15 and on clang 22 with libc++.

A mutant that some test no longer compiles under is killed. One the header itself rejects is reported as invalid.
One that every compiler accepts survives, and is answered by a test with an existing type or accepted in
[`tools/delete-clauses-survivors.toml`](tools/delete-clauses-survivors.toml), with the reason no existing type from the
standard library, Boost, Abseil or the xstd libraries fails that clause alone. The run fails on a survivor the file
does not accept, and on an accepted one that a test now kills, so the file stays the list of clauses the definition
alone states. It takes about twenty minutes on four cores. The [Mutation workflow](.github/workflows/mutation.yml)
runs it on Wednesdays and by hand, and a scheduled run that fails opens an issue titled "The weekly mutation check
failed", or comments on the open one.

```sh
tools/delete-clauses.py                                           # every header
tools/delete-clauses.py include/xstd/misc/detail/proxy_reference.hpp
```

## Standards-paper tracking

Implementation-relevant proposals must record the paper number, the revision-pinned wording reviewed by xstd, the corresponding live `cplusplus/papers` tracking issue, the last-reviewed date, and a short statement saying whether xstd implements, partially follows, extends, or merely references the paper. Unversioned `wg21.link/P####` links are reserved for links explicitly described as the latest revision; implementation and conformance claims use pinned `P####R#` links. Durable prose does not copy volatile WG21 status labels.

A new paper revision or a change on its tracking issue triggers a review, not an automatic code change. Update the review date only after inspecting the relevant revision and reconsidering xstd's stated relationship.

| Paper | Reviewed wording | Tracking issue | Last reviewed | Relationship |
|---|---|---|---|---|
| P1682R1 | [P1682R1](https://wg21.link/P1682R1) | [cplusplus/papers#460](https://github.com/cplusplus/papers/issues/460) | 2026-09-04 | Specifies `std::to_underlying`. The plain-enum overload reproduces the cast the paper specifies rather than calling `std::to_underlying`, which is C++23 and would raise the baseline. xstd adds an overload the paper does not cover: an enum value wrapped in `std::integral_constant`, returned as an `integral_constant` of the underlying type. [doc/ideas.md](doc/ideas.md) is the 2016 sketch behind the paper. |
| P0029R0 | [P0029R0](https://wg21.link/P0029R0) | none | 2026-10-19 | Merely referenced, as prior art for `hash`: its `std::hash`-integrated design, with a default algorithm randomized per run, is the alternative [doc/design.md](doc/design.md) weighs. xstd follows N3980 and Boost.Hash2 instead, with a user-chosen algorithm and a byte stream fixed across runs. |
| P0814R2 | [P0814R2](https://wg21.link/P0814R2) | [cplusplus/papers#253](https://github.com/cplusplus/papers/issues/253) | 2026-10-19 | Merely referenced, as prior art for `hash`: a `hash_combine` over `std::hash` values. xstd has no counterpart, since `hash_append` feeds every member to one algorithm state. |
| P2098R1 | [P2098R1](https://wg21.link/P2098R1) | [cplusplus/papers#812](https://github.com/cplusplus/papers/issues/812) | 2026-09-04 | Supplies the name and the semantics for class templates whose parameters are types. xstd implements that form and its `_v` variable template, and adds the concept spelling `specialization_of`; the standard library has no counterpart to defer to. |

## Required status checks

The names to tick under branch protection, exactly as GitHub reports them:

| Check | Covers |
| :--- | :--- |
| `actionlint / actionlint` | workflow syntax |
| `android / all` | NDK r30 at API 35, 36 and 37 |
| `apple_clang / all` | Xcode 16.4 and 26.6, Debug and Release |
| `audit / audit` | the stubs against `.github/cpp-ci.toml`, the include comments, the qualified `ranges::`, and the headers' layering against [`tools/layering.toml`](tools/layering.toml): every public header a leaf over the shared `detail/` |
| `clang / all` | Clang 22, 23, 24-SVN with libstdc++ |
| `clang_cl / all` | clang-cl on VS 2022, 2026, 2026-Preview |
| `clang_format / clang-format` | `clang-format --dry-run --Werror` against [`.clang-format`](.clang-format) |
| `clang_libcxx / all` | Clang 22, 23, 24-SVN with libc++ |
| `clang_tidy / all` | clang-tidy on all three rungs |
| `codeql / Analyze` | `security-extended` |
| `consumption / Consume` | the three CMake consumption models |
| `coverage / gcovr` | 100% of lines and branches |
| `gcc / all` | GCC 15, 16, 17-SVN |
| `ios / all` | the iOS Simulator at iOS 18, 26 and 27 |
| `mingw / all` | MinGW 15 and 16 |
| `msvc / all` | cl on VS 2022, 2026 and 2026-Preview |
| `msvc_analyze / all` | `/analyze` on the same three rungs |
| `pages / site` | `mkdocs build --strict`: every page and anchor a link names exists |
| `s390x / all` | GCC 15's s390x cross compiler under QEMU |
| `sanitizers / all` | all fifteen sanitizer legs |
| `wasm32 / all` | Emscripten 6.0.12 under node |

Each ladder ends in an `all` job that is red unless every one of its legs succeeded, and that gate is what
branch protection requires: a leg name changes whenever a rung moves, the gate name does not.

Codecov posts two more, `codecov/project` and `codecov/patch`, which carry the same 100% bar for the whole
tree and for the diff.

The [Scorecard workflow](.github/workflows/scorecard.yml) cannot be required: it runs on pushes to `main` and
on a schedule, never on a pull request.

Nor can the [Claims workflow](.github/workflows/claims.yml), which runs on Tuesdays and by hand. It checks what can go
false with nothing here changing:
- **Hash2:** the suite at the stable rung, against Boost's newest release with Hash2 at the head of its `develop`
  branch.
- **The draft:** the wording the headers copy, against the newest draft and the draft repository's `main`, through
  `tools/check-draft-wording.py --any-draft`.
- **The matrix:** the README's CI matrix, against cpp-ci's toolchain table at the commit the workflows call and at
  cpp-ci's `main`, through cpp-ci's `readme-matrix` action.

A scheduled run that fails opens an issue titled "The weekly claims check failed", or comments on the open one.

Nor can the [Config drift workflow](.github/workflows/drift.yml), which runs on Mondays and by hand. It compares the
configuration the xstd family shares across xstd-misc, xstd-ints, xstd-bits and tabula, and writes a table per file
to the step summary, beside the commit of cpp-ci each repository calls:
- **The files:** `.clang-format`, `.clang-tidy`, `CMakePresets.json`, `.gitignore`, `.github/codecov.yml` and
  `.github/dependabot.yml`.
- **The verdict:** for each file, which repositories agree. The newest variant, by its last commit, is named, and
  every other variant is shown as a diff against it.

It never fails. A difference a library's dependencies require gets its reason in a one-line comment in the file,
and any other difference is removed.

The gate is this repository's own job, carrying the required name, beside the shared ladder it waits for. On a
pull request, [`changes.yml`](.github/workflows/changes.yml) first compares the diff with the paths no ladder
builds: prose, `doc/`, `tools/`, the site's configuration, and the workflows that are not ladders. The README
counts as prose unless one of its ```` ```cpp ```` blocks, each compiled as a test, is added, removed or changed. An
example under `examples/`, or the output beside it, is code, and the reference page that shows it is prose: the page
pulls the example in, and holds no code of its own.
When every changed file is one of those, the ladder is skipped and its gate
passes; any other file, a new directory included, runs the ladder in full and the gate passes only if every leg
did. A manual run and the canary always build. The names under branch protection do not change.

## Releases

A release is a tag `vX.Y.Z` matching `project(VERSION)`. Before the tag, [CHANGELOG.md](CHANGELOG.md) has the release's entry, written from the pull requests merged since the previous tag and grouped by what a user meets, with its date in place of "unreleased". Consumers fetch a release by its tag, through CMake's FetchContent or a commit pin; the library goes to no package registry.

## License

By contributing, you agree that your contributions will be licensed under the [Boost Software License, Version 1.0](LICENSE_1_0.txt), the same license that covers the rest of this repository.

The examples ported from cppreference.com are the exception, and follow four rules:

- **Kept apart.** A ported example, and the output beside it, is under `examples/cppreference/`, whose
  [LICENSE](examples/cppreference/LICENSE) gives the Creative Commons Attribution-ShareAlike 3.0 Unported License and
  the GNU Free Documentation License, under which cppreference.com publishes its content.
- **Attributed.** Its header comment links the cppreference.com page and the revision it was ported from, credits
  cppreference.com contributors and says how it was adapted, and its reference page's Example section links the same.
- **Share-alike.** The `CMakeLists.txt` that builds, runs and checks the ported examples is under the same two
  licences, and nothing under `test/src/` or elsewhere in the repository derives from them.
- **Marked.** A line above the code on its reference page says the example is under those licences and that the rest
  of the page is under the Boost Software License.
