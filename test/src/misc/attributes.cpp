//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/misc/attributes.hpp> // XSTD_ALWAYS_INLINE, XSTD_INDETERMINATE, XSTD_NO_UNIQUE_ADDRESS
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END

BOOST_AUTO_TEST_SUITE(Misc)
BOOST_AUTO_TEST_SUITE(Attributes)

[[XSTD_ALWAYS_INLINE]] constexpr auto twice(int x) noexcept
        -> int
{
        return 2 * x;
}

struct empty
{};

struct storage
{
        [[XSTD_NO_UNIQUE_ADDRESS]] empty value;
        int payload;
};

// The front door opens on every room behind it: reached through the umbrella alone.
BOOST_AUTO_TEST_CASE(ReExportsTheWholeDirectory)
{
        static_assert(twice(21) == 42);
        static_assert(sizeof(storage) == sizeof(int));
        [[XSTD_INDETERMINATE]] storage s;
        s.payload = twice(21);
        BOOST_CHECK_EQUAL(s.payload, 42);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
