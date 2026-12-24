//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/misc/functional/digest.hpp>        // digest
#include <xstd/misc/functional/hash2_zobrist.hpp> // hash2_zobrist
#include <array>                                  // array
#include <cstdint>                                // uint64_t
#include <print>                                  // println

auto main() -> int
{
        // A board of the black and the white pieces, and a move of a black piece from square 3 to square 8.
        using board            = std::array<std::uint64_t, 2>;
        using zobrist          = xstd::digest<board, xstd::hash2_zobrist<2>>;
        constexpr auto before  = board{0b0'0000'1010, 0b1'0000'0000'0000};
        constexpr auto change  = board{0b1'0000'1000, 0};
        constexpr auto after   = board{before[0] ^ change[0], before[1] ^ change[1]};
        constexpr auto updated = zobrist()(before) ^ zobrist()(change);
        std::println("{}", updated == zobrist()(after));
        std::println("{}", updated == zobrist()(before));
}
