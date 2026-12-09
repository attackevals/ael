###############################################################################
# LUMMA INFOSTEALER
###############################################################################
cmake_minimum_required (VERSION 3.26)

project(
    lumma
    LANGUAGES
        NONE
    DESCRIPTION
        "Lumma Infostealer super-build which orchestrates x64 and x86 component builds"
)

include(ExternalProject)

option(LIMU_BUILD_SHELLCODE      "Build the Lumma shellcode components"               ON)
option(LIMU_BUILD_STEALER        "Build the Lumma stealer components"                 ON)
option(LIMU_BUILD_INSTALLER      "Build the Lumma installer"                          ON)
option(LIMU_BUILD_INSTALLER_STUB "Build the Lumma installer with the messagebox stub" OFF)
option(SHELLCODE_BUILD_TESTS     "Build the Lumma shellcode tests"                    ON)
option(STEALER_BUILD_TESTS       "Build the Lumma stealer tests"                      ON)

if(LIMU_BUILD_SHELLCODE)
    ExternalProject_Add(
        shellcode
        SOURCE_DIR  "${CMAKE_SOURCE_DIR}/shellcode"
        BINARY_DIR  "${CMAKE_BINARY_DIR}/shellcode"
        INSTALL_DIR "${CMAKE_INSTALL_PREFIX}"

        CMAKE_GENERATOR "Ninja Multi-Config"

        CMAKE_CACHE_ARGS
            "-DCMAKE_C_COMPILER:FILEPATH=cl.exe"
            "-DCMAKE_CXX_COMPILER:FILEPATH=cl.exe"
            "-DCMAKE_C_STANDARD:STRING=23"
            "-DCMAKE_CXX_STANDARD:STRING=26"
            "-DSHELLCODE_BUILD_TESTS:BOOL=${SHELLCODE_BUILD_TESTS}"
            "-DCMAKE_INSTALL_PREFIX:PATH=<INSTALL_DIR>"

        TEST_COMMAND ${CMAKE_CTEST_COMMAND} --test-dir <BINARY_DIR> -C $<CONFIG> --output-on-failure 
    )

    set(LOADER_PACKAGER "${CMAKE_INSTALL_PREFIX}/$<CONFIG>/loader-script-packager.exe")
    set(LOADER_SHELLCODE "${CMAKE_INSTALL_PREFIX}/$<CONFIG>/loadershellcode.bin")
endif()

if(LIMU_BUILD_STEALER)
    ExternalProject_Add(
        stealer
        DEPENDS
            shellcode
        SOURCE_DIR  "${CMAKE_SOURCE_DIR}/stealer"
        BINARY_DIR  "${CMAKE_BINARY_DIR}/stealer"
        INSTALL_DIR "${CMAKE_INSTALL_PREFIX}"

        CMAKE_GENERATOR          "Visual Studio 17 2022"
        CMAKE_GENERATOR_PLATFORM "Win32"
        CMAKE_GENERATOR_TOOLSET  "host=x64"

        CMAKE_CACHE_ARGS
            "-DCMAKE_C_STANDARD:STRING=23"
            "-DCMAKE_CXX_STANDARD:STRING=26"
            "-DNATIVE_STAGE_DIR:STRING=${NATIVE_STAGE_DIR}"
            "-DCMAKE_PREFIX_PATH:PATH=${CMAKE_INSTALL_PREFIX}"
            "-DSTEALER_BUILD_TESTS:BOOL=${STEALER_BUILD_TESTS}"
            "-DCMAKE_INSTALL_PREFIX:PATH=<INSTALL_DIR>"

        TEST_COMMAND ${CMAKE_CTEST_COMMAND} --test-dir <BINARY_DIR> -C $<CONFIG> --output-on-failure 
    )
    if("$ENV{COMPILE_FOR_PROTECTIONS}" STREQUAL "1")
        set(STEALER "${CMAKE_INSTALL_PREFIX}/$<CONFIG>/limusaurus_evolved.exe")
    else()
        set(STEALER "${CMAKE_INSTALL_PREFIX}/$<CONFIG>/limusaurus.exe")
    endif()
endif()

add_subdirectory("tools")
