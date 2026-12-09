// Modified from https://github.com/kuba--/zip
// https://github.com/kuba--/zip/blob/6a528ebe5933a24d9c8090a8ab2a5ff8ac683e29/src/zip.c

#define __STDC_WANT_LIB_EXT1__ 1

#include <errno.h>

#if defined(_WIN32) || defined(__WIN32__) || defined(_MSC_VER) ||              \
    defined(__MINGW32__)
/* Win32, DOS, MSVC, MSVS */

#define HAS_DEVICE(P)                                                          \
  ((((P)[0] >= 'A' && (P)[0] <= 'Z') || ((P)[0] >= 'a' && (P)[0] <= 'z')) &&   \
   (P)[1] == ':')
#define FILESYSTEM_PREFIX_LEN(P) (HAS_DEVICE(P) ? 2 : 0)

#else

#if ZIP_HAVE_SYMLINK
#include <unistd.h> // needed for symlink()
#endif

#endif

#ifdef __MINGW32__
#include <sys/types.h>
#include <unistd.h>
#endif

#include "miniz.hpp"
#include "zip.hpp"

#ifndef HAS_DEVICE
#define HAS_DEVICE(P) 0
#endif

#ifndef FILESYSTEM_PREFIX_LEN
#define FILESYSTEM_PREFIX_LEN(P) 0
#endif

#ifndef ISSLASH
#define ISSLASH(C) ((C) == '/' || (C) == '\\')
#endif

struct zip_entry_t {
  ssize_t index;
  char name[MAX_PATH];
  mz_uint64 uncomp_size;
  mz_uint64 comp_size;
  mz_uint32 uncomp_crc32;
  mz_uint64 dir_offset;
  mz_uint8 header[MZ_ZIP_LOCAL_DIR_HEADER_SIZE];
  mz_uint64 header_offset;
  mz_uint16 method;
#if ZIP_ENABLE_DEFLATE
  mz_zip_writer_add_state state;
  tdefl_compressor comp;
#endif
  mz_uint32 external_attr;
  mz_uint16 m_dos_time;
  mz_uint16 m_dos_date;
};

struct zip_t {
  mz_zip_archive archive;
  mz_uint level;
  struct zip_entry_t entry;
};

#if ZIP_ENABLE_INFLATE
static int zip_mkpath(char *path, size_t pos) {
  char *p;
  char npath[MZ_ZIP_MAX_ARCHIVE_FILENAME_SIZE + 1];
  size_t len = pos;
  struct MZ_FILE_STAT_STRUCT st;

  pi_memset(npath, 0, MZ_ZIP_MAX_ARCHIVE_FILENAME_SIZE + 1);
  strncpy(npath, path, len);

  if (MZ_FILE_STAT(npath, &st) < 0) {
    return ZIP_ENOFILE;
  }

  for (p = path + len; *p && len < MZ_ZIP_MAX_ARCHIVE_FILENAME_SIZE; p++) {
    if (ISSLASH(*p)) {
#if defined(_WIN32) || defined(__WIN32__) || defined(_MSC_VER) ||              \
    defined(__MINGW32__)
      if (MZ_MKDIR(npath) == -1) {
        if (errno != EEXIST) {
          return ZIP_EMKDIR;
        }
      }
#else
      if ('\\' == *p) {
        *p = '/';
      }

      if (lstat(npath, &st) < 0) {
        if (MZ_MKDIR(npath) == -1) {
          if (errno != EEXIST) {
            return ZIP_EMKDIR;
          }
        }
      } else {
        if (!S_ISDIR(st.st_mode)) {
          return ZIP_ECHKDIR;
        } else {
          // OK - DIR EXISTS
        }
      }
#endif
    }
    npath[len++] = *p;
  }
  return 0;
}
#endif /* ZIP_ENABLE_INFLATE */

static void zip_strrpl(char *str, size_t n, char oldchar, char newchar) {
  char c;
  size_t i;
  char *begin = str;
  if (!str) {
    return;
  }

  for (i = 0; (i < n) && (c = *str++); ++i) {
    if (c == oldchar) {
      c = newchar;
    }
    *begin++ = c;
  }
}

