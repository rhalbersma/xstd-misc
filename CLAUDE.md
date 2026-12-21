# CLAUDE.md

[CONTRIBUTING.md](CONTRIBUTING.md) is the authority on what a PR must pass, and
[`.clang-format`](.clang-format) on where the code sits on the page. This file is the authority on
how the code reads, which no gate checks. Code satisfies all three; nothing here licenses a
clang-format diff.

## Comments

What follows is about explanatory prose in hand-written C++. A license header, an `#endif` naming
its guard, the note saying what an `#include` was needed for, and a tool directive — `NOLINT`,
`IWYU pragma`, `GCOVR_EXCL_LINE`, `clang-format off` — are none of them prose, and none of them
bound by these rules. Other file types use their own comment syntax and are not covered at all.

- **One line each.** A comment is a single `//` line. Never continue it onto a second. A note that
  will not fit is carrying something that belongs in a name, a type, or a document; put it there
  rather than wrapping it across lines.
- **120 columns, indentation included.** This is a limit on a line that *is* a comment.
  `.clang-format` sets `ColumnLimit: 0` and will not wrap for you, so this is yours to hold. Code
  lines have no such limit and routinely run past it, and a comment trailing one inherits the room
  the code took: what is measured is the comment's own line, never the statement it annotates.
- **Self-contained.** Name no file in this repository, no issue or pull request, and no other
  comment — not design.md, not "as above", not "which X already records". A reader who has only the
  lines in front of them must be able to act on it. A standard clause, a paper number or another
  fixed outside citation is not a reference of that kind: it names the authority for a constraint
  the code cannot otherwise justify, and it stays valid wherever the line ends up.
- **Prefer a name.** Rename the variable, extract the function, or tighten the type before reaching
  for prose. The best comment is the one a good name made unnecessary.
- **Declarative, and about the code as it stands.** Say what the code does, not what it used to do
  or why it changed: no "used to", "no longer", "once answered", "now that X is gone". A reader
  cannot see the version you are contrasting with. History is in the commit logs.

Shorten to the claim the code cannot make for itself. A measurement, a standard citation or a
rejected alternative earns its line when it says why this code is the way it is; the reasoning that
led there belongs in a document or in the commit that made the change.

## Include order

Three groups, in this order, with no blank line between them: this project's own `<xstd/...>`
headers, then third-party ones such as `<boost/...>` and `<absl/...>`, then the standard library.
Alphabetical by path within each group, so `<cstddef>` precedes `<functional>`, and
`<xstd/misc/concepts/specialization_of.hpp>` precedes `<xstd/misc/type_traits.hpp>`.

`.clang-format` sets `SortIncludes: Never`, so nothing enforces this and nothing will reorder for
you. A file that already deviates is a file to fix, not the convention speaking.

**An umbrella header is the exception.** Where every include carries `IWYU pragma: export`, the
file publishes a surface rather than naming what it needs, and its order is the one a reader
should meet it in: a macro before what expands it, a type before the functions returning it, and
whatever grouping the comments mark. Alphabetizing that throws away the argument it was making.
Where no such dependency orders a run of peers, they are alphabetical: the sequence a paper or a
proposal lists them in is not an argument the header makes.

A trailing `//` names what each include is for, and that comment, an `IWYU pragma` and a `NOLINT`
belong to the line rather than to the position: move the whole line or none of it. Reordering
changes which header is found first, so build and test afterwards rather than trusting that only
whitespace moved.

## Trailing return types

Every function starts with `auto`. No leading return types, `main` included, which is
`auto main() -> int`. Constructors, destructors, conversion operators and deduction guides have no
return type of their own to write and are exempt.

Where the type is written it goes after the parameter list, never before it. Leaving it to
deduction is allowed, and is the better choice where the return statement states the type more
exactly than a written one would.

Where the arrow goes depends on what follows it.

**Same line**, for a declaration with no compound-statement body — `= default` and `= delete`
included — and for every lambda:

```cpp
[[nodiscard]] friend auto operator==(T const&, T const&) -> bool = default;
auto operator=(T const&) -> T& = delete;
for_each_block(n, len, [&](std::size_t pos, block_type mask) -> void { block_at(pos, ones, mask); });
```

**Indented new line**, in a function definition, where a body follows:

