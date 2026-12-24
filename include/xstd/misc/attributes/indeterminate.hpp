//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_MISC_ATTRIBUTES_INDETERMINATE_HPP
#define XSTD_MISC_ATTRIBUTES_INDETERMINATE_HPP

// GCC 16 honours the attribute without reporting it, which GCC 17 does. A compiler without it is given no attribute.
#if __has_cpp_attribute(indeterminate) || (defined(__GNUC__) && !defined(__clang__) && __GNUC__ >= 16)
#define XSTD_INDETERMINATE indeterminate
#else
#define XSTD_INDETERMINATE
#endif

#endif // XSTD_MISC_ATTRIBUTES_INDETERMINATE_HPP
