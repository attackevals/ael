if(SHELLCODE_BUILD_LOADER)
    add_subdirectory("loader")
endif()

if(SHELLCODE_BUILD_GATEKEEPER)
    add_subdirectory("gatekeeper")
endif()