#include "headers.h"

void get_username(char *user)
{
    // Gets username and will be called only once to generate the prompt
    struct passwd *temp = getpwuid(getuid());
    if (temp)
    {
        strcpy(user, temp->pw_name);
    }
    else
    {
        perror("Username");
        return;
    }
}

void get_sysname(char *system)
{
    // Gets systemname and will be called only once to generate the prompt
    struct utsname uts;
    if (uname(&uts) == 0)
    {
        strcpy(system, uts.nodename);
    }
    else
    {
        perror("System Name");
        return;
    }
}

void get_pwd(char *dir)
{
    // Gets present working directory
    if (getcwd(dir, MAX_L) == NULL)
    {
        perror("Directory");
        return;
    }
}

void get_pwd_to_print(char *dir)
{
    // Gets present working directory for printing
    char temp[MAX_L], temp2[MAX_L];
    strcpy(temp, HOME_DIR);
    get_pwd(dir);
    char *common = strstr(dir, temp);
    if (common)
    {
        int len = strlen(temp);
        strncpy(temp2, dir + len, sizeof(temp2) - 1);
        temp2[sizeof(temp2) - 1] = '\0';
        strcpy(dir, "~");
        strcat(dir, temp2);
    }
    else
    {
        return;
    }
}

void generate_prompt()
{
    // Prompt is generated here. It is generated only once. After that it is just updated.
    get_username(USER_NAME);
    get_sysname(SYS_NAME);
    get_pwd_to_print(DISPLAY_DIR);
}

void print_prompt()
{
    // This function is used to print promt and is called everytime before getting an input command.
    printf("<\033[32m%s@%s\033[0m:\033[34m%s\033[0m", USER_NAME, SYS_NAME, DISPLAY_DIR);
    if (fg_time > 2)
    {
        printf(" %s : ", LAZY_COMMAND);
        printf("%ds", fg_time);
    }
    printf("> ");
}

void exit_terminal()
{
    exit_bool = 0;
    remove(HISTORY_FILE);
}