```cpp
[[nodiscard]] constexpr auto offset() const noexcept
        -> std::size_t
{
        return m_offset;
}
```

## Template declarations

A template declaration is followed by a blank line before whatever comes next, as a definition is. The
`template<...>` head and the declaration it introduces read as one unit, and the next declaration starts another:

```cpp
template<class H>
class hmac;

} // namespace boost::hash2
```

`.clang-format` cannot insert this line, so it is yours to keep.

## One order for a type's parts

A class's data members, its constructor's parameters and its accessors come in one order. A reader who has met one
meets the others in the same sequence, and the constructor's initializer list then follows its parameter list line
for line, in the declaration order `-Wreorder` already holds it to:

```cpp
class node
{
        State m_state;
        std::optional<Action> m_action;
        node const* m_parent = nullptr;
        // ...

public:
        constexpr node(State s, Action a, node const& parent);
        [[nodiscard]] constexpr auto state() const noexcept -> State const&;
        [[nodiscard]] constexpr auto action() const noexcept -> std::optional<Action> const&;
        [[nodiscard]] constexpr auto parent() const noexcept -> node const*;
};
```

A member that no parameter sets, as a ply counted from the parent, keeps its place among the members, and a parameter
with no member of its own, as a step cost added into a running total, comes after those that have one.

## What the language already says

Do not write out what a declaration already has.

`constexpr` is not written on a **defaulted or deleted** member. The standard admits it there only
where the function would have been implicitly `constexpr` anyway, so it never carries information.

```cpp
[[nodiscard]] friend auto operator==(T const&, T const&) -> bool = default;
auto operator=(T const&) -> T& = delete;
```

`noexcept` is not written on a **defaulted** member either. Its exception specification is deduced from
what the definition calls, and a guarantee worth having is asserted in a test, which proves the deduced
answer rather than imposing one that a throwing member would turn into `std::terminate`.

```cpp
[[nodiscard]] T() = default;
static_assert(std::is_nothrow_default_constructible_v<T>);
```

The exception is a member over a dependency that throws nothing without declaring so, such as
`std::vector`'s `==` or `boost::container::static_vector`'s `swap`. There the deduced answer is wrong,
so the right one is written, and a comment names the dependency.

A **lambda** is implicitly `constexpr` when it is eligible, so that is not written either. It is also
not implicitly `noexcept`: `static_assert(!noexcept(plain(1)))` holds for a lambda with nothing
written on it. Write `noexcept` on a lambda where it is wanted, and keep it where it is already
there.

## Loops

A counted loop tests with `<`, never `!=`: an index that overshoots its bound stops rather than runs on. Where
it costs nothing, it is not written as a counter at all.

**Ascending by one** is a range over `iota`, and a closed bound is written as the half-open one it is:

```cpp
for (auto const i : std::views::iota(std::size_t{0}, n)) { /* ... */ }
for (auto const i : std::views::iota(lo, hi + 1)) { /* ... */ }
```

A loop that only repeats marks its unread counter `[[maybe_unused]]`, as `-Wunused-variable` asks.

**Strided** stays a raw loop. `views::stride` must never step past the end, so each increment computes
`min(stride, end - current)`, which GCC keeps in the loop and Clang keeps as two `cmov`s that stop it unrolling:

```cpp
for (auto k = std::size_t{0}; k < n; k += digits) { /* ... */ }
```

**Descending**, over a `std::size_t` `N`, `lo` and `hi`, runs from `hi - 1` down to `lo` over `N = hi - lo` indices,
and lets unsigned wraparound end it: one step below `lo`, `i - lo` wraps to the maximum and the `<` test fails. It
needs `lo <= hi`, and with `lo == 0` it is the plain countdown. It runs zero times when `N == 0`.

```cpp
for (auto i = N - 1; i < N; --i) { /* ... */ }
for (auto i = hi - 1, N = hi - lo; i - lo < N; --i) { /* ... */ }
```

`views::reverse` over `iota` compiles to the same loop at `-O2`, but to 2.5–3.7× the code at `-O0` and in constant
evaluation, so it is not used. The wraparound is defined behaviour; only Clang's opt-in `-fsanitize=integer`
reports it. MSVC's `/analyze` does report it as C6293 in code outside a template, and CI fails on that: there,
walk backward with an algorithm such as `std::ranges::copy_backward` rather than suppress the warning.

