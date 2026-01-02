#include "headers.h"

void Initialisation()
{
    // This is the initialisation command. Here all the necessary values are initialised and global variables are set.
    get_pwd(HOME_DIR);
    generate_prompt();
    get_pwd(CURR_DIR);
    PREV_DIR[0] = '\0';
    exit_bool = 1;
    make_history_file();
    bg_name_allocation();
    compute_address();
    system("clear");
}

int main()
{
    Initialisation();
    while (1)
    {
        print_prompt();
        fg_time = 0;
        char command[MAX_L];
        fgets(command, sizeof(command), stdin);
        int len = strlen(command);
        if (len > 0)
        {
            command[len - 1] = '\0';
        }
        check_bgp();
        add_command_to_history(command);
        input_processing(command);
        if (exit_bool == 0)
        {
            system("clear");
            break;
        }
    }
    return 0;
}