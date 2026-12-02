#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cmds.h"
#include <stdint.h>
//#include <stdarg.h> 
//^ just in case I need this one (?)
#include <stdbool.h>
void prt(const char* text) {
  printf("%s\n", text);
}

bool ver(int argc, char* argv[]) {
  if (argc == 1) {
    const unsigned short G = 1;
    const unsigned short year = 2026;
    const unsigned short month = 11;
    const unsigned short release = 1;
    const char*          state = "indev";
    const char*          tag = "feat";
    printf("%hu_%hu.%hu_r%hu-%s.%s\n",
      G,  year, month, release,
      state, tag);
    return true;
  }
  else if (argc > 2) {
    printf("version: Too many arguments (got %d, expected 1 or 0)", argc - 1);
    return false;
  }
  else {
    char* arg = argv[1];
    if (arg[0] != '+') {
      printf("Version: expected a flag\n");
      return false;
    }
    else if (strcmp(arg, "+semver")==0) {
      prt("v1.0.0 (indev)");
      return true;
    }
  }
}
//void wipe(void){prt("imagine like this did somethig");}
int main(void) {
  char buffer[256];
  char* argv[64];

  while (1) {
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
  /* printf("%d\n", argc);
   for (int i = 0; i < argc; i++) {
      printf("%d: %s\n", i, argv[i]);
    } 
*/
    // command dispatcher
    /*typedef bool (*cmd)(int, char**);
    struct command { const char* name; cmd func; const char* help; };

    static const struct command commands[] = {
      {"version", ver,     "Displays current Bachav version"},
      {"ndir",    ndir,    "Creates a new directory"},
      {"sdir",    sdir,    "Creates a new directory and makes it your new working directory"},
      {"del",     del,     "Deletes a file"},
      {"makef",   makef,   "Makes a new file"},
      {"goto",    goto_,   "Changes your current working directory"},
      {"showdir", showdir, ""}
    };*/
    if (strcmp("showdir", argv[0]) == 0) showdir(argc, argv);
    else if (strcmp("close", argv[0]) == 0){ prt("Bye!");  break; }
    else if (strcmp("exit", argv[0]) == 0) prt("Error: 'exit' is not a recognized command. Did you mean 'close'?"); 
    else if (strcmp("wipe", argv[0]) == 0) printf("\033[2J\033[H");
    else if (strcmp("version", argv[0])==0) ver(argc, argv);
    else if (strcmp("makef", argv[0])==0) makef(argc, argv);
    else if (strcmp("ndir", argv[0])==0) ndir(argc, argv);
    else if (strcmp("peek", argv[0])==0) peek(argc, argv);
    else if (strcmp("del", argv[0])==0) del(argc, argv);
    else if (strcmp("goto", argv[0])==0) goto_(argc, argv);
    else if (strcmp("sdir", argv[0])==0) sdir(argc, argv);
    else {
      printf("Sorry, %s is not a command we recognize.\n", argv[0]);
    }
  }
  return 0;
}