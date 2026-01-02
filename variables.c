#include "headers.h"

// variables related to display and hop
char USER_NAME[MAX_L];
char SYS_NAME[MAX_L];
char HOME_DIR[MAX_L];
char CURR_DIR[MAX_L];
char DISPLAY_DIR[MAX_L];
char PREV_DIR[MAX_L];

// variables for history
char HISTORY_FILE[MAX_L];
char BACKGROUND_FILE[MAX_L];

int bgp_ids[100];
char *bgp_names[100];
int bgp_count;
int fgp_id;
int fg_time = 0;
char LAZY_COMMAND[MAX_L];

int exit_bool;

Process *process_list = NULL;
