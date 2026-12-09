###############################################################################
# LUMMA
###############################################################################
if(STEALER_BUILD_GATEKEEPER)
    add_subdirectory("gatekeeper")
endif()

add_executable(
    stealer

    "main.cpp"
    "functions.cpp"
    "logger.cpp"
    "pi_aes_ctr.cpp"
    "pi_base64.cpp"
    "util.cpp"
    "sandbox.cpp"
    "comms.cpp"
    "config.cpp"
    "cleanup.cpp"
    "stealer.cpp"
    "xor.cpp"
    "zip/zip.cpp"
)

target_link_libraries(
    stealer
    PRIVATE
        shellcode::gatekeeper
)

if("$ENV{COMPILE_FOR_PROTECTIONS}" STREQUAL "1")
    message(STATUS "Lumma: compiling for PROTECTIONS")
    set_target_properties(stealer PROPERTIES OUTPUT_NAME "limusaurus_evolved")
    target_compile_definitions(
        stealer
        PRIVATE
        STEALER_LOG_FILE="\\\\??\\\\C:\\\\users\\\\public\\\\limuevolved.log"
        SERVER="nedrysprogrammerguide.com"
        PORT=443
        HTTPS_ENABLED=1
        ENCRYPTED_LOGGING=1 # set to 0 to disable, set to non-0 to enable
        COMPILE_FOR_PROTECTIONS
    )
else()
    message(STATUS "Lumma: compiling for DETECTIONS")
    set_target_properties(stealer PROPERTIES OUTPUT_NAME "limusaurus")
    target_compile_definitions(
        stealer
        PRIVATE
        STEALER_LOG_FILE="\\\\??\\\\C:\\\\users\\\\public\\\\limusaurus.log"
        SERVER="dennishastheembryos.com"
        PORT=443
        HTTPS_ENABLED=1
        ENCRYPTED_LOGGING=1 # set to 0 to disable, set to non-0 to enable
    )
endif()

###############################################################################
# Unit test source files
###############################################################################
if(STEALER_BUILD_TESTS)
    target_sources(
        stealer-test
        PRIVATE
        "functions.cpp"
        "logger.cpp"
        "logger_test.cpp"
        "pi_aes_ctr.cpp"
        "pi_aes_ctr_test.cpp"
        "pi_base64.cpp"
        "pi_base64_test.cpp"
        "util.cpp"
        "util_test.cpp"
        "stealer.cpp"
        "stealer_test.cpp"
        "sandbox.cpp"
        "sandbox_test.cpp"
        "comms.cpp"
        "cleanup.cpp"
        "cleanup_test.cpp"
        "config.cpp"
        "config_test.cpp"
        "xor.cpp"
        "xor_test.cpp"
        "zip/zip.cpp"
    )
endif()

# Installation Bundle
install(
    TARGETS
        stealer
    EXPORT
        stealer-targets
    DESTINATION
        "$<CONFIG>"
)

# PDB and other optional files
install(
    FILES
        "$<TARGET_PDB_FILE:stealer>"
    DESTINATION
        "$<CONFIG>"
    OPTIONAL
)