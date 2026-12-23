#pragma once

#include <stdint.h>
#include <stddef.h>

extern const size_t compat_path_max;
extern const int compat_exit_success;

#ifdef SKLAPA_C
typedef int compat_file_t;
typedef int compat_dir_t;
typedef void *compat_dirent_t;
#else
#include <dirent.h>
#include <stdio.h>
typedef FILE *compat_file_t;
typedef DIR *compat_dir_t;
typedef struct dirent *compat_dirent_t;
#endif

[[nodiscard]]
int
compat_chdir(const char *nonnull path);

[[nodiscard]]
int
compat_mkdir(const char *nonnull path,
             uint32_t mode);

[[nodiscard]]
int
compat_rmdir(const char *nonnull path);

[[nodiscard]]
int
compat_is_dir(const char *nonnull path);

[[nodiscard]]
int
compat_remove(const char *nonnull path);

[[nodiscard]]
compat_dir_t
compat_open_dir(const char *nonnull path);

[[nodiscard]]
compat_dirent_t
compat_read_dir(compat_dir_t dir);

[[nodiscard]]
const char *nullable
compat_get_dir_entry_name(const void *nonnull dir_entry);

void
compat_close_dir(const void *nonnull dir);

[[nodiscard]]
char *nonnull
compat_get_cwd(char *nonnull buf,
               size_t size);

void
compat_clear_screen(void);

void
compat_print_error(const char *nullable msg);

