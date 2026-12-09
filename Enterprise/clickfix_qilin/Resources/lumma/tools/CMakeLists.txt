if(LIMU_BUILD_INSTALLER)
    # Make sure AutoIt and makensis are available during installer builds.
    include(HostTools)
    add_subdirectory("installer")
endif()
