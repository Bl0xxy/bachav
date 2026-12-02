#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string.h>
#include <dirent.h>
#include <stdbool.h>
// helpers
bool HASFLAG(int argc, char* argv[], char* flag) {
  for (int i = 0; i < argc; i++) {
    if (strcmp(flag, argv[i]) == 0) return true;
  } return false;
}

/*bool HASPARAM(int argc, char* argv[], char* param) {
  char* current;
  int count = 0;

  for (int i = 0; i < argc; i++) {
    current = argv[i];
    if (current[0] == '!'))
  }
}*/

bool makef(int argc, char* argv[]) {
  if (argc != 2) {
    printf("Error: Expected 1 parameter, got %d\n", argc - 1);
    return false;
  }
  FILE*file = fopen(argv[1], "w");
  if (file == NULL) {
    printf("Unknown error creating file\n");
    return false;
  } else {
    fclose(file);
    printf("Successfully created '%s'\n", argv[1]);
    return true;
  }
  return false;
}

bool showdir(int argc, char* argv[]) {
  char cwd[512];
  if (getcwd(cwd, sizeof(cwd)) != NULL) {
    printf("Currenct directory: %s\n", cwd);
    return true;
  } else {
    printf("Error: Could not retrieve current working directory\n");
    return false;
  }
}

bool ndir(int argc, char* argv[]) {
  if (argc != 2) {
    printf("Error: Expected 1 parameter, got %d\n", argc - 1);
    return false;
  }
  int result = mkdir(argv[1], 0755);
  if (result != 0) { printf("Error: Could not create specified directory\n"); return false ;} 
  else { printf("Sucessfully created directory '%s'\n", argv[1]); return true;  }
}

bool del(int argc, char* argv[]) {
  if (argc != 2) {
    printf("Error: Expected 1 parameter, got %d\n", argc - 1);
    return false;
  }
  char* flag = NULL;
  char* toDEL = NULL;
  /*int check = CHECKFLAGS(argc, argv);
  if (check == -1) toDEL = argv[1];
  else flag = argv[FLAGPOS(argc, argv)];*/
  /* if (strcmp(flag, "+d") == 0 || strcmp(flag, "+dir") == 0) { 
    //  int result = rmdir(toDEL);
    //  if (result == 1) {
    //    printf("Error: Could not delete directory '%s' because it is not empty\n", toDEL);
    //  }
      /*  DIR*dir = opendir(toDEL);
      if (!dir) {
        printf("Error: Could not delete directory '%s' because it does not exist\n");
	   break;
      }
    */
    // }
  if (flag == NULL) {
    if(remove(toDEL) != 0 ) {
      printf("Error: could not delete specified file\n");
      return false;
    } else return true;
  }
}

bool peek(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Error: Expected 1 parameter, got %d\n", argc - 1);
    return false;
  }
  bool flag = HASFLAG(argc,argv,"+long");
  DIR *dir = HASFLAG(argc,argv,"+long") ? opendir(argv[2]) : opendir(argv[1]);
  if (!dir) {
    printf("Error: could not peek inside '%s'\n", argv[1]);
    return false;
  }
   if (flag) printf("Showing contents of '%s'\n", argv[2]);
   else printf("Showing contents of '%s'\n", argv[1]);
  struct dirent *entry;
  int i = 0;
  if (flag) {
    while ((entry = readdir(dir)) != NULL) {
      if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
      printf("%s\n", entry->d_name);
    } 
    return true;
  } else {
    while ((entry = readdir(dir)) != NULL) {
      if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
      printf(" %s", entry->d_name);
      i++;
      if (i % 6 != 0) {
        printf("  ");
      }
      else printf("\n");
    }
    printf("\n");
    closedir(dir);
    return true;
  }
  closedir(dir);
}
bool goto_(int argc, char* argv[]) {
  if (argc != 2) {
    printf("Error: Expected 1 parameter, got %d\n", argc - 1);
    return false;
  }
  if (chdir(argv[1]) != 0) {
    printf("Error: could not go to directory %s", argv[1]);
    return false;
  }
  return true;
}

bool sdir(int argc, char* argv[]) {
  if (argc != 2) {
    printf("Error: Expected 1 parameter, got %d\n", argc - 1);
    return false;
  }
  if (!ndir(argc, argv)) {
    printf("Something went wrong while making the new directory.\n");
    return false;
  }
  if (!goto_(argc, argv)) {
    printf("Something went wrong while trying to access the new directory.\n");
    return false;
  }
}