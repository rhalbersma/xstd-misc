//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/misc/concepts/hash_algorithm.hpp>  // hash_algorithm
#include <xstd/misc/functional/digest.hpp>        // digest
#include <xstd/misc/functional/hash2_zobrist.hpp> // hash2_zobrist
#include <test/constexpr_check.hpp>               // XSTD_CONSTEXPR_CHECK
#include <boost/test/unit_test.hpp>               // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_CHECK_NE
#include <algorithm>                              // sort, unique
#include <array>                                  // array
#include <concepts>                               // same_as
#include <cstddef>                                // ptrdiff_t, size_t
#include <cstdint>                                // uint64_t
#include <iterator>                               // next
#include <numeric>                                // iota
#include <type_traits>                            // is_convertible_v
#include <vector>                                 // vector

namespace {

// Two whole words and five bytes.
constexpr std::size_t message_size = 21;
constexpr std::size_t num_words    = 3;

using zobrist = xstd::hash2_zobrist<num_words>;
using message = std::array<unsigned char, message_size>;

constexpr auto counting = []() -> message {
        auto bytes = message();
        std::iota(bytes.begin(), bytes.end(), static_cast<unsigned char>(1));
        return bytes;
}();

constexpr auto squares = []() -> message {
        auto bytes = message();
        for (std::size_t i = 0; i < message_size; ++i) {
                bytes[i] = static_cast<unsigned char>(i * i);
        }
        return bytes;
}();

constexpr auto xor_of(message const& a, message const& b)
        -> message
{
        auto bytes = message();
        for (std::size_t i = 0; i < message_size; ++i) {
                bytes[i] = static_cast<unsigned char>(a[i] ^ b[i]);
        }
        return bytes;
}

constexpr auto hash_of(message const& m, zobrist h = zobrist())
        -> std::uint64_t
{
        h.update(m.data(), m.size());
        return h.result();
}

} // namespace

BOOST_AUTO_TEST_SUITE(Misc)
BOOST_AUTO_TEST_SUITE(Functional)
BOOST_AUTO_TEST_SUITE(Hash2Zobrist)

BOOST_AUTO_TEST_CASE(ModelsHashAlgorithm)
{
        XSTD_CONSTEXPR_CHECK(xstd::hash_algorithm<zobrist>);
        XSTD_CONSTEXPR_CHECK((std::same_as<zobrist::result_type, std::uint64_t>));
        XSTD_CONSTEXPR_CHECK((not std::is_convertible_v<std::uint64_t, zobrist>));
}

BOOST_AUTO_TEST_CASE(HashesInConstantExpressions)
{
        constexpr auto hash = hash_of(counting);
        BOOST_CHECK_EQUAL(hash_of(counting), hash);
        XSTD_CONSTEXPR_CHECK(hash_of(message()) == 0);
}

// The hash of a change updates the hash of what it changed, from any seed, and once more takes the update back.
BOOST_AUTO_TEST_CASE(TheHashOfAnXorIsTheXorOfTheHashes)
{
        constexpr auto change = xor_of(counting, squares);
        XSTD_CONSTEXPR_CHECK((hash_of(counting) ^ hash_of(change)) == hash_of(squares));
        for (auto const seed : {std::uint64_t{0}, std::uint64_t{1}, std::uint64_t{42}, ~std::uint64_t{0}}) {
                BOOST_CHECK_EQUAL(hash_of(counting, zobrist(seed)) ^ hash_of(change), hash_of(squares, zobrist(seed)));
                BOOST_CHECK_EQUAL(hash_of(squares, zobrist(seed)) ^ hash_of(change), hash_of(counting, zobrist(seed)));
        }
}

BOOST_AUTO_TEST_CASE(SplittingAMessageKeepsItsHash)
{
        constexpr auto hash = hash_of(counting);
        for (std::size_t i = 0; i <= message_size; ++i) {
                for (auto j = i; j <= message_size; ++j) {
                        auto h = zobrist();
                        h.update(counting.data(), i);
                        h.update(std::next(counting.data(), static_cast<std::ptrdiff_t>(i)), j - i);
                        h.update(static_cast<void const*>(std::next(counting.data(), static_cast<std::ptrdiff_t>(j))), message_size - j);
                        BOOST_CHECK_EQUAL(h.result(), hash);
                }
        }
}

// No two of a message's bits share a key, and no two keys xor to a third.
BOOST_AUTO_TEST_CASE(OneOrTwoBitsHashApart)
{
        constexpr std::size_t num_bits = message_size * 8;
        auto keys                      = std::vector<std::uint64_t>();
        for (std::size_t i = 0; i < num_bits; ++i) {
                auto bytes   = message();
                bytes[i / 8] = static_cast<unsigned char>(1U << (i % 8));
                keys.push_back(hash_of(bytes));
        }
        auto hashes = keys;
        for (std::size_t i = 0; i < num_bits; ++i) {
                for (auto j = i + 1; j < num_bits; ++j) {
                        hashes.push_back(keys[i] ^ keys[j]);
                }
        }
        std::ranges::sort(hashes);
        BOOST_CHECK(std::ranges::unique(hashes).empty());
        BOOST_CHECK_NE(hashes.front(), 0);
}

// A message has the same hash whatever longer messages the algorithm has room for.
BOOST_AUTO_TEST_CASE(TheRoomForAMessageDoesNotCount)
{
        auto h = xstd::hash2_zobrist<num_words + 1>();
        h.update(counting.data(), counting.size());
        BOOST_CHECK_EQUAL(h.result(), hash_of(counting));
}

BOOST_AUTO_TEST_CASE(ASeedCounts)
{
        constexpr auto hash = hash_of(counting);
        BOOST_CHECK_EQUAL(hash_of(counting, zobrist(0)), hash);
        BOOST_CHECK_EQUAL(hash_of(counting, zobrist(squares.data(), 0)), hash);
        BOOST_CHECK_NE(hash_of(counting, zobrist(1)), hash);
        BOOST_CHECK_NE(hash_of(counting, zobrist(squares.data(), squares.size())), hash);
        BOOST_CHECK_EQUAL(hash_of(counting, zobrist(static_cast<void const*>(squares.data()), squares.size())), hash_of(counting, zobrist(squares.data(), squares.size())));
}

// Hash2 asks that repeated calls of result() yield a sequence of values.
BOOST_AUTO_TEST_CASE(EachResultAdvancesTheState)
{
        auto h            = zobrist();
        auto const first  = h.result();
        auto const second = h.result();
        BOOST_CHECK_EQUAL(first, 0);
        BOOST_CHECK_NE(second, first);
        BOOST_CHECK_NE(h.result(), second);
}

BOOST_AUTO_TEST_CASE(HashesAKeyThroughItsHashAppend)
{
        using key    = std::array<std::uint64_t, 2>;
        using digest = xstd::digest<key, zobrist>;
        BOOST_CHECK_EQUAL(digest()({5, 6}) ^ digest()({5U ^ 9U, 6U ^ 10U}), digest()({9, 10}));
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
