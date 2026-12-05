#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cmds.h"
#include <stdint.h>
#include <stdbool.h>
void prt(const char* text) {
  printf("%s\n", text);
}

bool ver(int argc, char* argv[]) {
  if (argc == 1) {
    const unsigned short G = 3;
    const unsigned short year = 2026;
    const unsigned short month = 12;
    const unsigned short release = 1;
    const char*          state = "indev";
    const char*          tag = "feat";
    printf("%hu_%hu.%hu_r%hu-%s.%s\n",
      G,  year, month, release,
      state, tag);
    return true;
  }
  else if (argc > 2) {
    printf("Error: Expected 1 argument, got %d\n", argc - 1);
    return false;
  }
  else {
    char* arg = argv[1];
    if (arg[0] != '+') {
      printf("Error: expected a flag\n");
      return false;
    }
    else if (strcmp(arg, "+semver")==0) {
      prt("v1.0.1 (indev)");
      return true;
    }
  }
}
bool wipe(int argc, char* argv[]){printf("\033[2J\033[H"); return true;}
bool close(int argc, char* argv[]) { exit(1); return true;}
int main(void) {
  char buffer[256];
  char* argv[64];
  bool should_close = false;
  while (!should_close) {
    int argc = 0;
    printf("bcv: ");

    if (fgets(buffer, sizeof(buffer), stdin) == NULL) break;
    
    char * tok = strtok(buffer, " \t\n");
    while (tok != NULL && argc < 63) {
      argv[argc++] = tok;
      tok = strtok(NULL, " \t\n");
    }
    argv[argc] = NULL;
    if (argc == 0) continue;
    // command dispatcher
    typedef bool (*cmd)(int, char**);
    struct Command { const char* name; cmd func; const char* help; };

    static const struct Command commands[] = {
      {"version", ver,     "Displays current Bachav version"},
      {"ndir",    ndir,    "Creates a new directory"},
      {"sdir",    sdir,    "Creates a new directory and makes it your new working directory"},
      {"del",     del,     "Deletes a file"},
      {"makef",   makef,   "Makes a new file"},
      {"goto",    goto_,   "Changes your current working directory"},
      {"showdir", showdir, "Prints current working directory"},
      {"peek",    peek,    "Lists directory contents"},
      {"wipe",    wipe,    "Wipes the terminal"},
      {"cmdlst",  cmdlst,  "Prints a list of all current commands"},
      {"close",   close,   "Closes the terminal"}
    };
    bool success = false;
    for (size_t i = 0; i < sizeof(commands)/sizeof(commands[0]); i++) {
      //if (strcmp(argv[0], "close") == 0) break;
      if (strcmp(argv[0], commands[i].name) == 0) {
        commands[i].func(argc,argv);
        success = true;
      }
    }
    if (!success) printf("Sorry, %s is not a command we recognize.\n", argv[0]);
  }
  return 0;
}