#if ZIP_ENABLE_INFLATE
static inline int zip_strchr_match(const char *const str, size_t len, char c) {
  size_t i;
  for (i = 0; i < len; ++i) {
    if (str[i] != c) {
      return 0;
    }
  }

  return 1;
}

static char *zip_name_normalize(char *name, char *const nname, size_t len) {
  size_t offn = 0, ncpy = 0;
  char c;

  if (name == NULL || nname == NULL || len == 0) {
    return NULL;
  }
  // skip trailing '/'
  while (ISSLASH(*name)) {
    name++;
  }

  while ((c = *name++)) {
    if (ISSLASH(c)) {
      if (ncpy > 0 && !zip_strchr_match(&nname[offn], ncpy, '.')) {
        offn += ncpy;
        nname[offn++] = c; // append '/'
      }
      ncpy = 0;
    } else {
      nname[offn + ncpy] = c;
      if (c) {
        ncpy++;
      }
    }
  }

  if (!zip_strchr_match(&nname[offn], ncpy, '.')) {
    nname[offn + ncpy] = '\0';
  } else {
    nname[offn] = '\0';
  }

  return nname;
}
#endif /* ZIP_ENABLE_INFLATE */

static int zip_archive_truncate(mz_zip_archive *pzip) {
  mz_zip_internal_state *pState = pzip->m_pState;
  mz_uint64 file_size = pzip->m_archive_size;
  if (pzip->m_zip_mode == MZ_ZIP_MODE_WRITING_HAS_BEEN_FINALIZED) {
    if (HANDLE(pState->hFileNT) != NULL) {
      gatekeeper::IO_STATUS_BLOCK64 io_status_block;
      gatekeeper::FILE_END_OF_FILE_INFORMATION64 eof_info = {0};
      eof_info.EndOfFile.QuadPart = (int64_t)(pState->m_file_archive_start_ofs + file_size);
      NTSTATUS status = pzip->fp->fp_ZwSetInformationFile(
        pzip->m_pState->hFileNT,
        &io_status_block,
        &eof_info,
        sizeof(gatekeeper::FILE_END_OF_FILE_INFORMATION64),
        FileEndOfFileInformation
      );
      if (!NT_SUCCESS(status)) {
          return pzip->fp->fp_RtlNtStatusToDosError(status);
      }
    }
  }
  return 0;
}

#if ZIP_ENABLE_INFLATE

