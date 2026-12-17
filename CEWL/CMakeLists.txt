cmake_minimum_required(VERSION 3.16)
project(CEWL LANGUAGES C CXX)

add_executable(navmanshell WIN32 navmanshell.cpp)

# Windows CE's common-controls import library.
target_link_libraries(navmanshell PRIVATE commctrl)

# The cross-toolchain provides the target sysroot and Windows CE subsystem
# settings through setup-env.sh and its CMake toolchain file.
