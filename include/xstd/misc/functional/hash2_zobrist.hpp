//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_MISC_FUNCTIONAL_HASH2_ZOBRIST_HPP
#define XSTD_MISC_FUNCTIONAL_HASH2_ZOBRIST_HPP

#include <boost/hash2/xxhash.hpp> // xxhash_64
#include <algorithm>              // copy_n, reverse
#include <array>                  // array
#include <bit>                    // bit_cast, countr_zero, endian
#include <cassert>                // assert
#include <cstddef>                // ptrdiff_t, size_t
#include <cstdint>                // uint64_t
#include <iterator>               // next
#include <utility>                // exchange, index_sequence, make_index_sequence

namespace xstd {

// Zobrist hashing as a hash algorithm: the xor of a key for every bit set in a message of at most NumWords 64-bit words.
// The hash of two such messages' xor is the xor of their hashes, which updates a hash by what changed in its message.
// https://www.chessprogramming.org/Zobrist_Hashing
template<std::size_t NumWords>
        requires (NumWords > 0)
class hash2_zobrist
{
        static constexpr auto word_size        = sizeof(std::uint64_t);
        static constexpr std::size_t byte_bits = 8;
        static constexpr auto word_bits        = word_size * byte_bits;

        using word_keys = std::array<std::uint64_t, word_bits>;

        std::uint64_t m_hash = 0;
        std::uint64_t m_size = 0; // of the message so far, in bytes

        template<std::size_t Word>
        [[nodiscard]] static constexpr auto make_keys() noexcept
                -> word_keys
        {
                auto table = word_keys();
                for (std::size_t bit = 0; bit < word_bits; ++bit) {
                        table[bit] = boost::hash2::xxhash_64((Word * word_bits) + bit + 1).result();
                }
                return table;
        }

        // Each word's keys are a constant of their own, which keeps their evaluation within a compiler's limits.
        template<std::size_t Word>
        static constexpr word_keys keys_of = make_keys<Word>();

        template<std::size_t... Words>
        [[nodiscard]] static constexpr auto make_table(std::index_sequence<Words...>) noexcept
                -> std::array<word_keys, NumWords>
        {
                return {{keys_of<Words>...}};
        }

        static constexpr std::array<word_keys, NumWords> keys = make_table(std::make_index_sequence<NumWords>());

public:
        using result_type = std::uint64_t;

        [[nodiscard]] hash2_zobrist() = default;

        [[nodiscard]] explicit constexpr hash2_zobrist(std::uint64_t seed)
                : m_hash(seed)
        {}

        [[nodiscard]] constexpr hash2_zobrist(unsigned char const* seed, std::size_t n)
                : m_hash(n != 0 ? boost::hash2::xxhash_64(seed, n).result() : 0)
        {}

        [[nodiscard]] hash2_zobrist(void const* seed, std::size_t n)
                : hash2_zobrist(static_cast<unsigned char const*>(seed), n)
        {}

        constexpr void update(unsigned char const* p, std::size_t n)
        {
                assert(n <= (NumWords * word_size) - m_size);
                for (; n != 0 and m_size % word_size != 0; p = std::next(p), --n) {
                        update_byte(*p);
                }
                for (; n >= word_size; p = std::next(p, std::ptrdiff_t{word_size}), n -= word_size) {
                        update_word(read_word(p), 0);
                        m_size += word_size;
                }
                for (; n != 0; p = std::next(p), --n) {
                        update_byte(*p);
                }
        }

        void update(void const* data, std::size_t n)
        {
                update(static_cast<unsigned char const*>(data), n);
        }

        // The first result is the xor alone, on which updating a hash relies.
        [[nodiscard]] constexpr auto result()
                -> result_type
        {
                return std::exchange(m_hash, boost::hash2::xxhash_64(m_hash).result());
        }

private:
        constexpr void update_byte(unsigned char byte)
        {
                update_word(byte, static_cast<std::size_t>(m_size % word_size) * byte_bits);
                ++m_size;
        }

        constexpr void update_word(std::uint64_t word, std::size_t offset)
        {
                auto const& place = keys[static_cast<std::size_t>(m_size / word_size)];
                auto hash         = m_hash;
                for (; word != 0; word &= word - 1) {
                        hash ^= place[offset + static_cast<std::size_t>(std::countr_zero(word))];
                }
                m_hash = hash;
        }

        [[nodiscard]] static constexpr auto read_word(unsigned char const* p) noexcept
                -> std::uint64_t
        {
                auto bytes = std::array<unsigned char, word_size>();
                std::copy_n(p, word_size, bytes.begin());
                if constexpr (std::endian::native == std::endian::big) {
                        std::ranges::reverse(bytes);
                }
                return std::bit_cast<std::uint64_t>(bytes);
        }
};

} // namespace xstd

#endif // XSTD_MISC_FUNCTIONAL_HASH2_ZOBRIST_HPP
