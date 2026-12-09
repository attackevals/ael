###############################################################################
# Loader shellcode test executable
###############################################################################
if(SHELLCODE_BUILD_LOADER)
    add_executable(loader-shellcode-test)

    target_link_libraries(
        loader-shellcode-test
        GTest::gtest_main
    )

    # Run unit tests
    gtest_discover_tests(loader-shellcode-test)
endif()