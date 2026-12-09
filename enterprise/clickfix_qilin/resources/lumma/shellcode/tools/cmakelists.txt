# Defines process hollowing shellcode used in the AutoIt Loader script
add_executable(
    loader-script-packager
    "packager.cpp"
    "${CMAKE_SOURCE_DIR}/src/loader/rc4.cpp"
)

target_include_directories(
    loader-script-packager
    PRIVATE 
    "${CMAKE_SOURCE_DIR}/src/loader"
)

add_executable(bin2h "bin2h.cpp")

# Installation Bundle
install(
    TARGETS
        loader-script-packager
    EXPORT
        shellcode-targets
    DESTINATION
        "$<CONFIG>"
)

# PDB and other optional files
install(
    FILES
        "$<TARGET_PDB_FILE:loader-script-packager>"
    DESTINATION
        "$<CONFIG>"
    OPTIONAL
)
