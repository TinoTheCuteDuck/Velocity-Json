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


# ----------------------------
# Sources
# ----------------------------

file(GLOB_RECURSE PROJECT_SOURCES
		CONFIGURE_DEPENDS
		"${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)


add_executable(
		JSONParser
		${PROJECT_SOURCES}
		src/JsonTypes.hpp
		src/JsonTypes.hpp
)

# ----------------------------
# Defines
# ----------------------------

target_compile_definitions(
		JSONParser
		PRIVATE
		_CRT_SECURE_NO_WARNINGS
)


if(PRODUCTION_BUILD)

	target_compile_definitions(
			JSONParser
			PRIVATE
			PRODUCTION_BUILD=1
			DEVELOPMENT_BUILD=0
	)

else()

	target_compile_definitions(
			JSONParser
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
			JSONParser
			PRIVATE
			/W4
	)

else()

	target_compile_options(
			JSONParser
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
				JSONParser
				PROPERTIES
				INTERPROCEDURAL_OPTIMIZATION TRUE
		)
	endif()

endif()



# ----------------------------
# Windows executable
# ----------------------------

if(WIN32)

	set_target_properties(
			JSONParser
			PROPERTIES
			WIN32_EXECUTABLE TRUE
	)

endif()