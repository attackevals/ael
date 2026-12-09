add_executable(shellcode-runner "main.cpp")
target_link_libraries(shellcode-runner PRIVATE loadershellcode phnt::headers)

target_compile_definitions(
    shellcode-runner
    PRIVATE SHELLCODE_PATH="$<TARGET_PROPERTY:loadershellcode,SOURCES>"
    PRIVATE PAYLOAD_PATH="${CMAKE_SOURCE_DIR}/loader/autoit_script/messagebox32.exe"
)

add_dependencies(shellcode-runner loadershellcode)