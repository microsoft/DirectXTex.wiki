# DirectXTex Wiki Source Test
#
# Copyright (c) Microsoft Corporation. All rights reserved.
# Licensed under the MIT License.
#
# http://go.microsoft.com/fwlink/?LinkId=248926

cmake_minimum_required (VERSION 3.11)

project (wikitest LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/CMake")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/CMake")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/CMake")

option(BUILD_OPENEXR "Build EXR helper header" ON)

if(BUILD_OPENEXR)
    # vcpkg install openexr
    include(D:/Projects/vcpkg/scripts/buildsystems/vcpkg.cmake)
endif()

if(MSVC)
    # Use max Warning Level 
    string(REPLACE "/W3 " "/Wall " CMAKE_CXX_FLAGS ${CMAKE_CXX_FLAGS})
    string(REPLACE "/W3 " "/Wall " CMAKE_CXX_FLAGS_DEBUG ${CMAKE_CXX_FLAGS_DEBUG})
    string(REPLACE "/W3 " "/Wall " CMAKE_CXX_FLAGS_RELEASE ${CMAKE_CXX_FLAGS_RELEASE})
endif()

add_executable(bmpdump ../bmpdump.cpp)
add_executable(ddsdump ../ddsdump.cpp)
add_executable(hdrdump ../hdrdump.cpp)
add_executable(tgadump ../tgadump.cpp)

if(BUILD_OPENEXR)
    add_library(directxtexexr ../DirectXTexEXR.cpp ../DirectXTexEXR.h)
endif()

target_include_directories(ddsdump PUBLIC ../../DirectXTex)
if(BUILD_OPENEXR)
    target_include_directories(directxtexexr PUBLIC ../../DirectXTex)

  find_package(OpenEXR REQUIRED)
  target_include_directories(directxtexexr PRIVATE ${OPENEXR_INCLUDE_DIRS}/OpenEXR)
endif()

if(MSVC)
    if (${CMAKE_SIZEOF_VOID_P} EQUAL "4")
        target_compile_options(bmpdump PRIVATE /arch:SSE2)
        target_compile_options(ddsdump PRIVATE /arch:SSE2)
        target_compile_options(hdrdump PRIVATE /arch:SSE2)
        target_compile_options(tgadump PRIVATE /arch:SSE2)
        if(BUILD_OPENEXR)
            target_compile_options(directxtexexr PRIVATE /arch:SSE2)
        endif()
    endif()
endif()

if ( CMAKE_CXX_COMPILER_ID MATCHES "Clang" )
    set(WarningsEXE "-Wpedantic" "-Wextra" "-Wno-c++98-compat" "-Wno-c++98-compat-pedantic" "-Wno-gnu-anonymous-struct" "-Wno-language-extension-token" "-Wno-missing-prototypes" "-Wno-missing-variable-declarations" "-Wno-nested-anon-types")
    target_compile_options(bmpdump PRIVATE ${WarningsEXE})
    target_compile_options(ddsdump PRIVATE ${WarningsEXE})
    target_compile_options(hdrdump PRIVATE ${WarningsEXE})
    target_compile_options(tgadump PRIVATE ${WarningsEXE})

    if(BUILD_OPENEXR)
        set(WarningsLib "-Wpedantic" "-Wextra" "-Wno-c++98-compat" "-Wno-c++98-compat-pedantic")
        target_compile_options(directxtexexr PRIVATE ${WarningsLib})
    endif()
endif()
if ( CMAKE_CXX_COMPILER_ID MATCHES "MSVC" )
    target_compile_options(bmpdump PRIVATE /permissive- /Zc:__cplusplus)
    target_compile_options(ddsdump PRIVATE /permissive- /Zc:__cplusplus)
    target_compile_options(hdrdump PRIVATE /permissive- /Zc:__cplusplus)
    target_compile_options(tgadump PRIVATE /permissive- /Zc:__cplusplus)
    if(BUILD_OPENEXR)
        target_compile_options(directxtexexr PRIVATE /permissive- /Zc:__cplusplus)
    endif()

    if (CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 19.26)
        target_compile_options(bmpdump PRIVATE /Zc:preprocessor /wd5105)
        target_compile_options(ddsdump PRIVATE /Zc:preprocessor /wd5105)
        target_compile_options(hdrdump PRIVATE /Zc:preprocessor /wd5105)
        target_compile_options(tgadump PRIVATE /Zc:preprocessor /wd5105)
        if(BUILD_OPENEXR)
            target_compile_options(directxtexexr PRIVATE /Zc:preprocessor /wd5105)
        endif()
    endif()

    set(WarningsEXE "/wd4061" "/wd4365" "/wd4514" "/wd4571" "/wd4625" "/wd4626" "/wd4668" "/wd4710" "/wd4820" "/wd5026" "/wd5027" "/wd5031" "/wd5032" "/wd5039" "/wd5045")
    target_compile_options(bmpdump PRIVATE ${WarningsEXE})
    target_compile_options(ddsdump PRIVATE ${WarningsEXE})
    target_compile_options(hdrdump PRIVATE ${WarningsEXE})
    target_compile_options(tgadump PRIVATE ${WarningsEXE})

    if(BUILD_OPENEXR)
        target_compile_options(directxtexexr PRIVATE ${WarningsEXE})
    endif()
endif()

if(WIN32)
    target_compile_definitions(bmpdump PRIVATE _UNICODE UNICODE _WIN32_WINNT=0x0601)
    target_compile_definitions(ddsdump PRIVATE _UNICODE UNICODE _WIN32_WINNT=0x0601)
    target_compile_definitions(hdrdump PRIVATE _UNICODE UNICODE _WIN32_WINNT=0x0601)
    target_compile_definitions(tgadump PRIVATE _UNICODE UNICODE _WIN32_WINNT=0x0601)
    if(BUILD_OPENEXR)
        target_compile_definitions(directxtexexr PRIVATE _UNICODE UNICODE _WIN32_WINNT=0x0601)
    endif()
endif()
