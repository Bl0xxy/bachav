#ifndef CMDS_H
#define CMDS_H

#include <stdbool.h>

bool makef(int argc, char* argv[]);
bool showdir(int argc, char* argv[]);
bool ndir(int argc, char* argv[]);
bool del(int argc, char*argv[]);
bool peek(int argc, char* argv[]);
bool goto_(int argc, char* argv[]);
bool sdir(int argc, char* argv[]);
bool cmdlst(int argc, char* argv[]);
bool shortcut(int argc, char* argv[]);

#endif

