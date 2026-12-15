//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/misc/attributes/always_inline.hpp> // XSTD_ALWAYS_INLINE
#include <array>                                  // array
#include <cstddef>                                // size_t
#include <print>                                  // println
#include <utility>                                // index_sequence, make_index_sequence

inline constexpr auto weights = std::array{1, 2, 4, 8};

// A fold expression over the weights: inlined, each one reaches its multiplication as a constant.
template<std::size_t... N>
[[XSTD_ALWAYS_INLINE]] constexpr auto weighted_sum(std::array<int, sizeof...(N)> const& values, std::index_sequence<N...>) noexcept
        -> int
{
        return (0 + ... + (weights[N] * values[N]));
}

auto main() -> int
{
        auto const values = std::array{1, 0, 1, 1};
        std::println("{}", weighted_sum(values, std::make_index_sequence<weights.size()>{}));
}
