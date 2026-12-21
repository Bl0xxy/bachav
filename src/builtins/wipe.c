#include "compat.h"
#include "builtins/builtins.h"

bool cmd_wipe(int argc, char* argv[]) {
    compat_clear_screen();
    return true;
}

