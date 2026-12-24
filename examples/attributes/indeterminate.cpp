//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/misc/attributes/indeterminate.hpp> // XSTD_INDETERMINATE
#include <array>                                  // array
#include <cstddef>                                // size_t
#include <numeric>                                // accumulate, iota
#include <print>                                  // println
#include <ranges>                                 // take

inline constexpr auto capacity = std::size_t{1024};
inline constexpr auto size     = 4;

auto main() -> int
{
        // Only the first elements are written and read, so nothing has to write the others.
        [[XSTD_INDETERMINATE]] std::array<int, capacity> buffer;
        auto const used = buffer | std::views::take(size);
        std::iota(used.begin(), used.end(), 1);
        std::println("{}", std::accumulate(used.begin(), used.end(), 0));
}
