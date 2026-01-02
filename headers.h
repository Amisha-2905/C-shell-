#ifndef _HEADERS_
#define _HEADERS_

// Header files created for project
#include "variables.h"

// basic header files
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <stdbool.h>

// header files for display.c
#include <pwd.h>
#include <unistd.h>
#include <sys/utsname.h>

// header files for handle_input.c
#include <ctype.h>

// header files for log.c
#include <fcntl.h>

// header files for hop.c
#include <sys/stat.h>

// header files for reveal.c
#include <dirent.h>
#include <grp.h>
#include <time.h>

// header files for systemcalls.c
#include <sys/wait.h>

// header files for iMan.c
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// header files for neonate.c
#include <termios.h>
#include <sys/select.h>

// header files for bgfg.c
#include <signal.h>

// main.c
void Initialisation();

// display.c
void get_username(char *user);
void get_sysname(char *system);
void get_pwd(char *dir);
void get_pwd_to_print(char *dir);
void generate_prompt();
void print_prompt();
void exit_terminal();


// handle_input.c
void input_processing(char *command);
void remove_spaces(char *str);
void modify_function(char *command, int bg);
void function_handle(char *args[], int n, int bg);

// log.c
void make_history_file();
void history_file();
char *last_command();
int count_lines_in_file();
void add_command_to_history(char *command);
void purge();
void logs(int number, char *args[]);
void display_commands();
void execute_n_command(int n);

// hop.c
int Is_Valid(char *path);
int is_permitted(char *path);
void hop(int n, char *args[]);
int go_to_dir(char *dir);

// reveal.c
void reveal(int n, char *args[]);
char *convert_path(char *add);
int compare(const void *a, const void *b);
int is_directory(const char *path);
char *generate_string(char *file_name, int l);
void print_list(char *path, int a, int l);

// proclore.c
void proclore(int number, char *args[]);
void virtual_mem(int pid);
void print_process(int pid);
void rep(char *str, const char *old, const char *new_str);

// seek.c
void prefix(char *file, char *prefix_directory, int len);
void search(const char *directory, const char *search_file, int file_flag, int dir_flag, int e_flag, int *count, char *e_dir);
void seek(int n, char *args[]);

// system_calls.c
void compute_address();
void bg_name_allocation();
void system_calls(int n, char *args[], int bg);
void add_process(const char *command, int pid);
void delete_process(int pid);
Process *find_process(int pid);
void check_bgp();

// iMan.c
void iMan(int n, char *args[]);

// activities.c
int count_processes(Process *head);
Process **make_array_from_list(Process *head, int count);
int compare_processes(const void *a, const void *b);
void activities();

// neonate.c
int is_integer_string(const char *s);
void neonate(int n, char *args[]);
void enable_raw_mode();
void restore_terminal();
int latest_pid();

// pipe_redirect.c
void pipe_handler(char *cmd);
void redirect_handler(char *comm);
void redirect_execute(char **args, char *input_file, char *output_file, int append_mode);

// bgfg.c
void b_f_ground(int n, char *args[]);
void run_process(int bg, int pid, Process *process);

// aliases.c
void read_myshrc();

#endif