#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <unistd.h>
#include "commands.h"

int main(void) {
  char buffer[256];
  char* argv[64];
  bool should_close = false;

  while (!should_close) {
    int argc = 0;
    char cwd[4096];
    if (getcwd(cwd, sizeof(cwd)) != NULL)
      printf("bcv@%s -> ", cwd);
    else
      printf("bcv@:< -> ");

    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
      break;
    
    char* tok = strtok(buffer, " \t\n");
    while (tok != NULL && argc < 63) {
      argv[argc++] = tok;
      tok = strtok(NULL, " \t\n");
    }

    argv[argc] = NULL;
    if (argc == 0)
      continue;

    // command dispatcher
    size_t cmd_index = 0;
    for (; cmd_index < builtin_commands_length; cmd_index++)
      if (strcmp(argv[0], builtin_commands[cmd_index].name) == 0)
        break;

    if (cmd_index >= builtin_commands_length) {
      printf("Sorry, %s is not a command we recognize.\n", argv[0]);
      continue;
    }

    auto cmd = builtin_commands[cmd_index];

    if (argv[1][0] == '?')
      printf("%s: %s\n", cmd.name, cmd.help);
    else
      cmd.func(argc, argv);
  }

  return 0;
}
