target_sources(
    stealer-test
    PRIVATE
        "syscall_test.cpp"
)

target_link_libraries(
    stealer-test
    PRIVATE
        shellcode::gatekeeper
)
