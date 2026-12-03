cmake_minimum_required(VERSION 4.5.1)

project(
		VelocityJson
		VERSION 0.1
		LANGUAGES CXX
)


# ----------------------------
# C++ configuration
# ----------------------------


set(CMAKE_CXX_STANDARD 26)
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
		VELOCITY_JSON_BUILD_TESTS
		"Build VelocityJsonTests"
		OFF
)

option(
		VELOCITY_JSON_BUILD_BENCHMARKS
		"Build VelocityJsonBenchmarks"
		ON
)


# ----------------------------
# Sources
# ----------------------------


file(GLOB_RECURSE PROJECT_SOURCES
		CONFIGURE_DEPENDS
		"${CMAKE_CURRENT_SOURCE_DIR}/src/json/*.cpp"
)

add_library(
		VelocityJson
		STATIC
		${PROJECT_SOURCES}
)

add_library(
		json ALIAS VelocityJson
)

target_include_directories(
		VelocityJson
		PUBLIC
		"${CMAKE_CURRENT_SOURCE_DIR}/src"
)


# ----------------------------
# Tests
# ----------------------------


if(VELOCITY_JSON_BUILD_TESTS)

	add_executable(
			VelocityJsonManualTests
			tests/main/main.cpp
	)

	target_link_libraries(
			VelocityJsonManualTests
			PRIVATE
			VelocityJson
	)

	include(FetchContent)
	FetchContent_Declare(
			googletest
			URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
	)

	FetchContent_MakeAvailable(googletest)

	add_executable(
			VelocityJsonTests
			tests/unit/mainTests.cpp
	)

	target_link_libraries(
			VelocityJsonTests
			PRIVATE
			VelocityJson
			GTest::gtest_main
	)

	include(CTest)
	enable_testing()

	include(GoogleTest)
	gtest_discover_tests(VelocityJsonTests)

endif()


# ----------------------------
# Benchmarks
# ----------------------------


if(VELOCITY_JSON_BUILD_BENCHMARKS)
	include(FetchContent)
	FetchContent_Declare(
			googlebenchmark
			URL https://github.com/google/benchmark/archive/refs/tags/v1.9.5.zip
	)

	set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
	set(BENCHMARK_ENABLE_GTEST_TESTS OFF CACHE BOOL "" FORCE)
	set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)

	FetchContent_MakeAvailable(googlebenchmark)

	add_executable(
			VelocityJsonBenchmarks
			tests/benchmarks/mainBenchmarks.cpp
	)

	target_link_libraries(
			VelocityJsonBenchmarks
			PRIVATE
			VelocityJson
			benchmark::benchmark_main
	)

endif()


# ----------------------------
# Defines
# ----------------------------


target_compile_definitions(
		VelocityJson
		PRIVATE
		_CRT_SECURE_NO_WARNINGS
)

if(PRODUCTION_BUILD)

	target_compile_definitions(
			VelocityJson
			PRIVATE
			PRODUCTION_BUILD=1
			DEVELOPMENT_BUILD=0
	)

else()

	target_compile_definitions(
			VelocityJson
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
			VelocityJson
			PRIVATE
			/W4
	)

else()

	target_compile_options(
			VelocityJson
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
			LANGUAGES CXX
	)

	if(ipo_supported)
		set_target_properties(
				VelocityJson
				PROPERTIES
				INTERPROCEDURAL_OPTIMIZATION TRUE
		)
	endif()

endif()