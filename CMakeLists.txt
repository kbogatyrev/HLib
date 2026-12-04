cmake_minimum_required(VERSION 3.24)

project(HLib LANGUAGES CXX)

#
# utf8cpp: use an installed package if find_package() locates a compatible
# version, otherwise download the pinned tag. A parent project may also define
# utf8cpp::utf8cpp before adding HLib, in which case nothing is done here.
#
include(FetchContent)

if(NOT TARGET utf8cpp::utf8cpp)
	FetchContent_Declare(
		utf8cpp
		GIT_REPOSITORY https://github.com/nemtrif/utfcpp.git
		GIT_TAG v4.2.1
		GIT_SHALLOW TRUE
		FIND_PACKAGE_ARGS 4.0
	)
	FetchContent_MakeAvailable(utf8cpp)
endif()

if(NOT TARGET utf8cpp::utf8cpp)
	message(FATAL_ERROR "utf8cpp target not found")
endif()

add_library(HLib INTERFACE)

target_link_libraries(HLib
		INTERFACE
		utf8cpp::utf8cpp)

target_include_directories(HLib
		INTERFACE
		${CMAKE_CURRENT_SOURCE_DIR})

target_compile_features(HLib
		INTERFACE
		cxx_std_20)

option(HLIB_BUILD_TESTS "Build HLib tests" ON)

if(HLIB_BUILD_TESTS)
	add_subdirectory(tests)
endif()

