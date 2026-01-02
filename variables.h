#ifndef _VARIABLES_
#define _VARIABLES_

#include <stdbool.h>

#define MAX_L 1024
#define HOST "man.he.net"

typedef struct Process
{
    char command[MAX_L];
    int pid;
    bool state;
    struct Process *next;
} Process;

extern Process *process_list;

// variables related to display and hop
extern char USER_NAME[];
extern char SYS_NAME[];
extern char CURR_DIR[];
extern char HOME_DIR[];
extern char DISPLAY_DIR[];
extern char PREV_DIR[];

// variables related to history
#define MAX_COMMANDS 15
extern char HISTORY_FILE[];
extern char BACKGROUND_FILE[];

// variables related to system calls
extern int bgp_ids[100];
extern char *bgp_names[100];
extern int bgp_count;
extern int fgp_id;
extern int fg_time;
extern char LAZY_COMMAND[];

extern int exit_bool;

#endif