static int zip_archive_extract(mz_zip_archive *zip_archive, const char *dir,
                               int (*on_extract)(const char *filename,
                                                 void *arg),
                               void *arg) {
  int err = 0;
  mz_uint i, n;
  char path[MZ_ZIP_MAX_ARCHIVE_FILENAME_SIZE + 1];
#if ZIP_HAVE_SYMLINK
  char symlink_to[MZ_ZIP_MAX_ARCHIVE_FILENAME_SIZE + 1];
#endif
  mz_zip_archive_file_stat info;
  size_t dirlen = 0, filename_size = MZ_ZIP_MAX_ARCHIVE_FILENAME_SIZE;
  mz_uint32 xattr = 0;

  pi_memset(path, 0, sizeof(path));
#if ZIP_HAVE_SYMLINK
  pi_memset(symlink_to, 0, sizeof(symlink_to));
#endif

  dirlen = strlen(dir);
  if (dirlen == 0 || dirlen + 1 > MZ_ZIP_MAX_ARCHIVE_FILENAME_SIZE) {
    return ZIP_EINVENTNAME;
  }

  pi_memset((void *)&info, 0, sizeof(mz_zip_archive_file_stat));

#if defined(_MSC_VER)
  strcpy_s(path, MZ_ZIP_MAX_ARCHIVE_FILENAME_SIZE, dir);
#else
  strncpy(path, dir, MZ_ZIP_MAX_ARCHIVE_FILENAME_SIZE);
#endif

  if (!ISSLASH(path[dirlen - 1])) {
#if defined(_WIN32) || defined(__WIN32__)
    path[dirlen] = '\\';
#else
    path[dirlen] = '/';
#endif
    ++dirlen;
  }

  if (filename_size > MZ_ZIP_MAX_ARCHIVE_FILENAME_SIZE - dirlen) {
    filename_size = MZ_ZIP_MAX_ARCHIVE_FILENAME_SIZE - dirlen;
  }
  // Get and print information about each file in the archive.
  n = mz_zip_reader_get_num_files(zip_archive);
  for (i = 0; i < n; ++i) {
    if (!mz_zip_reader_file_stat(zip_archive, i, &info)) {
      // Cannot get information about zip archive;
      err = ZIP_ENOENT;
      goto out;
    }

    if (!zip_name_normalize(info.m_filename, info.m_filename,
                            strlen(info.m_filename))) {
      // Cannot normalize file name;
      err = ZIP_EINVENTNAME;
      goto out;
    }

#if defined(_MSC_VER)
    strncpy_s(&path[dirlen], filename_size, info.m_filename, filename_size);
#else
    strncpy(&path[dirlen], info.m_filename, filename_size);
#endif

    err = zip_mkpath(path, dirlen);
    if (err < 0) {
      // Cannot make a path
      goto out;
    }

    if ((((info.m_version_made_by >> 8) == 3) ||
         ((info.m_version_made_by >> 8) ==
          19)) // if zip is produced on Unix or macOS (3 and 19 from
               // section 4.4.2.2 of zip standard)
        && info.m_external_attr &
               (0x20 << 24)) { // and has sym link attribute (0x80 is file,
                               // 0x40 is directory)
#if ZIP_HAVE_SYMLINK
      if (info.m_uncomp_size > MZ_ZIP_MAX_ARCHIVE_FILENAME_SIZE ||
          !mz_zip_reader_extract_to_mem_no_alloc(
              zip_archive, i, symlink_to, MZ_ZIP_MAX_ARCHIVE_FILENAME_SIZE, 0,
              NULL, 0)) {
        err = ZIP_EMEMNOALLOC;
        goto out;
      }
      symlink_to[info.m_uncomp_size] = '\0';
      if (symlink(symlink_to, path) != 0) {
        err = ZIP_ESYMLINK;
        goto out;
      }
#else
      if (!mz_zip_reader_extract_to_file(zip_archive, i, path, 0)) {
        err = ZIP_ENOFILE;
        goto out;
      }
#endif
    } else {
      if (!mz_zip_reader_is_file_a_directory(zip_archive, i)) {
        if (!mz_zip_reader_extract_to_file(zip_archive, i, path, 0)) {
          // Cannot extract zip archive to file
          err = ZIP_ENOFILE;
          goto out;
        }
      }

#if defined(_MSC_VER) || defined(PS4)
      (void)xattr; // unused
#else
      xattr = (info.m_external_attr >> 16) & 0xFFFF;
      if (xattr > 0 && xattr <= MZ_UINT16_MAX) {
        if (CHMOD(path, (mode_t)xattr) < 0) {
          err = ZIP_ENOPERM;
          goto out;
        }
      }
#endif
    }

    if (on_extract) {
      if (on_extract(path, arg) < 0) {
        goto out;
      }
    }
  }

out:
  // Close the archive, freeing any resources it was using
  if (!mz_zip_reader_end(zip_archive)) {
    // Cannot end zip reader
    err = ZIP_ECLSZIP;
  }
  return err;
}

#endif /* ZIP_ENABLE_INFLATE */

struct zip_t *zip_open(func_pointers* fp, const wchar_t *zipname, int level, char mode) {
  int errnum = 0;
  return zip_openwitherror(fp, zipname, level, mode, &errnum);
}