Iterator loops (`first != last`) and searches that stop at a sentinel such as `npos` are not counted loops, and
compare as their types allow. A loop whose test carries a second condition stays raw.

## `detail` is exposition-only

What sits in a `detail` namespace plays the part the standard gives an exposition-only name: it is specified by
the code that uses it, and no user spells it. Follow the standard's practice with it, and go no further.

- **No public header opens a `detail` namespace.** Machinery goes in a header under a `detail/` directory, and the
  public header includes it. `test/CMakeLists.txt` fails configuration on a public header that does otherwise.
- **A `detail` name may appear wherever the standard puts an exposition-only one:** as a base class, in a member's
  body, on the right-hand side of a concept, in a deduction guide, and in a constraint. `subrange` is constrained on
  *`convertible-to-non-slicing`*, `vector`'s `from_range` constructor on *`container-compatible-range`*, and
  `span`'s deduction guide returns through *`maybe-static-ext`*.
- **A default template argument is public where a user may set a later parameter,** since that spells every one
  before it: `less<Key>`, `char_traits<charT>`, `allocator<T>`, `dynamic_extent`. The standard's one exception,
  `basic_simd`'s *`native-abi<T>`*, sits on the last parameter, which users reach through the `simd<T, N>` alias.
- **A constraint becomes a public concept when users have a reason to name it.** A public concept carries
  semantics: do not promote one to keep a `detail` name out of a signature, and do not merge two to save a name.

## Push implementation down, pull interface up

A definition lives at the lowest folder that every user of it can reach, and a public header is a front over
it. The folders under `include/xstd/misc/` stack in two kinds:

- **The shared `detail/` is the bottom.** It holds every definition more than one folder needs: the proxy concepts,
  `hash_algorithm`, `hash_algorithm_is_avalanching`, `is_specialization_of`, `empty_member_type` and
  `XSTD_NO_UNIQUE_ADDRESS`, and the forward declarations of Hash2's algorithms. It includes no public xstd-misc
  header.
- **The layers above it are fronts.** `attributes/`, `concepts/`, `type_traits/`, `utility/`, `format/` and
  `functional/`: each public header defines what no other folder needs, as `XSTD_ALWAYS_INLINE` is, re-exports what
  `detail/` defines, or builds on the layers below it, and never on one above.

Two rules make every header deletable on its own, and every folder too:

- **A public header is a leaf.** Only an umbrella includes it. The library's own headers include the definition under
  `detail/` instead, in the shared one where another folder needs it and in the folder's own where only its neighbours
  do, as `functional/hash.hpp` builds on `functional/detail/hasher.hpp`.
- **A folder's own `detail/` is private to it.** What a second folder needs moves to the shared `detail/`.

cpp-ci's layering action, in the Audit workflow and `tools/ci-local.sh audit`, checks all of it from the
`#include` lines against [`tools/layering.toml`](tools/layering.toml), and fails on a folder that file does not
classify, so a new folder says which kind it is before it lands. A public header keeps its path when its definition
moves down: users include the front, and the front stays where it was.

## Tests: Murphy, not Machiavelli

Easy to use and hard to misuse holds in the tests too. Test a concept, and any other functionality, against the
cases users will meet and the pitfalls they will fall into, never against a construction built to break a clause.

- **Existing types only:** the standard library's, Boost's, Abseil's, and those of this library and its sibling xstd
  libraries. A test defines no type merely to satisfy or violate a concept.
- **Positives are real models:** the types users will pass, such as Boost.Hash2's own algorithms for
  `hash_algorithm`.
- **Negatives are the mistakes users will make:** a near-miss a reader would expect to qualify, such as
  `std::hash<int>` or `xstd::hash<int>` for `hash_algorithm`, each a hasher where an algorithm is asked for. A type
  that is plainly not one, such as `int`, proves nothing and is left out.
- **An unexpected clause names its pitfall.** A clause in a concept or a function's constraint that a reader would
  not expect carries a one-line comment naming the real-world mistake it guards against, and a near-miss test shows
  an existing type it turns away. Where no existing type makes that mistake, the definition alone states the clause.

A fixture that runs a component over a user-shaped argument probes no concept, and stays.

## Where tests live

