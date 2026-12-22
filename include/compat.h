#pragma once

#include <stdint.h>
#include <stddef.h>

extern const size_t compat_path_max;
extern const int compat_exit_success;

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
const void *nullable
compat_open_dir(const char *nonnull path);

[[nodiscard]]
const void *nullable
compat_read_dir(const void *nonnull dir);

[[nodiscard]]
const char *nullable
compat_get_dir_entry_name(const void *nonnull dir_entry);

void
compat_close_dir(const void *nonnull dir);

[[nodiscard]]
char *nullable
compat_get_cwd(char *nonnull buf,
               size_t size);

void
compat_clear_screen(void);

void
compat_print_error(const char *nullable msg);

void
compat_puts(const char *nonnull msg);