struct zip_t *zip_openwitherror(func_pointers* fp, const wchar_t *zipname, int level, char mode,
                                int *errnum) {
  struct zip_t *zip = NULL;
  NTSTATUS status;
  uint64_t buf = 0ull;
  uint64_t buf_size = sizeof(struct zip_t);

#if ZIP_ENABLE_DEFLATE
  mz_uint wflags = (mode == 'w') ? MZ_ZIP_FLAG_WRITE_ZIP64 : 0;
#endif
  *errnum = 0;

  if (!zipname || zipname[0] == L'\0') {
    // zip_t archive name is empty or NULL
    *errnum = ZIP_EINVZIPNAME;
    goto cleanup;
  }

  if (level < 0)
    level = MZ_DEFAULT_LEVEL;
  if ((level & 0xF) > MZ_UBER_COMPRESSION) {
    // Wrong compression level
    *errnum = ZIP_EINVLVL;
    goto cleanup;
  }

  status = fp->fp_ZwAllocateVirtualMemory(
      NtCurrentProcess(),
      &buf,
      0,
      &buf_size,
      MEM_RESERVE | MEM_COMMIT,
      PAGE_READWRITE
  );
  if (!NT_SUCCESS(status)) {
    *errnum = fp->fp_RtlNtStatusToDosError(status);
    goto cleanup;
  }
  zip = reinterpret_cast<struct zip_t *>(buf);
  if (!zip) {
    // out of memory
    *errnum = ZIP_EOOMEM;
    goto cleanup;
  }
  pi_memset(zip, 0, sizeof(struct zip_t));

  zip->level = (mz_uint)level;
  zip->entry.index = -1;
  switch (mode) {
#if ZIP_ENABLE_DEFLATE
  case 'w':
  case ('w' - 64): {
    // Create a new archive.
    if (!mz_zip_writer_init_file_v2(fp, &(zip->archive), zipname, 0, wflags)) {
      // Cannot initialize zip_archive writer
      *errnum = ZIP_EWINIT;
      goto cleanup;
    }
  } break;
#endif
  default:
    *errnum = ZIP_EINVMODE;
    goto cleanup;
  }

  return zip;

cleanup:
  if (zip != NULL) {
    uint64_t free_size = 0;
    uint64_t buf = reinterpret_cast<uint64_t>(zip);
    status = fp->fp_ZwFreeVirtualMemory(
      NtCurrentProcess(),
      &buf,
      &free_size,
      MEM_RELEASE
    );
  }
  return NULL;
}

static int get_dos_date_time(func_pointers* fp, mz_uint16* dos_date, mz_uint16* dos_time) {
  gatekeeper::LARGE_INTEGER64 system_time;
  FILETIME file_time;
  NTSTATUS status = fp->fp_ZwQuerySystemTime(&system_time);
  if (!NT_SUCCESS(status)) {
    return (int)fp->fp_RtlNtStatusToDosError(status);
  }
  file_time.dwLowDateTime = system_time.LowPart;
  file_time.dwHighDateTime = system_time.HighPart;
  if (!fp->fp_FileTimeToDosDateTime(&file_time, dos_date, dos_time)) {
    return fp->fp_GetLastError();
  }
  return ERROR_SUCCESS;
}

