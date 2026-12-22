#include <stdio.h>
#include "builtins/builtins.h"
#include "compat.h"

bool cmd_chdir(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Error: Expected 1 argument, got %d\n", argc - 1);
        return false;
    }

    if (compat_chdir(argv[1]) != 0) {
        printf("Error: could not go to directory %s\n", argv[1]);
        return false;
    }

    return true;
}

