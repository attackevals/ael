/*
 * This file defines functions for deleting staging directories.
 */

#pragma once

#include "logger.hpp"
#include "util.hpp"
#include "config.hpp"

/*
 * DeleteDirectoryRecursive:
 *      About:
 *          Recursively deletes the directory specified by path_buf.
 *          n_buf_wchar determines the number of wide characters in path_buf.
 *          Assumes it can hold at a minimum MAX_PATH characters.
 *      Result:
 *          ERROR_SUCCESS on success, otherwise error code.
 *          Also modifies path_buf.
 *      MITRE ATT&CK Techniques:
 *          T1070.004: Indicator Removal: File Deletion
 *      CTI:
 *          https://www.picussecurity.com/resource/blog/lumma-infostealer-continues-its-github-social-engineering-campaign
 */
DWORD DeleteDirectoryRecursive(func_pointers* fp, logger_ctx* log_ctx, wchar_t* path_buf, size_t n_buf_wchar);

/*
 * RemoveStagingDirectories:
 *      About:
 *          Deletes staging directories for each task in the stealer configuration.
 *      MITRE ATT&CK Techniques:
 *          T1070.004: Indicator Removal: File Deletion
 *      CTI:
 *          https://www.picussecurity.com/resource/blog/lumma-infostealer-continues-its-github-social-engineering-campaign
 */
void RemoveStagingDirectories(const wchar_t* curr_dir, const stealer_config* p_cfg, func_pointers* fp, logger_ctx* log_ctx);