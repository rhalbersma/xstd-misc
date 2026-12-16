//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_MISC_ATTRIBUTES_ALWAYS_INLINE_HPP
#define XSTD_MISC_ATTRIBUTES_ALWAYS_INLINE_HPP

// Clang 23 reports msvc::forceinline on every target and ignores it off MSVC; only MSVC lacks gnu::always_inline.
#if __has_cpp_attribute(gnu::always_inline)
#define XSTD_ALWAYS_INLINE gnu::always_inline
#else
#define XSTD_ALWAYS_INLINE msvc::forceinline
#endif

#endif // XSTD_MISC_ATTRIBUTES_ALWAYS_INLINE_HPP
