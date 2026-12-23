//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_MISC_FUNCTIONAL_HASH2_COMBINE_HPP
#define XSTD_MISC_FUNCTIONAL_HASH2_COMBINE_HPP

#include <boost/container_hash/hash.hpp> // hash_combine
#include <algorithm>                     // copy_n, reverse
#include <array>                         // array
#include <bit>                           // bit_cast, endian
#include <cstddef>                       // ptrdiff_t, size_t
#include <cstdint>                       // uint64_t
#include <iterator>                      // next

namespace xstd {

// boost::hash_combine as a hash algorithm, over a message's 64-bit words. Its value differs with the width of std::size_t.
class hash2_combine
{
        static constexpr auto word_size = sizeof(std::uint64_t);
        static constexpr auto byte_bits = 8U;

        std::uint64_t m_tail    = 0; // the bytes since the last whole word; first, so that a 32-bit size_t needs no padding
        std::size_t m_seed      = 0;
        std::size_t m_tail_size = 0;

public:
        using result_type = std::size_t;

        [[nodiscard]] hash2_combine() = default;

        [[nodiscard]] explicit hash2_combine(std::uint64_t seed)
        {
                if (seed != 0) {
                        boost::hash_combine(m_seed, seed);
                }
        }

        [[nodiscard]] hash2_combine(void const* seed, std::size_t n)
        {
                if (n != 0) {
                        update(seed, n);
                        static_cast<void>(result());
                }
        }

        void update(void const* data, std::size_t n)
        {
                auto const* p = static_cast<unsigned char const*>(data);
                if (m_tail_size == 0) {
                        for (; n >= word_size; p = std::next(p, std::ptrdiff_t{word_size}), n -= word_size) {
                                boost::hash_combine(m_seed, read_word(p));
                        }
                }
                for (; n != 0; p = std::next(p), --n) {
                        m_tail |= std::uint64_t{*p} << (byte_bits * m_tail_size);
                        if (++m_tail_size == word_size) {
                                boost::hash_combine(m_seed, m_tail);
                                m_tail      = 0;
                                m_tail_size = 0;
                        }
                }
        }

        // The last word holds the bytes left, seven at most, and in its highest byte their number.
        [[nodiscard]] auto result()
                -> result_type
        {
                boost::hash_combine(m_seed, m_tail | (std::uint64_t{m_tail_size} << (byte_bits * (word_size - 1))));
                m_tail      = 0;
                m_tail_size = 0;
                return m_seed;
        }

private:
        [[nodiscard]] static auto read_word(unsigned char const* p) noexcept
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

#endif // XSTD_MISC_FUNCTIONAL_HASH2_COMBINE_HPP
