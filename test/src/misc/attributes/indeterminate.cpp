//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/misc/attributes/indeterminate.hpp> // XSTD_INDETERMINATE
#include <boost/test/unit_test.hpp>               // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END
#include <array>                                  // array
#include <cstddef>                                // size_t

BOOST_AUTO_TEST_SUITE(Misc)
BOOST_AUTO_TEST_SUITE(Attributes)
BOOST_AUTO_TEST_SUITE(Indeterminate)

// A list whose constructor leaves its elements alone, which is where writing over them costs the most.
class small_list
{
        std::array<int, 128> m_data; // unwritten beyond m_size
        std::size_t m_size = 0;

public:
        void push_back(int x)
        {
                m_data.at(m_size++) = x;
        }

        [[nodiscard]] auto back() const
                -> int
        {
                return m_data.at(m_size - 1);
        }

        [[nodiscard]] auto size() const noexcept
                -> std::size_t
        {
                return m_size;
        }
};

BOOST_AUTO_TEST_CASE(AVariableDeclaredWithItIsStillConstructed)
{
        [[XSTD_INDETERMINATE]] small_list list;
        BOOST_CHECK_EQUAL(list.size(), 0U);
        list.push_back(42);
        BOOST_CHECK_EQUAL(list.size(), 1U);
        BOOST_CHECK_EQUAL(list.back(), 42);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
