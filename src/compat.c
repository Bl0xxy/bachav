#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>
#include <limits.h>
#include "compat.h"

const size_t compat_path_max = PATH_MAX;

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
    return mkdir(path, mode);
}

[[nodiscard]]
int
compat_rmdir(const char *path)
{
    return rmdir(path);
}

[[nodiscard]]
int
compat_is_dir(const char *path)
{
    struct stat st;

    if (stat(path, &st) != 0)
        return -1;

    return S_ISDIR(st.st_mode) ? 1 : 0;
}

[[nodiscard]]
int
compat_remove(const char *path)
{
    return remove(path);
}

[[nodiscard]]
const void *
compat_open_dir(const char *path)
{
    return opendir(path);
}

[[nodiscard]]
const void *
compat_read_dir(const void *dir)
{
    return readdir((void *)dir);
}

[[nodiscard]]
const char *
compat_get_dir_entry_name(const void *dir_entry)
{
    struct dirent *dentry = (void *)dir_entry;
    return dentry->d_name;
}

void
compat_close_dir(const void *dir)
{
    closedir((void *)dir);
}

[[nodiscard]]
char *
compat_get_cwd(char *buf,
               size_t size)
{
    return getcwd(buf, size);
}

void
compat_clear_screen(void)
{
    printf("\033[2J\033[H");
    fflush(stdout);
}

