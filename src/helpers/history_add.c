#include <stdio.h>
#include "helpers/bcv.h"
#include <string.h>
char* hist_add(int argc,  char* argv[])
{
    if (!bcv_exists()) return "\0";
    char buffer[512];
    if (argc == 0) {
        strcpy(buffer, argv[0]);
    }
    for (int i = 0; i < argc; i++)
    {
        strcat(buffer, argv[i]);
        strcat(buffer, " ");
    }
}
