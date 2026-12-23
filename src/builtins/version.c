#include <stdio.h>
#include "builtins/builtins.h"

bool cmd_version(int argc, char* argv[]) {
    if (argc == 1)
    {
    // you should always check this is up to date before pushing -- wer
        puts("v1.3.0 (indev)");
        return true;
    }
    else
    {
        printf("Error: `versioon` command does not support flags or arguments\n");
        return false;
    }
}