static int _zip_entry_open(struct zip_t *zip, const char *entryname,
                           int case_sensitive) {
  size_t entrylen = 0;
  mz_zip_archive *pzip = NULL;
  mz_zip_archive_file_stat stats;
#if ZIP_ENABLE_DEFLATE
  int err = 0;
  mz_uint num_alignment_padding_bytes, level;
  //mz_uint16 dos_time = 0, dos_date = 0;
  mz_uint32 extra_size = 0;
  mz_uint8 extra_data[MZ_ZIP64_MAX_CENTRAL_EXTRA_FIELD_SIZE];
  mz_uint64 local_dir_header_ofs = 0;
#endif

  if (!zip) {
    return ZIP_ENOINIT;
  }

#if ZIP_ENABLE_DEFLATE
  local_dir_header_ofs = zip->archive.m_archive_size;
#endif

  if (!entryname) {
    return ZIP_EINVENTNAME;
  }

  entrylen = strlen(entryname);
  if (entrylen == 0) {
    return ZIP_EINVENTNAME;
  }

  pzip = &(zip->archive);

#if !ZIP_ENABLE_DEFLATE
  return ZIP_EINVMODE;
#else
  /*
    .ZIP File Format Specification Version: 6.3.3

    4.4.17.1 The name of the file, with optional relative path.
    The path stored MUST not contain a drive or
    device letter, or a leading slash.  All slashes
    MUST be forward slashes '/' as opposed to
    backwards slashes '\' for compatibility with Amiga
    and UNIX file systems etc.  If input came from standard
    input, there is no file name field.
  */
  size_t n_copy = MZ_MIN(sizeof(zip->entry.name) - 1, entrylen);
  pi_memcpy(zip->entry.name, entryname, n_copy);
  zip->entry.name[n_copy] = '\0';
  zip_strrpl(zip->entry.name, n_copy, '\\', '/');

  level = zip->level & 0xF;

  zip->entry.index = (ssize_t)zip->archive.m_total_files;
  zip->entry.comp_size = 0;
  zip->entry.uncomp_size = 0;
  zip->entry.uncomp_crc32 = MZ_CRC32_INIT;
  zip->entry.dir_offset = zip->archive.m_archive_size;
  zip->entry.header_offset = zip->archive.m_archive_size;
  pi_memset(zip->entry.header, 0, MZ_ZIP_LOCAL_DIR_HEADER_SIZE * sizeof(mz_uint8));
  zip->entry.method = level ? MZ_DEFLATED : 0;
  zip->entry.external_attr = 0;

  num_alignment_padding_bytes =
      mz_zip_writer_compute_padding_needed_for_file_alignment(pzip);

  if (!pzip->m_pState || (pzip->m_zip_mode != MZ_ZIP_MODE_WRITING)) {
    // Invalid zip mode
    err = ZIP_EINVMODE;
    goto cleanup;
  }
  if (zip->level & MZ_ZIP_FLAG_COMPRESSED_DATA) {
    // Invalid zip compression level
    err = ZIP_EINVLVL;
    goto cleanup;
  }

  if (!mz_zip_writer_write_zeros(pzip, zip->entry.dir_offset,
                                 num_alignment_padding_bytes)) {
    // Cannot memset zip entry header
    err = ZIP_EMEMSET;
    goto cleanup;
  }
  local_dir_header_ofs += num_alignment_padding_bytes;

  err = get_dos_date_time(pzip->fp, &(zip->entry.m_dos_date), &(zip->entry.m_dos_time));
  if (err != ERROR_SUCCESS) {
    goto cleanup;
  }

  // ZIP64 header with NULL sizes (sizes will be in the data descriptor, just
  // after file data)
  extra_size = mz_zip_writer_create_zip64_extra_data(
      extra_data, NULL, NULL,
      (local_dir_header_ofs >= MZ_UINT32_MAX) ? &local_dir_header_ofs : NULL);

  {
    mz_uint16 gen_flags = MZ_ZIP_GENERAL_PURPOSE_BIT_FLAG_UTF8;
    gen_flags |= MZ_ZIP_LDH_BIT_FLAG_HAS_LOCATOR;

    if (!mz_zip_writer_create_local_dir_header(
            pzip, zip->entry.header, (mz_uint16)entrylen, (mz_uint16)extra_size,
            0, 0, 0, zip->entry.method, gen_flags, zip->entry.m_dos_time, zip->entry.m_dos_date)) {
      err = ZIP_EMEMSET;
      goto cleanup;
    }
  }

  zip->entry.header_offset =
      zip->entry.dir_offset + num_alignment_padding_bytes;

  if (pzip->m_pWrite(pzip->m_pIO_opaque, zip->entry.header_offset,
                     zip->entry.header,
                     sizeof(zip->entry.header)) != sizeof(zip->entry.header)) {
    err = ZIP_EMEMSET;
    goto cleanup;
  }

  if (pzip->m_file_offset_alignment) {
    if (zip->entry.header_offset & (pzip->m_file_offset_alignment - 1) != 0) {
      err = ZIP_EBADALIGN;
      goto cleanup;
    }
  }
  zip->entry.dir_offset +=
      num_alignment_padding_bytes + sizeof(zip->entry.header);

  if (pzip->m_pWrite(pzip->m_pIO_opaque, zip->entry.dir_offset, zip->entry.name,
                     entrylen) != entrylen) {
    err = ZIP_EWRTENT;
    goto cleanup;
  }

  zip->entry.dir_offset += entrylen;

  if (pzip->m_pWrite(pzip->m_pIO_opaque, zip->entry.dir_offset, extra_data,
                     extra_size) != extra_size) {
    err = ZIP_EWRTENT;
    goto cleanup;
  }
  zip->entry.dir_offset += extra_size;

  if (level) {
    zip->entry.state.m_pZip = pzip;
    zip->entry.state.m_cur_archive_file_ofs = zip->entry.dir_offset;
    zip->entry.state.m_comp_size = 0;
    if (tdefl_init(&(zip->entry.comp), mz_zip_writer_add_put_buf_callback,
                    &(zip->entry.state),
                    (int)tdefl_create_comp_flags_from_zip_params(
                        (int)level, -15, MZ_DEFAULT_STRATEGY)) !=
        TDEFL_STATUS_OKAY) {
      err = ZIP_ETDEFLINIT;
      goto cleanup;
    }
  }

  return 0;

cleanup:
  return err;
#endif /* ZIP_ENABLE_DEFLATE */
}

