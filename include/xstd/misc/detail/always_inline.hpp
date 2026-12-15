//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_MISC_DETAIL_ALWAYS_INLINE_HPP
#define XSTD_MISC_DETAIL_ALWAYS_INLINE_HPP

// MSVC reports another vendor's attribute it does not recognize, so each compiler gets its own spelling.
#if defined(_MSC_VER) && !defined(__clang__)
#define XSTD_ALWAYS_INLINE msvc::forceinline
#else
#define XSTD_ALWAYS_INLINE gnu::always_inline
#endif

#endif // XSTD_MISC_DETAIL_ALWAYS_INLINE_HPP
