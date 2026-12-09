cmake_minimum_required (VERSION 3.26)

project(
    shellcode
    LANGUAGES
        C CXX ASM_MASM
    DESCRIPTION
        "x64 Shellcode components for Lumma"
    VERSION
        0.0.1
)

include(FetchContent)
include(CMakePackageConfigHelpers)

option(SHELLCODE_BUILD_LOADER     "Build the Lumma shellcode loader" ON)
option(SHELLCODE_BUILD_GATEKEEPER "Build the Lumma x64 gatekeeper shellcode" ON)
option(SHELLCODE_BUILD_TESTS      "Build the Lumma shellcode tests" ON)
option(SHELLCODE_BUILD_TOOLS      "Build the Lumma shellcode tools" ON)
option(SHELLCODE_LOCAL_DEBUG      "Build self-contained payloads for source-level debugging" OFF)

set(AL_TESTS OFF)
# For building and testing position-independent code
FetchContent_Declare(
    assemblyline
    GIT_REPOSITORY
        "git@github.com:attackevals/assemblyline.git"
    GIT_TAG
        "1e7e7bbcbf8a340250bd3aaf6f8f06a645fca495"
)
FetchContent_MakeAvailable(assemblyline)

if(SHELLCODE_BUILD_TESTS)
    # Set up Google Tests
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
    )

    # For Windows: Prevent overriding the parent project's compiler/linker
    # settings.
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    # WOW64 sub-build can't find pthread.h
    set(gtest_disable_pthreads ON CACHE BOOL "" FORCE)

    # So that GoogleTest does not get installed with this project
    option(INSTALL_GTEST "Enable installation of googletest." OFF)

    FetchContent_MakeAvailable(googletest)
    include(GoogleTest)

    enable_testing()
    add_subdirectory("tests")
endif()

if(SHELLCODE_BUILD_TOOLS)
    add_subdirectory("tools")
endif()

add_subdirectory("src")

install(
    EXPORT
        shellcode-targets
    FILE
        ShellcodeTargets.cmake
    NAMESPACE
        shellcode::
    DESTINATION
        "cmake"
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/shellcode-config.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/shellcode-config.cmake"
    INSTALL_DESTINATION
        "cmake"
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/ShellcodeConfigVersion.cmake"
    VERSION
        "${PROJECT_VERSION}"
    COMPATIBILITY
        SameMajorVersion
    ARCH_INDEPENDENT
)

install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/shellcode-config.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/ShellcodeConfigVersion.cmake"
    DESTINATION
        "cmake"
)