int zip_entry_open(struct zip_t *zip, const char *entryname) {
  return _zip_entry_open(zip, entryname, 0);
}

int zip_entry_write(struct zip_t *zip, const void *buf, size_t bufsize) {
  mz_uint level;
  mz_zip_archive *pzip = NULL;
  tdefl_status status;

  if (!zip) {
    return ZIP_ENOINIT;
  }

  pzip = &(zip->archive);
  if (buf && bufsize > 0) {
    zip->entry.uncomp_size += bufsize;
    zip->entry.uncomp_crc32 = (mz_uint32)mz_crc32(
        zip->entry.uncomp_crc32, (const mz_uint8 *)buf, bufsize);

    level = zip->level & 0xF;
    if (!level) {
      if (pzip->m_pWrite(pzip->m_pIO_opaque, zip->entry.dir_offset, buf,
                         bufsize) != bufsize) {
        return ZIP_EWRTENT;
      }
      zip->entry.dir_offset += bufsize;
      zip->entry.comp_size += bufsize;
    } else {
      status = tdefl_compress_buffer(&(zip->entry.comp), buf, bufsize,
                                     TDEFL_NO_FLUSH);
      if (status != TDEFL_STATUS_DONE && status != TDEFL_STATUS_OKAY) {
        return ZIP_ETDEFLBUF;
      }
    }
  }

  return 0;
}

int zip_entry_fwrite(struct zip_t *zip, const wchar_t *filename) {
  int err = 0;
  gatekeeper::HANDLE64 hFile;
  if (!zip) {
    // zip_t handler is not initialized
    return ZIP_ENOINIT;
  }

  uint64_t buf_uint = 0ull;
  uint64_t buf_size = MZ_ZIP_MAX_IO_BUF_SIZE;
  NTSTATUS status = zip->archive.fp->fp_ZwAllocateVirtualMemory(
      NtCurrentProcess(),
      &buf_uint,
      0,
      &buf_size,
      MEM_RESERVE | MEM_COMMIT,
      PAGE_READWRITE
  );
  if (!NT_SUCCESS(status)) {
    return zip->archive.fp->fp_RtlNtStatusToDosError(status);
  }
  mz_uint8* buf = reinterpret_cast<mz_uint8*>(buf_uint);
  if (buf == NULL) {
    return ZIP_EOOMEM;
  }

  do {
    // Open target file
    gatekeeper::UNICODE_STRING64 src_path(filename);
    gatekeeper::OBJECT_ATTRIBUTES64 src_obj_attr(&src_path);
    gatekeeper::IO_STATUS_BLOCK64 open_src_io_status;
    NTSTATUS status = zip->archive.fp->fp_ZwCreateFile(
      &hFile,
      FILE_GENERIC_READ,
      &src_obj_attr,
      &open_src_io_status,
      NULL,
      FILE_ATTRIBUTE_NORMAL,
      FILE_SHARE_READ,
      FILE_OPEN, // open existing only
      FILE_NON_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT,
      NULL,
      0
    );
    if (!NT_SUCCESS(status)) {
      err = zip->archive.fp->fp_RtlNtStatusToDosError(status);
      break;
    }

    // Get file modification time
    gatekeeper::FILE_BASIC_INFORMATION64 file_info = {0};
    gatekeeper::IO_STATUS_BLOCK64 query_io_status_block;
    status = zip->archive.fp->fp_ZwQueryInformationFile(
      hFile,
      &query_io_status_block,
      &file_info,
      sizeof(gatekeeper::FILE_BASIC_INFORMATION64),
      FileBasicInformation
    );
    if (NT_SUCCESS(status)) {
      // convert windows time to time_t
      FILETIME file_time;
      file_time.dwLowDateTime = file_info.ChangeTime.LowPart;
      file_time.dwHighDateTime = file_info.ChangeTime.HighPart;
      if (!zip->archive.fp->fp_FileTimeToDosDateTime(&file_time, &(zip->entry.m_dos_date), &(zip->entry.m_dos_time))) {
        err = zip->archive.fp->fp_GetLastError();
        break;
      }
    } else {
      err = zip->archive.fp->fp_RtlNtStatusToDosError(status);
      break;
    }

    gatekeeper::LARGE_INTEGER64 read_offset;
    while (true) {
      read_offset.LowPart = FILE_USE_FILE_POINTER_POSITION;
      read_offset.HighPart = -1;
      gatekeeper::IO_STATUS_BLOCK64 read_io_status;
      status = zip->archive.fp->fp_ZwReadFile(
        hFile,
        NULL,
        NULL,
        NULL,
        &read_io_status,
        buf,
        MZ_ZIP_MAX_IO_BUF_SIZE,
        &read_offset,
        NULL
      );
      if (status == STATUS_END_OF_FILE) {
          break;
      } else if (!NT_SUCCESS(status)) {
          err = zip->archive.fp->fp_RtlNtStatusToDosError(status);
          break;
      }

      if (read_io_status.Information == 0) {
          break;
      }
      if (zip_entry_write(zip, buf, read_io_status.Information) < 0) {
        err = ZIP_EWRTENT;
        break;
      }
    }
  } while(false);
  if (HANDLE(hFile) != NULL) {
    zip->archive.fp->fp_ZwClose(hFile);
  }
  uint64_t free_size = 0;
  status = zip->archive.fp->fp_ZwFreeVirtualMemory(
    NtCurrentProcess(),
    &buf_uint,
    &free_size,
    MEM_RELEASE
  );
  if (!NT_SUCCESS(status)) {
    err = zip->archive.fp->fp_RtlNtStatusToDosError(status);
  }
  return err;
}

