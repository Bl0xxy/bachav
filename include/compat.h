#pragma once

#include <stdint.h>
#include <stddef.h>

extern const size_t compat_path_max;

[[nodiscard]]
int
compat_chdir(const char *path);

[[nodiscard]]
int
compat_mkdir(const char *path,
             uint32_t mode);

[[nodiscard]]
int
compat_rmdir(const char *path);

[[nodiscard]]
int
compat_is_dir(const char *path);

[[nodiscard]]
int
compat_remove(const char *path);

[[nodiscard]]
const void *
compat_open_dir(const char *path);

[[nodiscard]]
const void *
compat_read_dir(const void *dir);

[[nodiscard]]
const char *
compat_get_dir_entry_name(const void *dir_entry);

void
compat_close_dir(const void *dir);

[[nodiscard]]
char *
compat_get_cwd(char *buf,
               size_t size);

void
compat_clear_screen(void);

