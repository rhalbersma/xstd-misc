//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_MISC_DETAIL_NO_UNIQUE_ADDRESS_HPP
#define XSTD_MISC_DETAIL_NO_UNIQUE_ADDRESS_HPP

// The vendor spelling where the compiler has it: on an MSVC target the standard one is layout-neutral.
#if __has_cpp_attribute(msvc::no_unique_address)
#define XSTD_NO_UNIQUE_ADDRESS msvc::no_unique_address
#else
#define XSTD_NO_UNIQUE_ADDRESS no_unique_address
#endif

#endif // XSTD_MISC_DETAIL_NO_UNIQUE_ADDRESS_HPP