int zip_entry_close(struct zip_t *zip) {
  mz_zip_archive *pzip = NULL;
  int err = 0;
#if ZIP_ENABLE_DEFLATE
  mz_uint level;
  tdefl_status done;
  mz_uint16 entrylen;
  //mz_uint16 dos_time = 0, dos_date = 0;
  mz_uint8 *pExtra_data = NULL;
  mz_uint32 extra_size = 0;
  mz_uint8 extra_data[MZ_ZIP64_MAX_CENTRAL_EXTRA_FIELD_SIZE];
  mz_uint8 local_dir_footer[MZ_ZIP_DATA_DESCRIPTER_SIZE64];
  mz_uint32 local_dir_footer_size = MZ_ZIP_DATA_DESCRIPTER_SIZE64;
#endif

  if (!zip) {
    // zip_t handler is not initialized
    err = ZIP_ENOINIT;
    goto cleanup;
  }

  pzip = &(zip->archive);
  if (pzip->m_zip_mode == MZ_ZIP_MODE_READING) {
    goto cleanup;
  }

#if !ZIP_ENABLE_DEFLATE
  (void)pzip;
  err = ZIP_EINVMODE;
  goto cleanup;
#else
  level = zip->level & 0xF;
  if (level) {
    done = tdefl_compress_buffer(&(zip->entry.comp), "", 0, TDEFL_FINISH);
    if (done != TDEFL_STATUS_DONE && done != TDEFL_STATUS_OKAY) {
      err = ZIP_ETDEFLBUF;
      goto cleanup;
    }
    zip->entry.comp_size = zip->entry.state.m_comp_size;
    zip->entry.dir_offset = zip->entry.state.m_cur_archive_file_ofs;
    zip->entry.method = MZ_DEFLATED;
  }

  entrylen = (mz_uint16)strlen(zip->entry.name);
/*#ifndef MINIZ_NO_TIME
  if (zip->entry.m_dos_date == 0 && zip->entry.m_dos_time == 0) {
    err = get_dos_date_time(pzip->fp, &(zip->entry.m_dos_date), &(zip->entry.m_dos_time));
    if (err != ERROR_SUCCESS) {
      goto cleanup;
    }
  }
#endif*/
  MZ_WRITE_LE32(local_dir_footer + 0, MZ_ZIP_DATA_DESCRIPTOR_ID);
  MZ_WRITE_LE32(local_dir_footer + 4, zip->entry.uncomp_crc32);
  MZ_WRITE_LE64(local_dir_footer + 8, zip->entry.comp_size);
  MZ_WRITE_LE64(local_dir_footer + 16, zip->entry.uncomp_size);

  if (pzip->m_pWrite(pzip->m_pIO_opaque, zip->entry.dir_offset,
                      local_dir_footer,
                      local_dir_footer_size) != local_dir_footer_size) {
    err = ZIP_EWRTHDR;
    goto cleanup;
  }
  zip->entry.dir_offset += local_dir_footer_size;

  pExtra_data = extra_data;
  extra_size = mz_zip_writer_create_zip64_extra_data(
      extra_data,
      (zip->entry.uncomp_size >= MZ_UINT32_MAX) ? &zip->entry.uncomp_size
                                                : NULL,
      (zip->entry.comp_size >= MZ_UINT32_MAX) ? &zip->entry.comp_size : NULL,
      (zip->entry.header_offset >= MZ_UINT32_MAX) ? &zip->entry.header_offset
                                                  : NULL);

  if ((entrylen) && ISSLASH(zip->entry.name[entrylen - 1]) &&
      !zip->entry.uncomp_size) {
    /* Set DOS Subdirectory attribute bit. */
    zip->entry.external_attr |= MZ_ZIP_DOS_DIR_ATTRIBUTE_BITFLAG;
  }

  {
    mz_uint16 gen_flags = MZ_ZIP_GENERAL_PURPOSE_BIT_FLAG_UTF8;
    gen_flags |= MZ_ZIP_LDH_BIT_FLAG_HAS_LOCATOR;

    if (!mz_zip_writer_add_to_central_dir(
            pzip, zip->entry.name, entrylen, pExtra_data, (mz_uint16)extra_size,
            "", 0, zip->entry.uncomp_size, zip->entry.comp_size,
            zip->entry.uncomp_crc32, zip->entry.method, gen_flags, zip->entry.m_dos_time,
            zip->entry.m_dos_date, zip->entry.header_offset, zip->entry.external_attr, NULL,
            0)) {
      err = ZIP_EWRTDIR;
      goto cleanup;
    }
  }

  pzip->m_total_files++;
  pzip->m_archive_size = zip->entry.dir_offset;
#endif /* ZIP_ENABLE_DEFLATE */

cleanup:
  if (zip) {
    zip->entry.m_dos_date = 0;
    zip->entry.m_dos_time = 0;
    zip->entry.index = -1;
  }
  return err;
}

