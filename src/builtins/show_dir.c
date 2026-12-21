#include <stdio.h>
#include "compat.h"
#include "builtins/builtins.h"

bool cmd_show_dir(int argc, char* argv[]) {
    char cwd[512];

    if (compat_get_cwd(cwd, sizeof(cwd)) != nullptr) {
        printf("Current directory: %s\n", cwd);
        return true;
    } else {
        printf("Error: Could not retrieve current working directory\n");
        return false;
    }
}

