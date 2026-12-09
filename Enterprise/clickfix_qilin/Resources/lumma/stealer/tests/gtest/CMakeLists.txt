###############################################################################
# Stealer test executable
###############################################################################
add_executable(stealer-test)

if (MSVC)
    target_compile_options(
        stealer-test
        PUBLIC
        "$<$<CONFIG:DEBUG>:/Ob2>"
    )
endif()

target_link_libraries(
    stealer-test
    PRIVATE
    GTest::gtest_main
)

# To avoid linker issues when compiling in debug mode
target_link_options(
    stealer-test
    PRIVATE
    "/force:multiple"
)

target_compile_definitions(
    stealer-test
    PRIVATE
    STEALER_LOG_FILE="C:\\\\users\\\\public\\\\limusaurus_test_log.log"
    ENCRYPTED_LOGGING=1 # set to 0 to disable, set to non-0 to enable
    SERVER="10.100.0.70"
    PORT=8888
    HTTPS_ENABLED=0
    ZIP_ENABLE_INFLATE=1
    MINIZ_TESTING_ONLY
)

# Run unit tests
gtest_discover_tests(stealer-test)