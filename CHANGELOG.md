# Changelog

Each release of xstd-misc, newest first. A version is a tag `vX.Y.Z` matching `project(VERSION)` in
[CMakeLists.txt](CMakeLists.txt); an entry is written from the pull requests merged since the previous tag, grouped
by what a user of the library meets. The numbers are this repository's pull requests.

## 0.5.2 (2026-12-27)

- `xstd::hash2_zobrist` compiles with Xcode 16.4, with the same keys.
- CI runs on rhalbersma/cpp-ci v0.27.1, which leaves out the tests whose inputs are what they were when they last passed.

## 0.5.1 (2026-12-25)

- **Breaking:** CMake 4.2 is the oldest version that configures the project, in place of 3.28, as in every sibling
  library.
- `project(VERSION)` matches the tag again: 0.4.0, 0.4.1 and 0.5.0 all called themselves 0.3.0, so `find_package` took
  them for that version.
- CI runs on rhalbersma/cpp-ci v0.26.0, whose GCC and libstdc++ legs build in a `debian:testing` container.

## 0.5.0 (2026-12-24)

- `xstd::hash2_combine` is new, in `<xstd/misc/functional/hash2_combine.hpp>`: `boost::hash_combine` as a Boost.Hash2
  algorithm, which hashes the few words of a small key in about half of xxHash's time. Its value differs with the width
  of `std::size_t` (#153).
- `xstd::hash2_zobrist` is new, in `<xstd/misc/functional/hash2_zobrist.hpp>`: Zobrist hashing as a Boost.Hash2
  algorithm. The hash of two messages' xor is the xor of their hashes, so the hash of a change updates the hash of what
  it changed (#153).
- `<xstd/misc/attributes/indeterminate.hpp>` is new: `[[XSTD_INDETERMINATE]]` is C++26's `[[indeterminate]]` where the
  compiler has it, and an empty attribute list elsewhere (#154).
- `xstd::hash` can be called in constant expressions where the algorithm's result is as wide as `std::size_t` (#152).
- The library's private names moved to `xstd::misc::detail` (#151).

## 0.4.1 (2026-12-21)

The library is unchanged. CMake 3.28 is the oldest version that configures it, in place of 3.30, and CI runs on
rhalbersma/cpp-ci v0.25.0
(#150).

## 0.4.0 (2026-12-21)

The library is unchanged: CI checks the layering of nested folders (#147), and the contributors' notes state the order
of members, constructor parameters and accessors (#148) and the CI queue (#149).

## 0.3.0 (2026-12-16)

### `<xstd/misc/attributes.hpp>`

- **Breaking:** `XSTD_NO_UNIQUE_ADDRESS` is declared in `<xstd/misc/attributes/no_unique_address.hpp>`, beside
  `XSTD_ALWAYS_INLINE`, and `<xstd/misc/attributes.hpp>` exports it. `<xstd/misc/type_traits/no_unique_address.hpp>`
  is gone, and `<xstd/misc/type_traits.hpp>` exports the macro only through `conditional_data_member`, whose members
  are declared with it.
- Each macro picks its spelling by `__has_cpp_attribute`: `msvc::no_unique_address` wherever it is reported, and
  `gnu::always_inline` wherever it is reported, which Clang 23's `msvc::forceinline` on every target requires. The
  spellings each compiler chooses are unchanged: MSVC and clang-cl take `msvc::no_unique_address`, MSVC takes
  `msvc::forceinline`, and clang-cl takes `gnu::always_inline`.

## 0.2.3 (2026-12-16)

- `<xstd/misc/attributes.hpp>` is new, for attribute spellings no standard header declares. `XSTD_ALWAYS_INLINE`
  expands to `msvc::forceinline` on MSVC and to `gnu::always_inline` elsewhere, so `[[XSTD_ALWAYS_INLINE]]` builds
  with warnings as errors on each (#144).
- The documentation's examples print with `std::print` rather than iostreams (#143).
- The canary runs weekly, and each public header's compile cost is budgeted (#138). libstdc++'s trunk tests run
  weekly against the library (#142).
- CI runs on rhalbersma/cpp-ci v0.21.2 (#145).

## 0.2.2 (2026-12-11)

- `xstd::hash<long double>` builds on big-endian targets whose `long double` is IEEE binary128, such as s390x, and
  hashes the same value there as on a little-endian one. A 16-bit floating-point key hashes its value, not its byte
  order, on a big-endian target (#137).
- The nightly canary reports how its dispatched runs ended, in one issue labelled `canary` kept open while any of them
  fails (#137).
- CI runs on rhalbersma/cpp-ci v0.18.0 (#137).

## 0.2.1 (2026-12-09)

The headers are unchanged from 0.2.0.

- The tests build under Clang 24, which diagnoses a private field that a class template never reads (#135).
- CI runs on rhalbersma/cpp-ci v0.17.0 (#135).

## 0.2.0 (2026-11-10)

### Boost.Hash2 is opt-in

- The CMake target and the installed package find nothing: a project that uses no hashing needs no Boost.Hash2.
- The headers that use Hash2, `<xstd/misc/functional.hpp>`, `<xstd/misc/format.hpp>` and
  `<xstd/misc/concepts/hash_algorithm.hpp>`, keep their paths. `<xstd/misc.hpp>` leaves them out, and
  `<xstd/misc/concepts.hpp>` leaves out `hash_algorithm`. A consumer who includes one links `Boost::hash2` itself.

## 0.1.0 (2026-11-07)

The first release: small extensions to the C++ standard library that the xstd family needs beyond integers and bit
containers, each under the standard header it extends, in namespace `xstd`. It needs a C++20 compiler, CMake 3.30 or
later for the supplied CMake project, and Boost.Hash2 from Boost 1.89 (#23, #100).

### `<xstd/misc/concepts.hpp>`

- `proxy_reference` and `proxy_iterator`, the shapes a proxy container's reference and iterator take, in semi and full
  strengths, the iterators ordered by subsumption (#32, #33, #70, #72).
- `hash_algorithm`, for a Boost.Hash2 hash algorithm, tested against Hash2's own algorithms and their near-misses
  (#36, #38, #58).
- `specialization_of`, and `container_compatible_range` and `simple_allocator`, copied from the standard's
  exposition-only concepts and checked against the working draft (#26, #74).

### `<xstd/misc/functional.hpp>` and `<xstd/misc/format.hpp>`

- `hash`, an unordered container's hash, and `digest`, a key's digest at the algorithm's own width, each from a seeded
  Boost.Hash2 algorithm (#35, #37, #40, #67, #81).
- `hash` covers every key the standard specializes `std::hash` for, `_BitInt` of every width among them, and rejects a
  string or view whose traits are not `std::char_traits` (#116, #118, #124).
- A `std::formatter` that writes a digest as hex (#67).

### `<xstd/misc/type_traits.hpp>`

- `is_specialization_of`, and `hash_algorithm_is_avalanching` (#56).
- `XSTD_NO_UNIQUE_ADDRESS`, and `empty_base_type`, `empty_member_type` and `conditional_data_member`: types that keep
  the place of a base or member that may be absent (#8).

### `<xstd/misc/utility.hpp>`

- `to_underlying`, extending `std::to_underlying` to an enumerator held in `std::integral_constant` and to a proxy
  reference to one (#32, #79).

### Platforms

GCC 15, 16 and trunk; Clang 22, 23 and trunk, with libstdc++ and with libc++; Apple Clang; MSVC and clang-cl on Visual
Studio 2022 and 2026, x64 and x86; MinGW; Emscripten for wasm32; i686; Android and iOS (#117); and big-endian s390x
under QEMU (#103). Every one also builds under `-fno-exceptions` (#117). The README's matrix gives the exact versions.

### How it is checked

- libc++'s, libstdc++'s and the MSVC STL's own tests of `to_underlying` and of every hash run against xstd (#109, #116,
  #123).
- Each constraint clause is deleted in turn, weekly, and every deletion no test notices is answered (#76, #101, #121).
- Every public entity is specified in standardese, naming the test behind each element, and every performance and
  quality claim gives its measured number (#77, #99).
- Every public header is a leaf over a shared `detail/`, so deleting one breaks no other (#120), and every reference page
  shows a compiled example whose output is checked (#103).
