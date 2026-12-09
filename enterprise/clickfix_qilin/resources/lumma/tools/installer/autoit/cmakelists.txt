set(LOADER_AU3_PATH "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/loader.au3")
set(LOADER_A3X_PATH "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/L.a3x")

# Clean previously generated files, embed shellcode and PE payload in AutoIt script
add_custom_command(
    OUTPUT
        "${LOADER_A3X_PATH}"
    DEPENDS
        loadershellcode
        loader-script-packager
    WORKING_DIRECTORY 
        "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>"
    COMMAND
        loader-script-packager "${LOADER_AU3_PATH}" "${CMAKE_CURRENT_SOURCE_DIR}/loader.au3.in" "${CMAKE_CURRENT_SOURCE_DIR}/messagebox32.exe" "$<TARGET_FILE_DIR:loadershellcode-pe>/loadershellcode.bin" 
    COMMAND
        Aut2Exe /in loader.au3 /out L.a3x /console /comp 2 /pack
    COMMAND
        ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:AutoIt>" "${CMAKE_CURRENT_BINARY_DIR}"
    COMMENT
        "Compiling AutoIt script ${LOADER_AU3_PATH} -> ${LOADER_A3X_PATH}"
)

# Build AutoIT Loader Script (64-bit)
add_custom_target(
    loader-script
    DEPENDS
        "${LOADER_A3X_PATH}"
)

set_target_properties(
    loader-script
    PROPERTIES
		OUTPUT_PATH "${LOADER_A3X_PATH}"
)

install(
    FILES
		"${LOADER_AU3_PATH}"
		"${LOADER_A3X_PATH}"
    DESTINATION $<CONFIG>
)
