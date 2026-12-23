//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/misc/concepts/hash_algorithm.hpp>  // hash_algorithm
#include <xstd/misc/functional/hash.hpp>          // hash
#include <xstd/misc/functional/hash2_combine.hpp> // hash2_combine
#include <test/constexpr_check.hpp>               // XSTD_CONSTEXPR_CHECK
#include <boost/container_hash/hash.hpp>          // hash_combine
#include <boost/test/unit_test.hpp>               // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_CHECK_LT, BOOST_CHECK_NE
#include <algorithm>                              // sort, unique
#include <array>                                  // array
#include <cmath>                                  // abs, sqrt
#include <concepts>                               // same_as
#include <cstddef>                                // ptrdiff_t, size_t
#include <cstdint>                                // uint64_t
#include <iterator>                               // next
#include <numeric>                                // iota
#include <type_traits>                            // is_convertible_v
#include <vector>                                 // vector

namespace {

using xstd::hash2_combine;

// Two whole words and five bytes.
constexpr std::size_t message_size = 21;

constexpr auto message = []() -> std::array<unsigned char, message_size> {
        auto bytes = std::array<unsigned char, message_size>();
        std::iota(bytes.begin(), bytes.end(), static_cast<unsigned char>(1));
        return bytes;
}();

} // namespace

BOOST_AUTO_TEST_SUITE(Misc)
BOOST_AUTO_TEST_SUITE(Functional)
BOOST_AUTO_TEST_SUITE(Hash2Combine)

BOOST_AUTO_TEST_CASE(ModelsHashAlgorithm)
{
        XSTD_CONSTEXPR_CHECK(xstd::hash_algorithm<hash2_combine>);
        XSTD_CONSTEXPR_CHECK((std::same_as<hash2_combine::result_type, std::size_t>));
        XSTD_CONSTEXPR_CHECK((not std::is_convertible_v<std::uint64_t, hash2_combine>));
}

// The first byte of a word is its lowest, on a target of either byte order, and the last word counts the bytes left.
BOOST_AUTO_TEST_CASE(CombinesTheWordsOfAMessage)
{
        constexpr auto bytes = std::array<unsigned char, 9>{1, 2, 3, 4, 5, 6, 7, 8, 9};
        auto h               = hash2_combine();
        h.update(bytes.data(), bytes.size());

        std::size_t seed = 0;
        boost::hash_combine(seed, std::uint64_t{0x0807'0605'0403'0201});
        boost::hash_combine(seed, std::uint64_t{0x0100'0000'0000'0009});
        BOOST_CHECK_EQUAL(h.result(), seed);
}

BOOST_AUTO_TEST_CASE(SplittingAMessageKeepsItsHash)
{
        auto whole = hash2_combine();
        whole.update(message.data(), message.size());
        auto const hash = whole.result();
        for (std::size_t i = 0; i <= message.size(); ++i) {
                for (auto j = i; j <= message.size(); ++j) {
                        auto h = hash2_combine();
                        h.update(message.data(), i);
                        h.update(std::next(message.data(), static_cast<std::ptrdiff_t>(i)), j - i);
                        h.update(std::next(message.data(), static_cast<std::ptrdiff_t>(j)), message.size() - j);
                        BOOST_CHECK_EQUAL(h.result(), hash);
                }
        }
}

BOOST_AUTO_TEST_CASE(TheLengthOfAMessageCounts)
{
        constexpr auto zeros = std::array<unsigned char, 17>{};
        auto hashes          = std::vector<std::size_t>();
        for (std::size_t n = 0; n <= zeros.size(); ++n) {
                auto h = hash2_combine();
                h.update(zeros.data(), n);
                hashes.push_back(h.result());
        }
        std::ranges::sort(hashes);
        BOOST_CHECK(std::ranges::unique(hashes).empty());
}

BOOST_AUTO_TEST_CASE(ASeedCounts)
{
        constexpr auto seed = std::uint64_t{42};
        auto unseeded       = hash2_combine();
        auto zero           = hash2_combine(0);
        auto empty          = hash2_combine(message.data(), 0);
        auto seeded         = hash2_combine(seed);
        auto keyed          = hash2_combine(message.data(), message.size());
        auto const hash     = unseeded.result();
        BOOST_CHECK_EQUAL(zero.result(), hash);
        BOOST_CHECK_EQUAL(empty.result(), hash);
        BOOST_CHECK_NE(seeded.result(), hash);
        BOOST_CHECK_NE(keyed.result(), hash);
}

// Hash2 asks that repeated calls of result() yield a sequence of values.
BOOST_AUTO_TEST_CASE(EachResultAdvancesTheState)
{
        auto h           = hash2_combine();
        auto const first = h.result();
        BOOST_CHECK_NE(h.result(), first);
}

// The chi-squared statistic of consecutive keys over a table's buckets, within six standard deviations of a random hash's.
BOOST_AUTO_TEST_CASE(SpreadsConsecutiveKeysOverATable)
{
        constexpr std::size_t num_buckets = 1024;
        constexpr auto num_keys           = num_buckets * 16;
        auto counts                       = std::vector<double>(num_buckets);
        for (auto key = std::uint64_t{0}; key < num_keys; ++key) {
                ++counts[xstd::hash<std::uint64_t, hash2_combine>()(key) % num_buckets];
        }
        constexpr auto expected = static_cast<double>(num_keys) / num_buckets;
        auto chi_squared        = 0.0;
        for (auto const n : counts) {
                chi_squared += (n - expected) * (n - expected) / expected;
        }
        constexpr auto degrees_of_freedom = num_buckets - 1.0;
        BOOST_CHECK_LT(std::abs(chi_squared - degrees_of_freedom), 6 * std::sqrt(2 * degrees_of_freedom));
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
