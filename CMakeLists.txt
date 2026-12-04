cmake_minimum_required(VERSION 3.21)

project(HLib LANGUAGES CXX)

include(FetchContent)

if(NOT TARGET utf8cpp::utf8cpp)
	FetchContent_Declare(
		utf8cpp
		GIT_REPOSITORY https://github.com/nemtrif/utfcpp.git
		GIT_TAG v4.2.1
		GIT_SHALLOW TRUE
	)
	FetchContent_MakeAvailable(utf8cpp)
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

