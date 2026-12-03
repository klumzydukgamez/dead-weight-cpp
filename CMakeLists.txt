# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

cmake_minimum_required(VERSION 3.25)
project(dead-weight)

set(DW_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/source")

set(CMAKE_CXX_STANDARD          23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)
set(CMAKE_C_STANDARD          23)
set(CMAKE_C_STANDARD_REQUIRED 23)
set(CMAKE_C_EXTENSIONS        OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_INSTALL_PREFIX "${CMAKE_CURRENT_SOURCE_DIR}/build_out" CACHE PATH "" FORCE)

file(
	GLOB_RECURSE DW_SOURCES CONFIGURE_DEPENDS
	"${DW_SOURCE}/*.cpp"
	"${DW_SOURCE}/*.c"
)

add_executable(dw)

set_target_properties(
	dw PROPERTIES
	OUTPUT_NAME "dead-weight"
)

target_sources(
	dw PRIVATE
	${DW_SOURCES}
)

target_include_directories(
	dw PRIVATE
	"${DW_CONFIG_SOURCE_DIR}"
)

target_compile_options(
	dw PRIVATE

	"-Wno-c++26-extensions"
	"-Wno-c23-extensions"
	"-Wno-c99-designator"

	"--target=wasm32-unknown-emscripten"
	"--sysroot=$ENV{EMSDK}/upstream/emscripten/cache/sysroot"

	"-fsanitize=null"

	"-sUSE_SDL=3"
)

target_link_options(
	dw PRIVATE

	"-fsanitize=null"

	"-sUSE_SDL=3"
	"-sMAX_WEBGL_VERSION=2"
	"-sMIN_WEBGL_VERSION=2"

	"-sALLOW_MEMORY_GROWTH=1"
	"-sEXIT_RUNTIME=1"
)

target_compile_definitions(
	dw PRIVATE

	_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH
)

install(
	FILES
		"${DW_SOURCE}/index.html"
		"$<TARGET_FILE_DIR:dw>/$<TARGET_FILE_BASE_NAME:dw>.js"
		"$<TARGET_FILE_DIR:dw>/$<TARGET_FILE_BASE_NAME:dw>.wasm"
	DESTINATION
		"."
)
