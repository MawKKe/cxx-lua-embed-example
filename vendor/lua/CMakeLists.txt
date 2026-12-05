# Copyright 2026 Markus Holmström (MawKKe)
# SPDX-License-Identifier: Apache-2.0
# Licensed under the Apache License, Version 2.0; see ../../LICENSE.

# The Lua source archive release (referenced by LUA_ARCHIVE below) is
# published by Lua.org. See https://www.lua.org/license.html.
#
# The archive was embedded/vendored into this repository purely for
# convenience - this repository claims now ownership of the Lua source
# code or related release artifacts.


# Custom CMake target definition for liblua.a
#
# Based on the Lua 5.5.1 src/Makefile build definitions, but adapted for CMake.
#
# Usage:
#    add_subdirectory(<path/to/this/directory>)
#    add_executable(foo main.c)
#    target_link_libraries(foo PRIVATE lua)
#


set(LUA_ARCHIVE "lua-5.5.1.tar.gz")
set(LUA_EXTRACT_SENTINEL "${CMAKE_CURRENT_BINARY_DIR}/sentinel.txt")

add_custom_command(
    # This command extracts the Lua sources into the build directory.
    # Uses a sentinel to track whether the files have already been extracted.
	OUTPUT
        "${LUA_EXTRACT_SENTINEL}"
	COMMAND
        tar -xzf "${CMAKE_CURRENT_SOURCE_DIR}/${LUA_ARCHIVE}" --strip-components=1
	COMMAND
        "${CMAKE_COMMAND}" -E touch "${LUA_EXTRACT_SENTINEL}"
	DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/${LUA_ARCHIVE}"
	WORKING_DIRECTORY
        "${CMAKE_CURRENT_BINARY_DIR}"
	COMMENT
        "Extracting ${LUA_ARCHIVE}"
	VERBATIM
)

add_custom_target(extract_lua
    DEPENDS
        "${LUA_EXTRACT_SENTINEL}"
)

set(LUA_SOURCES
    # NOTE: these files refer to the extracted sources within the build directory.
    #
    # They do not exist yet, but will be "generated" by the extract_lua target
    # automatically when someone attempts to build the lua target (defined below).
	src/lapi.c
	src/lauxlib.c
	src/lbaselib.c
	src/lcode.c
	src/lcorolib.c
	src/lctype.c
	src/ldblib.c
	src/ldebug.c
	src/ldo.c
	src/ldump.c
	src/lfunc.c
	src/lgc.c
	src/linit.c
	src/liolib.c
	src/llex.c
	src/lmathlib.c
	src/lmem.c
	src/loadlib.c
	src/lobject.c
	src/lopcodes.c
	src/loslib.c
	src/lparser.c
	src/lstate.c
	src/lstring.c
	src/lstrlib.c
	src/ltable.c
	src/ltablib.c
	src/ltm.c
	src/lundump.c
	src/lutf8lib.c
	src/lvm.c
	src/lzio.c
)

set_source_files_properties(${LUA_SOURCES}
    PROPERTIES
        GENERATED TRUE
)

add_library(lua STATIC ${LUA_SOURCES})

add_dependencies(lua extract_lua)

target_include_directories(lua
    PUBLIC
        "${CMAKE_CURRENT_BINARY_DIR}/src"
)

target_compile_features(lua
    PRIVATE
        c_std_99
)

target_compile_options(lua
    PRIVATE
        -Wall
        -Wextra
)

if(APPLE)
	target_compile_definitions(lua PRIVATE LUA_USE_MACOSX)
elseif(UNIX)
	target_compile_definitions(lua PRIVATE LUA_USE_LINUX)
	target_link_libraries(lua PUBLIC ${CMAKE_DL_LIBS} m)
endif()
