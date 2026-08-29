cmake_minimum_required(VERSION 3.20)

project(
		JSONParser
		VERSION 0.1
		LANGUAGES CXX
)

# ----------------------------
# C++ configuration
# ----------------------------

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


# MSVC runtime
if(MSVC)
	set(CMAKE_MSVC_RUNTIME_LIBRARY
			"MultiThreaded$<$<CONFIG:Debug>:Debug>"
	)
endif()


# ----------------------------
# Build options
# ----------------------------

option(
		PRODUCTION_BUILD
		"Build production version"
		OFF
)

option(
		JSONPARSER_BUILD_TESTS
		"Build JSONParserTests"
		OFF
)

option(
		JSONPARSER_BUILD_BENCHMARKS
		"Build JSONParserBenchmarks"
		OFF
)

# ----------------------------
# Sources
# ----------------------------

file(GLOB_RECURSE PROJECT_SOURCES
		CONFIGURE_DEPENDS
		"${CMAKE_CURRENT_SOURCE_DIR}/src/json/*.cpp"
)

add_library(
		JSONParserLib
		${PROJECT_SOURCES}
)

add_library(
		json ALIAS JSONParserLib
)

target_include_directories(
		JSONParserLib
		PUBLIC
		"${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# ----------------------------
# Tests
# ----------------------------

if(JSONPARSER_BUILD_TESTS)

	add_executable(
			JSONParserManualTests
			tests/main/main.cpp
	)

	target_link_libraries(
			JSONParserManualTests
			PRIVATE
			JSONParserLib
	)

	include(FetchContent)
	FetchContent_Declare(
			googletest
			URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
	)

	FetchContent_MakeAvailable(googletest)

	add_executable(
			JSONParserTests
			tests/unit/MainTests.cpp
	)

	target_link_libraries(
			JSONParserTests
			PRIVATE
			JSONParserLib
			GTest::gtest_main
	)

	include(CTest)
	enable_testing()

	include(GoogleTest)
	gtest_discover_tests(JSONParserTests)
endif()

# ----------------------------
# Benchmarks
# ----------------------------

if(JSONPARSER_BUILD_BENCHMARKS)
	include(FetchContent)
	FetchContent_Declare(
			googlebenchmark
			URL https://github.com/google/benchmark/archive/refs/tags/v1.9.5.zip
	)

	FetchContent_MakeAvailable(googlebenchmark)

	add_executable(
			JSONParserBenchmarks
			tests/benchmarks/MainBenchmarks.cpp
	)

	target_link_libraries(
			JSONParserBenchmarks
			PRIVATE
			JSONParserLib
			benchmark::benchmark
	)
endif()

# ----------------------------
# Defines
# ----------------------------

target_compile_definitions(
		JSONParserLib
		PRIVATE
		_CRT_SECURE_NO_WARNINGS
)


if(PRODUCTION_BUILD)

	target_compile_definitions(
			JSONParserLib
			PRIVATE
			PRODUCTION_BUILD=1
			DEVELOPMENT_BUILD=0
	)

else()

	target_compile_definitions(
			JSONParserLib
			PRIVATE
			PRODUCTION_BUILD=0
			DEVELOPMENT_BUILD=1
	)

endif()



# ----------------------------
# Compiler warnings
# ----------------------------

if(MSVC)

	target_compile_options(
			JSONParserLib
			PRIVATE
			/W4
	)

else()

	target_compile_options(
			JSONParserLib
			PRIVATE
			-Wall
			-Wextra
			-Wpedantic
	)

endif()



# ----------------------------
# Optimizations
# ----------------------------

if(PRODUCTION_BUILD)

	include(CheckIPOSupported)

	check_ipo_supported(
			RESULT ipo_supported
	)

	if(ipo_supported)
		set_target_properties(
				JSONParserLib
				PROPERTIES
				INTERPROCEDURAL_OPTIMIZATION TRUE
		)
	endif()

endif()