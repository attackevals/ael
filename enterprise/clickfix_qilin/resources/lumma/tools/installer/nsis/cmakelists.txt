get_property(LOADER_A3X_PATH TARGET loader-script PROPERTY OUTPUT_PATH)

# Build NSIS Installer
add_custom_target(
    installer
    DEPENDS
        "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/PartyStopped.exe"
)

add_dependencies(installer loader-script)

install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/plane.pst"
        "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/truck.pst"
        "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/PartyStopped.exe"
    DESTINATION $<CONFIG>
)

# .pst files that represent chunks of the AutoIT loader script
install(
    DIRECTORY
        "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/autoitscriptchunks"
    DESTINATION $<CONFIG>
)