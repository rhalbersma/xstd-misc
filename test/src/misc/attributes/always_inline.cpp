//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/misc/attributes/always_inline.hpp> // XSTD_ALWAYS_INLINE
#include <boost/test/unit_test.hpp>               // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END
#include <array>                                  // array
#include <cstddef>                                // size_t
#include <utility>                                // index_sequence, make_index_sequence

BOOST_AUTO_TEST_SUITE(Misc)
BOOST_AUTO_TEST_SUITE(Attributes)
BOOST_AUTO_TEST_SUITE(AlwaysInline)

// The unrolled loop a fold expression writes, which is where an optimizer most often declines to inline.
template<std::size_t... N>
[[XSTD_ALWAYS_INLINE]] constexpr auto sum(std::array<int, sizeof...(N)> const& values, std::index_sequence<N...>) noexcept
        -> int
{
        return (0 + ... + values[N]);
}

BOOST_AUTO_TEST_CASE(AFunctionDeclaredWithItKeepsItsMeaning)
{
        constexpr auto values = std::array{1, 2, 3, 4};
        static_assert(sum(values, std::make_index_sequence<values.size()>{}) == 10);
        auto const runtime = std::array{5, 6, 7};
        BOOST_CHECK_EQUAL(sum(runtime, std::make_index_sequence<runtime.size()>{}), 18);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