void zip_close(struct zip_t *zip) {
  if (zip) {
    mz_zip_archive *pZip = &(zip->archive);
#if ZIP_ENABLE_DEFLATE
    if (pZip->m_zip_mode == MZ_ZIP_MODE_WRITING) {
      mz_zip_writer_finalize_archive(pZip);
    }

    if (pZip->m_zip_mode == MZ_ZIP_MODE_WRITING ||
        pZip->m_zip_mode == MZ_ZIP_MODE_WRITING_HAS_BEEN_FINALIZED) {
      zip_archive_truncate(pZip);
      mz_zip_writer_end(pZip);
    } else
#endif
    if (zip != NULL) {
      uint64_t free_size = 0;
      uint64_t buf = reinterpret_cast<uint64_t>(zip);
      NTSTATUS status = zip->archive.fp->fp_ZwFreeVirtualMemory(
        NtCurrentProcess(),
        &buf,
        &free_size,
        MEM_RELEASE
      );
    }
  }
}

#if ZIP_ENABLE_INFLATE

int zip_extract(const char *zipname, const char *dir,
                int (*on_extract)(const char *filename, void *arg), void *arg) {
  mz_zip_archive zip_archive;

  if (!zipname || !dir) {
    // Cannot parse zip archive name
    return ZIP_EINVZIPNAME;
  }

  pi_memset(&zip_archive, 0, sizeof(mz_zip_archive));

  // Now try to open the archive.
  if (!mz_zip_reader_init_file_v2(&zip_archive, zipname, 0, 0, 0)) {
    // Cannot initialize zip_archive reader
    return ZIP_ENOINIT;
  }

  return zip_archive_extract(&zip_archive, dir, on_extract, arg);
}

#endif /* ZIP_ENABLE_INFLATE */