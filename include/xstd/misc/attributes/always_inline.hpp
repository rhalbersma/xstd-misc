//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_MISC_ATTRIBUTES_ALWAYS_INLINE_HPP
#define XSTD_MISC_ATTRIBUTES_ALWAYS_INLINE_HPP

// The vendor spelling where the compiler has it: each compiler reports an attribute it does not recognize.
#if __has_cpp_attribute(msvc::forceinline)
#define XSTD_ALWAYS_INLINE msvc::forceinline
#else
#define XSTD_ALWAYS_INLINE gnu::always_inline
#endif

#endif // XSTD_MISC_ATTRIBUTES_ALWAYS_INLINE_HPP
