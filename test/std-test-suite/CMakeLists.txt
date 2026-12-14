#          Copyright Rein Halbersma 2014-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

# cpp-ci at the commit the workflows pin, so each suite's tag is the one its stable rung builds with.
file(STRINGS "${PROJECT_SOURCE_DIR}/.github/cpp-ci.toml" cpp_ci_pin REGEX "^pin = \"[0-9a-f]+\"" LIMIT_COUNT 1)
if(NOT cpp_ci_pin MATCHES "\"([0-9a-f]+)\"")
    message(FATAL_ERROR "no cpp-ci pin in .github/cpp-ci.toml")
endif()

include(FetchContent)
FetchContent_Declare(
    cpp-ci
    GIT_REPOSITORY https://github.com/rhalbersma/cpp-ci.git
    GIT_TAG ${CMAKE_MATCH_1}
)
FetchContent_MakeAvailable(cpp-ci)
include(${cpp-ci_SOURCE_DIR}/cmake/StdTestSuite.cmake)

# The suites test to_underlying from C++23, the first standard to declare it.
set(CMAKE_CXX_STANDARD 23)

# The development rung runs GCC trunk's libstdc++ tests through the stable rung's mapping, reporting stale entries.
set(XSTD_MISC_STD_TEST_SUITE_RUNG stable CACHE STRING "The cpp-ci rung whose pinned suites run: stable, or development")
set_property(CACHE XSTD_MISC_STD_TEST_SUITE_RUNG PROPERTY STRINGS stable development)
if(XSTD_MISC_STD_TEST_SUITE_RUNG STREQUAL "development")
    std_test_suite(libstdcxx MAPPING mapping.toml LINK_LIBRARIES xstd::misc Boost::hash2 RUNG development WARN_STALE)
    return()
endif()

# The suites test hash, whose Boost.Hash2 its consumer links.
if(NOT MSVC)
    # The libc++ and libstdc++ tests need a GCC- or Clang-style driver; the MSVC STL's alone run under MSVC.
    std_test_suite(libcxx MAPPING mapping.toml LINK_LIBRARIES xstd::misc Boost::hash2)
    std_test_suite(libstdcxx MAPPING mapping.toml LINK_LIBRARIES xstd::misc Boost::hash2)
endif()
std_test_suite(msvc-stl MAPPING mapping.toml LINK_LIBRARIES xstd::misc Boost::hash2)
