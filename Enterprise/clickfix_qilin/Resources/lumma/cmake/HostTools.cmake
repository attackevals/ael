include_guard(GLOBAL)

set(NSIS_VERSION "3.11" CACHE STRING "NSIS version")
set(NSIS_URL "https://sourceforge.net/projects/nsis/files/NSIS%203/${NSIS_VERSION}/nsis-${NSIS_VERSION}.zip/download" CACHE STRING "NSIS download URL")
set(NSIS_SHA256 "c7d27f780ddb6cffb4730138cd1591e841f4b7edb155856901cdf5f214394fa1" CACHE STRING "NSIS archive SHA256")

set(AUTOIT_VERSION "v3" CACHE STRING "AutoIt version")
set(AUTOIT_URL "https://www.autoitscript.com/files/autoit3/autoit-${AUTOIT_VERSION}.zip" CACHE STRING "AutoIt download URL")
set(AUTOIT_SHA256 "ceb666a993a9f62621c3a0d4ee602774b2e7f543de1f08ec0380632ee3f89beb" CACHE STRING "AutoIt archive SHA256")

set(_tools_external_dir "${PROJECT_SOURCE_DIR}/external")
set(_tools_download_dir "${_tools_external_dir}/downloads")

function(_tools_download_and_extract out_root tool_dir tool_name version url sha256 archive_name)
  set(_root "${_tools_external_dir}/${tool_dir}/${version}")
  set(_stamp "${_root}/.extracted")
  set(_archive "${_tools_download_dir}/${archive_name}")

  file(MAKE_DIRECTORY "${_tools_download_dir}")

  set(_need_download TRUE)
  if(EXISTS "${_archive}")
    if(NOT "${sha256}" STREQUAL "")
      file(SHA256 "${_archive}" _archive_sha256)
      if(_archive_sha256 STREQUAL "${sha256}")
        set(_need_download FALSE)
      else()
        file(REMOVE "${_archive}")
      endif()
    else()
      set(_need_download FALSE)
    endif()
  endif()

  if(_need_download)
    message(STATUS "Downloading ${tool_name} ${version}")
    file(DOWNLOAD "${url}" "${_archive}" STATUS _status SHOW_PROGRESS)
    list(GET _status 0 _status_code)
    list(GET _status 1 _status_text)
    if(NOT _status_code EQUAL 0)
      message(FATAL_ERROR "${tool_name} download failed (${_status_code}): ${_status_text}")
    endif()

    if(NOT "${sha256}" STREQUAL "")
      file(SHA256 "${_archive}" _archive_sha256)
      if(NOT _archive_sha256 STREQUAL "${sha256}")
        message(FATAL_ERROR "${tool_name} hash mismatch: expected ${sha256}, got ${_archive_sha256}")
      endif()
    endif()
  endif()

  if(NOT EXISTS "${_stamp}")
    message(STATUS "Extracting ${tool_name} ${version}")
    file(REMOVE_RECURSE "${_root}")
    file(MAKE_DIRECTORY "${_root}")
    file(ARCHIVE_EXTRACT INPUT "${_archive}" DESTINATION "${_root}")
    file(TOUCH "${_stamp}")
  endif()

  set(${out_root} "${_root}" PARENT_SCOPE)
endfunction()

find_program(_tools_makensis_system NAMES makensis makensis.exe)

if(_tools_makensis_system)
  set(MAKENSIS "${_tools_makensis_system}")
else()
  _tools_download_and_extract(_tools_nsis_root "nsis" "NSIS" "${NSIS_VERSION}" "${NSIS_URL}" "${NSIS_SHA256}" "nsis-${NSIS_VERSION}.zip")
  find_program(_tools_makensis_local
    NAMES makensis makensis.exe
    HINTS "${_tools_nsis_root}"
    PATH_SUFFIXES "nsis-${NSIS_VERSION}" "nsis-${NSIS_VERSION}/Bin" "Bin"
    NO_DEFAULT_PATH
    REQUIRED
  )
  set(MAKENSIS "${_tools_makensis_local}")
endif()

find_program(_tools_aut2exe_system NAMES Aut2Exe_x64 Aut2Exe_x64.exe Aut2exe_x64 Aut2exe_x64.exe Aut2Exe Aut2Exe.exe Aut2exe Aut2exe.exe)
find_program(_tools_autoit3_system NAMES AutoIt3_x64 AutoIt3_x64.exe AutoIt3 AutoIt3.exe)

if(_tools_aut2exe_system)
  set(AUT2EXE "${_tools_aut2exe_system}")
endif()

if(_tools_autoit3_system)
  set(AUTOIT3 "${_tools_autoit3_system}")
endif()

if(NOT AUT2EXE OR NOT AUTOIT3)
  _tools_download_and_extract(_tools_autoit_root "autoit" "AutoIt" "${AUTOIT_VERSION}" "${AUTOIT_URL}" "${AUTOIT_SHA256}" "autoit-${AUTOIT_VERSION}.zip")

  if(NOT AUT2EXE)
    find_program(_tools_aut2exe_local
      NAMES Aut2Exe_x64 Aut2Exe_x64.exe Aut2exe_x64 Aut2exe_x64.exe Aut2Exe Aut2Exe.exe Aut2exe Aut2exe.exe
      HINTS "${_tools_autoit_root}"
      PATH_SUFFIXES "install/Aut2Exe" "install"
      NO_DEFAULT_PATH
      REQUIRED
    )
    set(AUT2EXE "${_tools_aut2exe_local}")
  endif()

  if(NOT AUTOIT3)
    find_program(_tools_autoit3_local
      NAMES AutoIt3_x64 AutoIt3_x64.exe AutoIt3 AutoIt3.exe
      HINTS "${_tools_autoit_root}"
      PATH_SUFFIXES "install"
      NO_DEFAULT_PATH
      REQUIRED
    )
    set(AUTOIT3 "${_tools_autoit3_local}")
  endif()
endif()

if(NOT TARGET tools::makensis)
  add_executable(tools::makensis IMPORTED GLOBAL)
  set_target_properties(tools::makensis PROPERTIES IMPORTED_LOCATION "${MAKENSIS}")
endif()

if(NOT TARGET tools::aut2exe)
  add_executable(tools::aut2exe IMPORTED GLOBAL)
  set_target_properties(tools::aut2exe PROPERTIES IMPORTED_LOCATION "${AUT2EXE}")
endif()

if(NOT TARGET tools::autoit3)
  add_executable(tools::autoit3 IMPORTED GLOBAL)
  set_target_properties(tools::autoit3 PROPERTIES IMPORTED_LOCATION "${AUTOIT3}")
endif()

message(STATUS "MAKENSIS = ${MAKENSIS}")
message(STATUS "AUT2EXE = ${AUT2EXE}")
message(STATUS "AUTOIT3 = ${AUTOIT3}")
