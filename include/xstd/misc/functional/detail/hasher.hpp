//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_MISC_FUNCTIONAL_DETAIL_HASHER_HPP
#define XSTD_MISC_FUNCTIONAL_DETAIL_HASHER_HPP

#include <xstd/misc/detail/hash_algorithm.hpp>                // hash_algorithm
#include <xstd/misc/detail/hash_algorithm_is_avalanching.hpp> // hash_algorithm_is_avalanching_v
#include <xstd/misc/functional/detail/nothrow_hash.hpp>       // is_hash2_algorithm_v, is_nothrow_hash_v
#include <xstd/misc/functional/detail/standard_keys.hpp>      // append_key
#include <boost/hash2/get_integral_result.hpp>                // get_integral_result
#include <concepts>                                           // unsigned_integral
#include <cstddef>                                            // size_t
#include <cstdint>                                            // uint32_t, uint64_t
#include <type_traits>                                        // bool_constant, conditional_t

namespace xstd::misc::detail {

// The algorithm's result as Hash2 maps it to std::size_t. Hash2 returns one of that width unchanged, and so does this, as
// its get_integral_result is not constexpr as of 1.92.
template<hash_algorithm H>
[[nodiscard]] constexpr auto size_t_result(H& h)
        -> std::size_t
{
        if constexpr (std::unsigned_integral<typename H::result_type> and sizeof(typename H::result_type) == sizeof(std::size_t)) {
                return static_cast<std::size_t>(h.result());
        } else {
                return boost::hash2::get_integral_result<std::size_t>(h);
        }
}

// A seeded prototype of H, copied on each call so that every key is appended from the same state.
template<hash_algorithm H, class Flavor>
class hasher
{
        H m_prototype{};

        template<class T>
        [[nodiscard]] constexpr auto appended(T const& v) const
                -> H
        {
                auto h = m_prototype;
                append_key(h, Flavor(), v);
                return h;
        }

public:
        // NOLINTNEXTLINE(readability-redundant-typename): clang-cl's -Wc++20-compat rejects the bare dependent name.
        using digest_type = typename H::result_type;

        // Read by boost::hash_is_avalanching: where true, Boost.Unordered's open-addressing tables skip their post-mix.
        using is_avalanching = std::bool_constant<hash_algorithm_is_avalanching_v<H>>;

        // No is_transparent: equal values of different types need not append the same bytes, nor hash equal.

        [[nodiscard]] hasher() = default;

        // MSVC checks C4459 as it instantiates the template, so any namespace-scope seed a consumer declares trips it.
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4459)
#endif
        [[nodiscard]] constexpr explicit hasher(std::uint64_t seed)
                : m_prototype(seed)
        {}
#ifdef _MSC_VER
#pragma warning(pop)
#endif

        [[nodiscard]] constexpr hasher(unsigned char const* p, std::size_t n)
                : m_prototype(p, n)
        {}

        // Unconstrained, since Hash2 declares hash_append void for every T, and noexcept only where std::hash<T> is.
        template<class T>
        [[nodiscard]] constexpr auto operator()(T const& v) const noexcept(is_nothrow_hash_v<H, T>)
                -> std::size_t
        {
                auto h = appended(v);
                return size_t_result(h);
        }

        // The hash of no bytes at all, which differs from every key's, as Hash2 appends at least one byte for each.
        [[nodiscard]] constexpr auto operator()() const noexcept(is_hash2_algorithm_v<H>)
                -> std::size_t
        {
                auto h = m_prototype;
                return size_t_result(h);
        }

        // The algorithm's whole result, as wide on every target, where the call operator folds it to std::size_t.
        template<class T>
        [[nodiscard]] constexpr auto digest(T const& v) const
                -> digest_type
        {
                return appended(v).result();
        }
};

// The algorithm a hash runs at the target's width of std::size_t: H32 where it is at most 32 bits, and H64 otherwise.
template<hash_algorithm H64, hash_algorithm H32>
using native_hash_algorithm_t = std::conditional_t<sizeof(std::size_t) <= sizeof(std::uint32_t), H32, H64>;

} // namespace xstd::misc::detail

#endif // XSTD_MISC_FUNCTIONAL_DETAIL_HASHER_HPP
