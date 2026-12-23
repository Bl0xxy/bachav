#include <stdio.h>
#include <string.h>
#include "compat.h"
#include "builtins/builtins.h"
#include "flag_util.h"

bool cmd_peek(int argc, char *argv[]) {
    short flag_count = get_flag_count(argc, argv);
    if (argc < 2)
        argv[1] = ".";
    // I'm not sure that this works -- wer
    else if (argc >= 2)
        argv[argc] = ".";

    bool hasflags = check_flags_present(argc, argv);
    bool flag_long = has_flag(argc, argv, "+long");
    bool flag_dir = has_flag(argc, argv, "+dir");
    bool flag_file = has_flag(argc, argv, "+file");
    compat_dir_t dir = (compat_dir_t)NULL;

    if (flag_count == 0) {
        dir = compat_open_dir(argv[1]);
    } /*else if (flag_count == 1 && argc != 3) {
        printf("Error: Expected 2 arguments, got %d\n", argc-1);
        return false;*/
    else if (flag_count == 1) {
        dir = compat_open_dir(argv[2]);
    } else if (flag_count >= 2){
        puts("Error: Too many flags");
        return false;
    }

    if (!dir) {
        printf("Error: could not peek inside '%s'\n", argv[1]);
        compat_print_error(nullptr);
        return false;
    }

    if (flag_count == 1 && argc == 3) {
        printf("Showing contents of '%s'\n", argv[2]);
    }
    else if (flag_count == 0) {
        printf("Showing contents of '%s'\n", argv[1]);
    }
    else if (flag_count > 1)
    {
        puts("Error: Too many flags");
        return false;
    }
    else
    {
        puts("Showing contents of '.'");
    }

    compat_dirent_t entry;
    int i = 0;
    if (flag_long) {
        while ((entry = compat_read_dir(dir)) != nullptr) {
            const char *name = compat_get_dir_entry_name(entry);
            if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
                continue;
            printf("%s\n", name);
        }

        return true;
    } else if (flag_dir) {
        char path[compat_path_max];

        while ((entry = compat_read_dir(dir)) != nullptr) {
            const char *name = compat_get_dir_entry_name(entry);
            if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
                continue;

            snprintf(path, sizeof path, "%s/%s", argv[2], name);

            if (!compat_is_dir(path))
                continue;

            printf("%s\n", name);
        }
    } else {
        while ((entry = compat_read_dir(dir)) != nullptr) {
            const char *name = compat_get_dir_entry_name(entry);
            if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
                continue;

            printf("%s", name);
            i++;

            if (i % 6 != 0)
                printf("  ");
            else
                printf("\n");
        }

        printf("\n");
        compat_close_dir(dir);

        return true;
    }

    compat_close_dir(dir);
    return true;
}
