# https://cmake.org/cmake/help/latest/variable/CMAKE_BUILD_TYPE.html
# -DCMAKE_BUILD_TYPE=RelWithDebInfo -> -g -O2
# -DCMAKE_BUILD_TYPE=Debug -> -g
# -DCMAKE_BUILD_TYPE=Release -> -O3 -DNDEBUG

# -DCMAKE_CXX_FLAGS_RELWITHDEBINFO="-g -O2"
# -DCMAKE_CXX_FLAGS_DEBUG="-g"
# -DCMAKE_CXX_FLAGS_RELEASE="-O3 -DNDEBUG"

cmake_minimum_required(VERSION 3.22)
project(libcppmap VERSION 1.0.0 LANGUAGES CXX)

add_library(cppmap_compiler_flags INTERFACE)
target_compile_features(cppmap_compiler_flags INTERFACE cxx_std_20)

set(CMAKE_CXX_STANDARD 20)
set(gcc_like_cxx "$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>")
set(msvc_cxx "$<COMPILE_LANG_AND_ID:CXX,MSVC>")

target_compile_options(cppmap_compiler_flags INTERFACE
    "$<${gcc_like_cxx}:-Wall;-Wextra;-Wshadow;-Wformat=2;-Wunused;>"
    "$<${msvc_cxx}:-W3>")

option(BUILD_SHARED_LIBS "Build using shared libraries" ON)
set(CMAKE_BUILD_TYPE Debug)

add_subdirectory(${PROJECT_SOURCE_DIR}/cppmap)
#add_subdirectory(${PROJECT_SOURCE_DIR}/src)
add_subdirectory(${PROJECT_SOURCE_DIR}/test)

# build deb package
set(CPACK_PACKAGE_NAME ${PROJECT_NAME})
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "cppmap library")
#set(CPACK_PACKAGING_INSTALL_PREFIX "/usr/local")
#set(CPACK_COMPONENTS_GROUPING ALL_COMPONENTS_IN_ONE)
set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
set(CPACK_DEBIAN_PACKAGE_VERSION "1.0")
set(CPACK_DEBIAN_PACKAGE_ARCHITECTURE "amd64")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "libc6 (>= 2.39)")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "mj12code <mj12code@gmail.com>")
set(CPACK_DEBIAN_PACKAGE_DESCRIPTION "cppmap library")
set(CPACK_DEBIAN_PACKAGE_SECTION "devel")
set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
set(CPACK_DEBIAN_ARCHIVE_TYPE "gnutar")
set(CPACK_DEBIAN_COMPRESSION_TYPE "gzip")
#set(CPACK_DEB_COMPONENT_INSTALL YES)
include(CPack)













