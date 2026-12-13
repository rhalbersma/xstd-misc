# Miscellaneous extensions to the C++ Standard Library

> ‘The time has come,’ the Walrus said,  
> ‘To talk of many things:  
> Of shoes—and ships—and sealing-wax—  
> Of cabbages—and kings—  
> And why the sea is boiling hot—  
> And whether pigs have wings.’
>
> — Lewis Carroll, *Through the Looking-Glass* (1871), "The Walrus and the Carpenter"

[![Project Status: Active](https://www.repostatus.org/badges/latest/active.svg)](https://www.repostatus.org/#active)
[![License](https://img.shields.io/badge/license-Boost-blue.svg)](https://opensource.org/licenses/BSL-1.0)
[![Language](https://img.shields.io/badge/language-C++-blue.svg)](https://isocpp.org/)
[![Standard](https://img.shields.io/badge/c%2B%2B-20-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B#Standardization)
[![OpenSSF Scorecard](https://api.scorecard.dev/projects/github.com/rhalbersma/xstd-misc/badge)](https://scorecard.dev/viewer/?uri=github.com/rhalbersma/xstd-misc)

xstd-misc is a header-only collection of small extensions to the C++ standard library: what the xstd family needs
beyond integers, which [xstd-ints](https://github.com/rhalbersma/xstd-ints) holds, and bit containers, which
[xstd-bits](https://github.com/rhalbersma/xstd-bits) holds. Each facility lives under the standard header it extends.
Only the hashing headers depend on anything: [Boost.Hash2](https://www.boost.org/doc/libs/latest/libs/hash2/), which
the rest never includes. The library relies on the
[C++20](https://wg21.link/N4861) standard and targets the draft [C++29](https://wg21.link/std) standard library, and
every public API is in namespace `xstd`.

## Headers

The headers come at three levels:

- `<xstd/misc.hpp>` includes the whole library but the headers that use Boost.Hash2.
- An umbrella per standard header the library has counterparts for, named after it: `<xstd/misc/utility.hpp>` for
  `<utility>`, `<xstd/misc/functional.hpp>` for `<functional>`, and so on.
- Beneath each umbrella, in the folder of its name, a header per entity, such as
  `<xstd/misc/utility/to_underlying.hpp>`.

The umbrellas are:

<div class="headers" markdown>

| Header | Description |
| :----- | :---------- |
| `<xstd/misc/concepts.hpp>` | The proxy concepts, `specialization_of`, and two exposition-only concepts copied from the standard. `hash_algorithm`, a Boost.Hash2 hash algorithm, is opt-in, in `<xstd/misc/concepts/hash_algorithm.hpp>`. |
| `<xstd/misc/format.hpp>` | A `std::formatter` that writes a Boost.Hash2 digest as hex. Opt-in. |
| `<xstd/misc/functional.hpp>` | `hash` and `digest`: an unordered container's hash and a key's digest, from a seeded Boost.Hash2 algorithm. Opt-in. |
| `<xstd/misc/type_traits.hpp>` | `is_specialization_of`, whether a hash algorithm avalanches, `XSTD_NO_UNIQUE_ADDRESS`, and the types that keep the place of a base or member that may be absent. |
| `<xstd/misc/utility.hpp>` | `std::to_underlying`, extended to an enumerator in `std::integral_constant` and to a proxy reference to one. |

</div>

[The reference](doc/reference/index.md) lists each group's headers and specifies each entity, [the design notes](doc/design.md)
give the rationale, and [the measurements](doc/measurements.md) the evidence behind it. [CONTRIBUTING.md](CONTRIBUTING.md) builds the library itself.

## Usage

An unordered container whose keys an adversary may choose takes SipHash, seeded per container, as
[Hash2 advises](https://www.boost.org/doc/libs/latest/libs/hash2/doc/html/hash2.html#hashing_bytes_choosing_a_hash_algorithm).
SipHash's key is 128 bits, which a 16-byte seed fills and a `std::uint64_t` seed only half fills:

```cpp
#include <xstd/misc/functional.hpp>
#include <boost/hash2/siphash.hpp>
#include <array>
#include <string>
#include <unordered_set>

using siphasher = xstd::hash<std::string, boost::hash2::siphash_64>;

auto const key = std::array<unsigned char, 16>{/* drawn at random, per container */};
auto names     = std::unordered_set<std::string, siphasher>(0, siphasher(key.data(), key.size()));
```

If you lint with `clang-tidy`, `misc-include-cleaner` reports that nothing provides the Boost names you write, here and
anywhere else you use Boost: no Boost library ships the IWYU pragmas the check reads. The answer is one line in your
own `.clang-tidy`, which no library can supply for you:

```yaml
CheckOptions:
  misc-include-cleaner.IgnoreHeaders: 'boost/.*'
```

## Requirements

- A conforming [C++20](https://wg21.link/N4861) compiler
- CMake 3.30 or later when using the supplied CMake project
- [Boost.Hash2](https://www.boost.org/doc/libs/latest/libs/hash2/) 1.89 or later, the first with `xxh3_128`, header-only,
  only where an opt-in hashing header is included, and a `Boost::hash2` the consumer links itself

CI covers the toolchains in the table below, and no older ones. The test suite has dependencies of its own, which
[CONTRIBUTING.md](CONTRIBUTING.md#test-suite-requirements) lists; none of them is needed to use the library.

## Installation

The library is header-only and its CMake target carries everything a consumer needs: the include directories and
`cxx_std_20`. Link `xstd::misc` and you are done: there is no `target_include_directories` or `CMAKE_CXX_STANDARD` to
set on your side.

All three methods below are built by the [Consumption workflow](.github/workflows/consumption.yml), on every pull
request, so what is written here is what is tested.

### `find_package`, against an installed copy

```cmake
find_package(xstd-misc 0.2.0 CONFIG REQUIRED)
target_link_libraries(my_target PRIVATE xstd::misc)
```

Installing needs no test dependencies:

```sh
cmake --preset no-tests   # or: cmake -S . -B build/no-tests -DBUILD_TESTING=OFF
cmake --install build/no-tests --prefix /where/you/want/it
```

The version file is written `SameMinorVersion`, so `find_package(xstd-misc 0.2.0)` accepts 0.2.x and rejects 0.3.0.

### `add_subdirectory`, against a vendored copy

```cmake
add_subdirectory(external/xstd-misc)
target_link_libraries(my_target PRIVATE xstd::misc)
```

`xstd::misc` is an alias of the real target, so it spells the same thing here as under `find_package`. The tests are
guarded by `PROJECT_IS_TOP_LEVEL` and do not configure when the library is a subdirectory, whatever your
`BUILD_TESTING` is set to, so such a consumer never needs Boost.Test.

### `FetchContent`, against the repository

```cmake
include(FetchContent)
FetchContent_Declare(
    xstd-misc
    GIT_REPOSITORY https://github.com/rhalbersma/xstd-misc.git
    GIT_TAG v0.2.2 # The newest release; main carries what has merged since.
)
FetchContent_MakeAvailable(xstd-misc)

target_link_libraries(my_target PRIVATE xstd::misc)
```

### Boost.Hash2, for the opt-in headers

The target brings no dependency. The headers that use Boost.Hash2, everything under `functional/` and `format/`, and
`concepts/hash_algorithm.hpp`, are opt-in: `<xstd/misc.hpp>` leaves them out, and `<xstd/misc/concepts.hpp>` leaves
out `hash_algorithm`. A consumer who includes one links Boost.Hash2 1.89+ too, as vcpkg's `boost-hash2` port or Boost
installs it:

```cmake
find_package(boost_hash2 1.89 CONFIG REQUIRED)
target_link_libraries(my_target PRIVATE xstd::misc Boost::hash2)
```

### The vcpkg manifest

[`vcpkg.json`](vcpkg.json) is this repository's own manifest, not a published port: it is what the `VCPKG_ROOT`-based
presets install from when you build **this** library. Its `test` feature, Boost.Hash2, Boost.Test and Boost.Unordered,
is a default feature because building the repository normally means building its tests. The `no-tests-vcpkg` preset
turns that off with `VCPKG_MANIFEST_NO_DEFAULT_FEATURES`, so a packaging or install build pays for nothing it does not
ask for. Consuming the library by any of the three methods above does not read this manifest at all.

## Continuous Integration

We continuously test the stable, qualification, and development branches of the
major [C++20](https://wg21.link/N4861) toolchains (compilers and standard
libraries) in both Debug and Release mode:

| Platform | Compiler   | Standard Library | Stable                    | Qualification             | Development                    | Status |
| :------- | :--------- | :--------------- | :------------------------ | :------------------------ | :----------------------------- | :----- |
| Linux    | GCC        | libstdc++        | 15                        | 16                        | 17-SVN                         | [![GCC](https://github.com/rhalbersma/xstd-misc/actions/workflows/gcc.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/gcc.yml) |
| Windows  | MinGW      | libstdc++        | 15                        | 16                        | —                              | [![MinGW](https://github.com/rhalbersma/xstd-misc/actions/workflows/mingw.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/mingw.yml) |
| s390x    | GCC        | libstdc++        | 15                        | —                         | —                              | [![s390x](https://github.com/rhalbersma/xstd-misc/actions/workflows/s390x.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/s390x.yml) |
| Linux    | Clang      | libstdc++        | 22 (libstdc++ 15)         | 23 (libstdc++ 16)         | 24-SVN (libstdc++ 17-SVN)      | [![Clang](https://github.com/rhalbersma/xstd-misc/actions/workflows/clang.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/clang.yml) |
| Linux    | Clang      | libc++           | 22                        | 23                        | 24-SVN                         | [![Clang-libc++](https://github.com/rhalbersma/xstd-misc/actions/workflows/clang-libc%2B%2B.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/clang-libc%2B%2B.yml) |
| Android  | Clang      | libc++           | NDK r30: API 35, 36, 37   | —                         | —                              | [![Android](https://github.com/rhalbersma/xstd-misc/actions/workflows/android.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/android.yml) |
| Web      | Emscripten | libc++           | 6.0.12                    | —                         | —                              | [![Emscripten](https://github.com/rhalbersma/xstd-misc/actions/workflows/emscripten.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/emscripten.yml) |
| macOS    | Apple Clang | libc++          | 17.0.0 (Xcode 16.4)       | 21.0.0 (Xcode 26.6)       | —                              | [![Apple Clang](https://github.com/rhalbersma/xstd-misc/actions/workflows/apple-clang.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/apple-clang.yml) |
| iOS      | Apple Clang | libc++          | Xcode 26.3, 26.6, 27: iOS 18, 26, 27 | —              | —                              | [![iOS](https://github.com/rhalbersma/xstd-misc/actions/workflows/ios.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/ios.yml) |
| Windows  | Clang-CL   | MSVC             | 19.1.5 (VS 2022)          | 20.1.8 (VS 2026)          | 20.1.8 (VS 2026-Preview)       | [![Clang-CL](https://github.com/rhalbersma/xstd-misc/actions/workflows/clang-cl.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/clang-cl.yml) |
| Windows  | MSVC       | MSVC             | 2022 (17.11+)             | 2026                      | 2026-Preview                   | [![MSVC](https://github.com/rhalbersma/xstd-misc/actions/workflows/msvc.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/msvc.yml) |

[CONTRIBUTING.md](CONTRIBUTING.md#the-ci-matrix) says what each channel is, and which legs run beyond the table.

Beyond the compilers, CI holds coverage at 100%, consumes the library through `find_package`, `add_subdirectory` and
`FetchContent`, runs the sanitizers, analyzes the code with Clang-Tidy, MSVC's `/analyze` and CodeQL, deletes each
clause of each constraint to check that a test notices, and builds the documentation site:

[![Coverage](https://codecov.io/gh/rhalbersma/xstd-misc/branch/main/graph/badge.svg)](https://codecov.io/gh/rhalbersma/xstd-misc)
[![Consumption](https://github.com/rhalbersma/xstd-misc/actions/workflows/consumption.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/consumption.yml)
[![Sanitizers](https://github.com/rhalbersma/xstd-misc/actions/workflows/sanitizers.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/sanitizers.yml)
[![Clang-Tidy](https://github.com/rhalbersma/xstd-misc/actions/workflows/clang-tidy.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/clang-tidy.yml)
[![MSVC-Analyze](https://github.com/rhalbersma/xstd-misc/actions/workflows/msvc-analyze.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/msvc-analyze.yml)
[![CodeQL](https://github.com/rhalbersma/xstd-misc/actions/workflows/codeql.yml/badge.svg)](https://github.com/rhalbersma/xstd-misc/actions/workflows/codeql.yml)
[![Mutation](https://github.com/rhalbersma/xstd-misc/actions/workflows/mutation.yml/badge.svg)](CONTRIBUTING.md#mutation-tests)
[![Documentation](https://github.com/rhalbersma/xstd-misc/actions/workflows/pages.yml/badge.svg)](https://rhalbersma.github.io/xstd-misc/)

## Acknowledgements

We acknowledge Walter E. Brown for discussing the idea for `std::to_underlying`
and JeanHeyd Meneide for drafting it into an actual proposal and shepherding
[P1682](https://github.com/cplusplus/papers/issues/460) through the C++ standardization process.

## License

<pre>
         Copyright Rein Halbersma 2014-2026.
Distributed under the <a href="http://www.boost.org/users/license.html">Boost Software License, Version 1.0</a>.
   (See accompanying file LICENSE_1_0.txt or copy at
         <a href="http://www.boost.org/LICENSE_1_0.txt">http://www.boost.org/LICENSE_1_0.txt</a>)
</pre>

The examples under `examples/cppreference/`, ported from [cppreference.com](https://en.cppreference.com/), are the
exception: as that site's content is, they are under the Creative Commons Attribution-ShareAlike 3.0 Unported License
and the GNU Free Documentation License, which [their licence file](examples/cppreference/LICENSE) gives in full.
