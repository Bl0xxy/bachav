#include "compat.h"
#include <stdio.h>
#include <unistd.h>

#ifndef SKLAPA_C
#include <unistd.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <dirent.h>
#include <limits.h>
#endif

const size_t compat_path_max =
#ifdef SKLAPA_C
    path_max
#else
    PATH_MAX
#endif
    ;

const int compat_exit_success =
#ifdef SKLAPA_C
    0
#else
    EXIT_SUCCESS
#endif
    ;

[[nodiscard]]
int
compat_chdir(const char *path)
{
    return chdir(path);
}

[[nodiscard]]
int
compat_mkdir(const char *path,
             uint32_t mode)
{
#ifdef SKLAPA_C
    return mkdir(path);
#else
    return mkdir(path, mode);
#endif
}

[[nodiscard]]
int
compat_rmdir(const char *path)
{
    return remove(path);
}

[[nodiscard]]
int
compat_is_dir(const char *path)
{
#ifdef SKLAPA_C
    uint8_t eid;
    if (get_entry(path, &eid) < 0)
        return -1;

    bool is_dir;
    if (entry_is_dir(eid, &is_dir) < 0)
        return -1;

    return is_dir ? 1 : 0;
#else
    struct stat st;

    if (stat(path, &st) != 0)
        return -1;

    return S_ISDIR(st.st_mode) ? 1 : 0;
#endif
}

[[nodiscard]]
int
compat_remove(const char *path)
{
    return remove(path);
}

static uint8_t eid_handles[256] = {0};

[[nodiscard]]
const void *
compat_open_dir(const char *path)
{
#ifdef SKLAPA_C
    int eid = open_dir(path);
    eid_handles[eid] = first_child(eid);
    return (void *)eid;
#else
    return opendir(path);
#endif
}

[[nodiscard]]
const void *
compat_read_dir(const void *dir)
{
#ifdef SKLAPA_C
    uint8_t handle_id = (uint8_t)(uintptr_t)dir;
    uint8_t out = eid_handles[handle_id];

    eid_handles[handle_id] = next_entry(out);
    return (void *)(uintptr_t)out;
#else
    return readdir((void *)dir);
#endif
}

[[nodiscard]]
const char *nullable
compat_get_dir_entry_name(const void *dir_entry)
{
#ifdef SKLAPA_C
    static char dir_entry_name_buf[path_max];
    if (entry_name((int)dir_entry, dir_entry_name_buf) < 0)
        return nullptr;
    return dir_entry_name_buf;
#else
    struct dirent *dentry = (void *)dir_entry;
    return dentry->d_name;
#endif
}

void
compat_close_dir(const void *dir)
{
#ifdef SKLAPA_C
    (void)dir;
#else
    closedir((void *)dir);
#endif
}

[[nodiscard]]
char *nullable
compat_get_cwd(char *buf,
               size_t size)
{
#ifdef SKLAPA_C
    return get_current_dir(buf);
#else
    return getcwd(buf, size);
#endif
}

void
compat_clear_screen(void)
{
#ifdef SKLAPA_C
    clear_console();
#else
    printf("\033[2J\033[H");
    fflush(stdout);
#endif
}

void
compat_print_error(const char *nullable msg)
{
#ifdef SKLAPA_C
    print_err(msg);
#else
    perror(msg);
#endif
}

void
compat_puts(const char *nonnull msg)
{
#ifdef SKLAPA_C
    printf("%s\n", msg);
#else
    puts(msg);
#endif
}

