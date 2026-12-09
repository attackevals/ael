include(FetchContent)
set(phnt_TAG "v1.4-ed73b907")
message(STATUS "Fetching phnt (${phnt_TAG})...")
FetchContent_Declare(phnt
    URL "https://github.com/mrexodia/phnt-single-header/releases/download/${phnt_TAG}/phnt.zip"
    URL_HASH "SHA256=a41def8d91204dc8c1d322a9d20b5fa107f99138ed0ad8bf52d6353137000dd5"
)
FetchContent_MakeAvailable(phnt)

set(CMAKE_CXX_FLAGS "")
set(CMAKE_CXX_FLAGS_DEBUG "")
set(CMAKE_CXX_FLAGS_RELEASE "")
set(CMAKE_CXX_FLAGS_MINSIZEREL "")
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "")
set(CMAKE_CXX_STANDARD_LIBRARIES "")
set(CMAKE_C_FLAGS "")
set(CMAKE_C_FLAGS_DEBUG "")
set(CMAKE_C_FLAGS_RELEASE "")
set(CMAKE_C_FLAGS_MINSIZEREL "")
set(CMAKE_C_FLAGS_RELWITHDEBINFO "")
set(CMAKE_C_STANDARD_LIBRARIES "")
set(CMAKE_EXE_LINKER_FLAGS "")
set(CMAKE_EXE_LINKER_FLAGS_DEBUG "")
set(CMAKE_EXE_LINKER_FLAGS_RELEASE "")
set(CMAKE_EXE_LINKER_FLAGS_MINSIZEREL "")
set(CMAKE_EXE_LINKER_FLAGS_RELWITHDEBINFO "")
set(CMAKE_MSVC_RUNTIME_LIBRARY "")
set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "")

set(GENERATED_SEED "${CMAKE_CURRENT_BINARY_DIR}/include/gatekeeper/seed.hpp")
string(RANDOM LENGTH 8 ALPHABET "0123456789abcdef" GK_PRNG_SEED)
message(STATUS "[Gatekeeper] - PRNG seed 0x${GK_PRNG_SEED}")

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/seed.hpp.in"
    "${GENERATED_SEED}"
    @ONLY
)

add_executable(ssn)

target_include_directories(
    ssn PRIVATE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>
)

target_link_libraries(ssn PRIVATE phnt::headers)

add_library(ssn-asm OBJECT "ssn.asm")

target_sources(
    ssn
    PRIVATE
        "$<TARGET_OBJECTS:ssn-asm>"
        "entry.cpp"
)

target_compile_options(
    ssn PRIVATE
        "/GS-"
        "/Zl"
        "/Oi"
        "$<$<CONFIG:Debug>:/Od>"
        "$<$<CONFIG:Debug,RelWithDebInfo>:/Zi>"
        "$<$<CONFIG:Release>:/O1>"
)

target_link_options(
    ssn PRIVATE
        "/nodefaultlib"
        "/entry:entry"
        "/order:@${CMAKE_CURRENT_SOURCE_DIR}/order.txt"
        "$<$<CONFIG:Debug>:/debug>"
        "$<$<CONFIG:Release>:/emitpogophaseinfo>"
)

set(SSN_BIN "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/ssn.bin")
add_custom_command(
    TARGET ssn POST_BUILD
    COMMAND
        al::dump "$<TARGET_FILE:ssn>"
    COMMENT
        "[Gatekeeper] - Extracting ssn table PIC: ${SSN_BIN}"
    VERBATIM
)

add_executable(syscall "syscall.asm")
set_target_properties(syscall PROPERTIES LINKER_LANGUAGE CXX)
target_link_options(syscall PRIVATE "/entry:direct_syscall")

set(SYSCALL_BIN "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/syscall.bin")
add_custom_command(
    TARGET syscall POST_BUILD
    COMMAND
        al::dump "$<TARGET_FILE:syscall>"
    COMMENT
        "[Gatekeeper] - Extracting direct syscall PIC: ${SYSCALL_BIN}"
    VERBATIM
)

set(TEMPLATE "${CMAKE_CURRENT_SOURCE_DIR}/pic.hpp.in")
set(GENERATED_PIC "${CMAKE_CURRENT_BINARY_DIR}/include/gatekeeper/pic.$<$<CONFIG:Debug>:Debug.>hpp")
add_custom_command(
    OUTPUT
        "${GENERATED_PIC}"
    COMMAND
        bin2h 
        -t "${TEMPLATE}"
        -o "${GENERATED_PIC}"
        -i "${SSN_BIN}" "SSN"
        -i "${SYSCALL_BIN}" "SYSCALL"
    DEPENDS
        ssn
        syscall
        "${TEMPLATE}"
    COMMENT
        "[Gatekeeper] - Generating gatekeeper PIC header: ${GENERATED_PIC}"
    VERBATIM
)

add_library(gatekeeper INTERFACE)
add_custom_target(gatekeeper-src ALL DEPENDS "${GENERATED_PIC}")
add_dependencies(gatekeeper gatekeeper-src)

target_sources(
    gatekeeper
    INTERFACE
        FILE_SET gatekeeper_headers TYPE HEADERS
        BASE_DIRS
            "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
            "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>"
        FILES
            "${PROJECT_SOURCE_DIR}/include/gatekeeper/gatekeeper.hpp"
            "${PROJECT_SOURCE_DIR}/include/gatekeeper/hash.hpp"
            "${PROJECT_SOURCE_DIR}/include/gatekeeper/ssn.hpp"
            "${PROJECT_SOURCE_DIR}/include/gatekeeper/translate.hpp"
            "${PROJECT_SOURCE_DIR}/include/gatekeeper/syscall.hpp"
            "${GENERATED_SEED}"
            "${GENERATED_PIC}"
)

target_include_directories(
    gatekeeper
    INTERFACE
        $<INSTALL_INTERFACE:include>
)

install(
    TARGETS
        ssn
        syscall
        gatekeeper
    EXPORT
        shellcode-targets
    RUNTIME
        DESTINATION "$<CONFIG>"
    LIBRARY
        DESTINATION "$<CONFIG>"
    ARCHIVE
        DESTINATION "$<CONFIG>"
    FILE_SET
        gatekeeper_headers
    DESTINATION
        "include"
)

install(
    FILES
        "${SSN_BIN}"
        "${SYSCALL_BIN}"
    DESTINATION
        "$<CONFIG>"
)

install(
    FILES
        "${GENERATED_PIC}"
        "${phnt_SOURCE_DIR}/phnt.h"
    DESTINATION
        "include/gatekeeper"
)

# PDB and other optional files
install(
    FILES
        "$<TARGET_PDB_FILE:ssn>"
        "$<TARGET_PDB_FILE:syscall>"
    DESTINATION
        "$<CONFIG>"
    OPTIONAL
)