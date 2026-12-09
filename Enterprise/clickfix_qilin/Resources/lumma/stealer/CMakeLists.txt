cmake_minimum_required (VERSION 3.26)

project(
    stealer
    LANGUAGES
        C CXX
    DESCRIPTION
        "WOW64 components for the Lumma stealer"
    VERSION
        0.0.1
)

include(FetchContent)
include(CMakePackageConfigHelpers)

find_package(shellcode CONFIG REQUIRED)

option(STEALER_BUILD_GATEKEEPER "Build the Lumma Heaven's Gate library" ON)
option(STEALER_BUILD_TESTS      "Build the Lumma stealer tests" ON)

if(STEALER_BUILD_TESTS)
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

add_subdirectory("src")

install(
    EXPORT
        stealer-targets
    FILE
        StealerTargets.cmake
    NAMESPACE
        stealer::
    DESTINATION
        "cmake"
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/stealer-config.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/stealer-config.cmake"
    INSTALL_DESTINATION
        "cmake"
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/StealerConfigVersion.cmake"
    VERSION
        "${PROJECT_VERSION}"
    COMPATIBILITY
        SameMajorVersion
)

install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/stealer-config.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/StealerConfigVersion.cmake"
    DESTINATION
        "cmake"
)