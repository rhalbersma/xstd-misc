#          Copyright Rein Halbersma 2014-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

cmake_minimum_required(VERSION 3.28)
project(
    xstd-misc
    VERSION 0.3.0
    DESCRIPTION "Miscellaneous extensions to the C++ Standard Library"
    # Spelled out: project()'s own arguments expand before it sets PROJECT_NAME, so ${PROJECT_NAME} here is empty.
    HOMEPAGE_URL "https://github.com/rhalbersma/xstd-misc"
    LANGUAGES CXX
)

include(GNUInstallDirs)

# The strictly conforming dialect, for every target this project creates.
# Set before any of them; consumers keep control over their own.
set(CMAKE_CXX_EXTENSIONS OFF)

# Boost.Hash2 is no dependency of the target: the headers that name it, functional/, format/digest.hpp and
# concepts/hash_algorithm.hpp, are opt-in, and a consumer who includes one links Boost::hash2 itself.

add_library(
    ${PROJECT_NAME} INTERFACE
)

# Consumed as xstd::misc, following Boost: the package keeps the repository's name
# (find_package(xstd-misc)) while the target is a component of one umbrella namespace,
# so xstd::misc sits beside xstd::ints and xstd::bits the way Boost::mp11 sits beside
# Boost::hash2. EXPORT_NAME is what lets the exported name differ from the target name;
# the alias below must spell the same thing, or an add_subdirectory consumer and a
# find_package consumer would end up with two different names for one library.
set_target_properties(${PROJECT_NAME} PROPERTIES EXPORT_NAME misc)
add_library(xstd::misc ALIAS ${PROJECT_NAME})

# No target_include_directories: the HEADERS file set below adds its base
# directory, and install(TARGETS ... FILE_SET) adds the install destination.
target_compile_features(
    ${PROJECT_NAME} INTERFACE
    cxx_std_20
)

target_sources(
    ${PROJECT_NAME} INTERFACE
    FILE_SET HEADERS
    BASE_DIRS include
    FILES
        include/xstd/misc.hpp
        include/xstd/misc/attributes.hpp
        include/xstd/misc/attributes/always_inline.hpp
        include/xstd/misc/attributes/indeterminate.hpp
        include/xstd/misc/attributes/no_unique_address.hpp
        include/xstd/misc/concepts.hpp
        include/xstd/misc/concepts/container_compatible_range.hpp
        include/xstd/misc/concepts/hash_algorithm.hpp
        include/xstd/misc/concepts/proxy_iterator.hpp
        include/xstd/misc/concepts/proxy_reference.hpp
        include/xstd/misc/concepts/proxy_semi_iterator.hpp
        include/xstd/misc/concepts/proxy_semi_reference.hpp
        include/xstd/misc/concepts/simple_allocator.hpp
        include/xstd/misc/concepts/specialization_of.hpp
        include/xstd/misc/detail/empty_member_type.hpp
        include/xstd/misc/detail/hash2_algorithms_fwd.hpp
        include/xstd/misc/detail/hash_algorithm.hpp
        include/xstd/misc/detail/hash_algorithm_is_avalanching.hpp
        include/xstd/misc/detail/is_specialization_of.hpp
        include/xstd/misc/detail/no_unique_address.hpp
        include/xstd/misc/detail/proxy_reference.hpp
        include/xstd/misc/detail/proxy_semi_iterator.hpp
        include/xstd/misc/detail/proxy_semi_reference.hpp
        include/xstd/misc/format.hpp
        include/xstd/misc/format/detail/hex_spec.hpp
        include/xstd/misc/format/detail/throw_format_error.hpp
        include/xstd/misc/format/digest.hpp
        include/xstd/misc/functional.hpp
        include/xstd/misc/functional/detail/hasher.hpp
        include/xstd/misc/functional/detail/nothrow_hash.hpp
        include/xstd/misc/functional/detail/standard_keys.hpp
        include/xstd/misc/functional/detail/value_hasher.hpp
        include/xstd/misc/functional/digest.hpp
        include/xstd/misc/functional/hash.hpp
        include/xstd/misc/functional/hash2_combine.hpp
        include/xstd/misc/functional/hash2_zobrist.hpp
        include/xstd/misc/type_traits.hpp
        include/xstd/misc/type_traits/conditional_data_member.hpp
        include/xstd/misc/type_traits/empty_base_type.hpp
        include/xstd/misc/type_traits/empty_member_type.hpp
        include/xstd/misc/type_traits/hash_algorithm_is_avalanching.hpp
        include/xstd/misc/type_traits/is_specialization_of.hpp
        include/xstd/misc/utility.hpp
        include/xstd/misc/utility/to_underlying.hpp
)

# Tests and their Boost.Test dependency only exist when xstd-misc is being
# developed; a consumer vendoring this directory gets the header-only target.
if(PROJECT_IS_TOP_LEVEL)
    include(CTest)
    if(BUILD_TESTING)
        add_subdirectory(test)
    endif()
endif()

install(
    TARGETS ${PROJECT_NAME}
    EXPORT ${PROJECT_NAME}Targets
    FILE_SET HEADERS
)
# A consumer who has only the install tree still has the licence it is granted under.
install(
    FILES ${CMAKE_CURRENT_SOURCE_DIR}/LICENSE_1_0.txt
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/licenses/${PROJECT_NAME}
)
install(
    EXPORT ${PROJECT_NAME}Targets
    NAMESPACE xstd::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

# So consumers can find_package(xstd-misc CONFIG). ARCH_INDEPENDENT because a
# header-only library has no architecture-specific binaries.
include(CMakePackageConfigHelpers)
configure_package_config_file(
    cmake/${PROJECT_NAME}Config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    COMPATIBILITY SameMinorVersion
    ARCH_INDEPENDENT
)
install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)
