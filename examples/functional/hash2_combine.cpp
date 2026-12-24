//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/misc/functional/hash.hpp>          // hash
#include <xstd/misc/functional/hash2_combine.hpp> // hash2_combine
#include <cstdint>                                // uint64_t
#include <print>                                  // println
#include <unordered_set>                          // unordered_set
#include <utility>                                // pair

auto main() -> int
{
        // An algorithm like any of Boost.Hash2's: named once, for any key with a hash_append.
        using key    = std::pair<std::uint64_t, std::uint64_t>;
        using hasher = xstd::hash<key, xstd::hash2_combine>;

        auto const seen = std::unordered_set<key, hasher>({{1, 2}, {2, 1}, {1, 2}});
        std::println("{}", seen.size());
        std::println("{}", seen.contains({2, 1}));
}