Everything that checks the code lives under `test/`: the unit tests in `test/src/`, mirroring `include/`, their shared
helpers in `test/include/`, and each suite with a CMake option or a workflow of its own in a directory beside them, as
`test/consumer/` is for the consumption workflow. A new suite goes there too, never at the top level. What measures or
demonstrates rather than passes or fails, such as `examples/`, stays outside. `changes.yml` counts a path under `test/`
as built, so a suite that no compiler ladder builds is listed there as unbuilt, or each change to it runs the full
matrix.

## The relation table

The reference's relation table, in `doc/reference/index.md`, relates every public entity to the working draft, a row per
entity or family. Its rules are the same across the xstd libraries, so that a reader of one table can read the others:

- **Clause first.** The Counterpart cell leads with the clause of the draft that specifies the counterpart, as
  `[[unord.hash]](https://eel.is/c++draft/unord.hash)`, then says only how the entity extends or generalizes it. The
  clause already names the standard facility, so the cell does not name it again. Several clauses go in the draft's
  order.
- **The draft's order.** Rows follow the draft's numbering of their leading clause, as eel.is shows it, and the names
  within a row follow the draft's order of their counterparts, not the alphabet. A row with no counterpart sits beside
  its nearest kin, citing the kin's clause where one is shared, as `empty_base_type` does beside
  `XSTD_NO_UNIQUE_ADDRESS`, and its names are alphabetical. A proposed row takes its paper's order.
- **One clause for a family.** Where a family's counterparts share a tight parent subclause, it is cited once.
- **Permission is no counterpart.** A clause cited only as a license, such as `[namespace.std]` for a `formatter`
  specialization, stays in the description and decides nothing about the row's place.
- **Customization is new.** A standard-named type generalizes its counterpart; templates that only choose its
  representation take a row of their own, of kind New, led by the same clause.

## Checking your work

Fail early, fail fast: break things here, not on CI's runners, where a push waits hours for its first result. The
closer a change gets to a push and a pull request, the more of CI it has already passed locally. Two scripts make
that possible, and the work relies on them rather than on whatever happens to be installed:

- [`tools/setup-toolchain.sh`](tools/setup-toolchain.sh) installs what CI builds with, through cpp-ci's own setup
  script at the commit the workflows pin: every rung of [README.md](README.md)'s matrix, clang-tidy for each of the
  three clangs, the format gate's clang-format 22, the CMake the workflows pin and the Boost CI resolves. Run it once
  per container; it is idempotent, and in a Claude Code cloud session the SessionStart hook in
  `.claude/hooks/session-start.sh` has already run it.
- [`tools/ci-local.sh`](tools/ci-local.sh) runs the CI jobs' Linux legs on that toolchain, cheapest first. cpp-ci's
  `ci_local.py` derives the shared workflows' legs from the stubs, so a leg a stub gains is a leg the script gains;
  the legs this repository defines run beside them.

Each step toward GitHub runs more:

| Step | Run | Takes |
| :-- | :-- | :-- |
| While editing | the tests the change touches, on one compiler | seconds |
| Before a commit | `tools/ci-local.sh --quick`: actionlint, format, audit, GCC 15, clang 22, clang-tidy 22 | minutes |
| Before a push or a pull request | `tools/ci-local.sh`: every leg | far longer |
| On the pull request | CI: all of it, on every platform | CI's queue |

Push only what the full run reports green: CI is there to confirm, not to discover.

Run every job that takes more than a moment in the background: the setup script, a `ci-local.sh` run, a build, a
test suite, clang-tidy. A leg takes minutes and a full run far longer, and a conversation waiting on one in the
foreground cannot answer the question that arrives meanwhile. Start it, keep working or answering, and read its log
when it reports back.

Never build with whatever `g++` or `clang++` happen to resolve to. Ubuntu 24.04 ships GCC 13, which rejects
`-std=c++2c` outright, so the default compiler cannot build this library at all, and a check that quietly falls
back to a cut-down reproduction proves less than it appears to. What `ci-local.sh` cannot cover, MSVC, clang-cl,
MinGW, Apple Clang, Emscripten, s390x, Android, iOS, CodeQL and the libc++ and sanitizer legs of the two newer rungs,
is CI's alone; say so rather than claim it was checked.

