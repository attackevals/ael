###############################################################################
# AutoIt Loader Shellcode
###############################################################################

# Defines process hollowing shellcode used in the AutoIt Loader script
add_pic(
    loadershellcode
    entry.cpp
    loadershellcode.hpp
    ""
	rc4.cpp
    util.cpp
)

target_include_directories(
    loadershellcode-pe
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
        "$<INSTALL_INTERFACE:include>"
)

if(SHELLCODE_LOCAL_DEBUG)
	add_custom_command(
		OUTPUT
			"$<CONFIG>/payload.hpp"
		COMMAND
			bin2h 
            -t "${CMAKE_CURRENT_SOURCE_DIR}/payload.hpp.in" 
            -o "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/payload.hpp"
            -i "${PROJECT_SOURCE_DIR}/tests/messagebox32.exe" "PAYLOAD"
        COMMENT
            "Generating messagebox32 header for testing ${CMAKE_SOURCE_DIR}/loader/shellcode/payload.hpp.in ${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/payload.hpp"
	)

	add_library(payload-header INTERFACE)
	target_sources(
		payload-header
		PRIVATE
			"$<CONFIG>/payload.hpp"
	)

	target_include_directories(payload-header INTERFACE "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>")
	target_link_libraries(loadershellcode-pe PRIVATE payload-header)
	target_compile_definitions(loadershellcode-pe PRIVATE "LOADER_DEBUG")
	target_link_options(loadershellcode-pe PRIVATE "/SECTION:.text,EWR")
endif()

###############################################################################
# Unit test source files
###############################################################################
if(SHELLCODE_BUILD_TESTS)
	target_sources(
		loader-shellcode-test
		PRIVATE
		"rc4.cpp"
    	"rc4_test.cpp"
		"util.cpp"
		"util_test.cpp"
	)

	target_include_directories(
		loader-shellcode-test
		PUBLIC 
		"${CMAKE_SOURCE_DIR}/loader/autoit_script/shellcode"
	)
endif()

install(
    TARGETS
        loadershellcode-pe
    EXPORT
        shellcode-targets
    RUNTIME
        DESTINATION "$<CONFIG>"
    LIBRARY
        DESTINATION "$<CONFIG>"
    ARCHIVE
        DESTINATION "$<CONFIG>"
    FILE_SET
        loadershellcode_header
    DESTINATION
        "include"
)

install(
    FILES
        "$<TARGET_FILE_DIR:loadershellcode-pe>/loadershellcode.bin"
    DESTINATION
        "$<CONFIG>"
)

# PDB and other optional files
install(
    FILES
        "$<TARGET_PDB_FILE:loadershellcode-pe>"
    DESTINATION
        "$<CONFIG>"
    OPTIONAL
)
