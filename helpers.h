#ifndef HELPERS_H
#define HELPERS_H

bool has_flag(int argc, char* argv[], char* flag);
bool check_flags_present(int argc, char* argv[]);
short get_flag_count(int argc, char* argv[]);
bool delete_dir(const char* pathname);
bool write_shortcut(const char* name, const char* dir);

#endif