A comment or formatting change is not exempt, because two gates read lines rather than syntax. `NOLINT` and
`GCOVR_EXCL_LINE` suppress the line they sit on, so a formatter that splits that line leaves the marker behind on
the wrong half, where it goes silent with nothing to say it has. Check that the code is byte-identical when a
change is meant to be comment-only, and that every marker still sits on the line it names.

## Pull requests and CI

A push to a pull request runs dozens of jobs, though each compiler ladder builds only its floor and ceiling rungs,
in Debug; a merge into `main` runs only Pages and Scorecard, as the weekly canary runs the full matrix there. Pull requests whose
CI runs side by side finish no sooner for it: each waits longer for its first result, and every merge makes the
others' runs stale. CI is therefore a queue, one pull request long, across xstd-ints, xstd-bits, xstd-misc and cpp-ci,
which draw on one account's runners.

- **One run in flight across the four repositories.** Before opening a pull request, or pushing to one, check that
  xstd-ints, xstd-bits, xstd-misc and cpp-ci have no run queued or in progress, on a pull request or from a push to
  `main`, as a merge's push runs take the same runners. If one has, finish the change locally and push only the
  branch, which runs nothing; open the pull request when the queue is empty.
- **A pull request is what merges or reverts as one.** Changes that touch the same files, or that are only tests or
  only documentation, go in one pull request rather than one per issue. A pull request that changes only paths no
  ladder builds, which `.github/workflows/changes.yml` lists, skips the ladders and costs minutes rather than hours,
  so it may open beside a long run, and merges after it: merged first, it would put the long run behind `main`.
- **Neither stack nor fan out.** Each pull request branches off `main` and waits there. Its turn starts by merging
  `main` into it, never rebasing, so its one run is against the `main` it will land on. A stack costs the same runs
  and adds a restack whenever a lower pull request changes; pull requests in parallel make every merge put the rest
  out of date.
- **Push once per round.** Reproduce a failure and fix it locally, with `ci-local.sh` as above, and push when
  everything passes. A push cancels the run before it, but not the jobs that already took their slots.
- **Merge on green, then start the next.** A green, conflict-free pull request is squash-merged at once. The next
  one opens once the merge has landed. Runs on a pull request that will be updated before it merges are cancelled
  rather than left to finish.

How an agent drives a pull request from opened to merged is in
[`.claude/skills/steward/SKILL.md`](.claude/skills/steward/SKILL.md).

## CI queue

One steward session opens, drives and merges every pull request across cpp-ci, xstd-misc, xstd-ints, xstd-bits,
ludi-geom, ludi-tree, dctl and egdb-draughts, which share one account's runners. **Workers never open a pull
request.** The queue is the pinned [CI queue](https://github.com/rhalbersma/cpp-ci/issues/142) issue in cpp-ci: its
table is the single source of truth, and its body names the steward session. Where any other text in this file or a
skill tells you to open or merge a pull request, this section governs instead.

To enqueue a branch:

1. Get `tools/ci-local.sh` green, the full run and not `--quick`. In a repository without that script, run its own
   local tests instead.
2. Push the branch. A branch with no pull request runs no CI.
3. Comment on the queue issue with: repo, branch, head sha, your session id, `ci-local full: green`, and any
   dependency, such as `needs xstd-ints v0.6.0 tagged`.
4. Wake the steward with `send_message`.

The steward merges `main` into the branch, opens the pull request and squash-merges it on green. A real failure comes
back to you with the failing job, a log excerpt and a diagnosis. Fix it, get the full local run green again, push, and
re-enqueue.

## `[[nodiscard]]`

Every function that returns a value carries it. Two kinds do not.

**A reference handed back for chaining.** `operator@=` and anything else returning `*this` is meant to
be used or dropped as the caller pleases.

**A by-product the caller may reasonably ignore.** These return something worth having, and calling
them for their effect alone is ordinary use:

- `operator++(int)` and `operator--(int)`, whose old value `it++;` discards by design
- `insert`, `insert_range`, `emplace`, `emplace_hint` and `erase`, whose iterator or
  `pair<iterator, bool>` is a by-product of the modification
- `emplace_back` and the `unchecked_` and `try_` doors, whose reference or `optional<reference>` most
  callers never look at
- `test_set`, whose previous bit is useful and routinely dropped

A function returning `void` needs nothing: there is no result to discard.
