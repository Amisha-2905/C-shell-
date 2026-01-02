#include "headers.h"

void input_processing(char *command)
{
    // printf("%s\n",command);
    int len = strlen(command);
    for (int i = 0; i < len; i++)
    {
        if (isalnum(command[i]))
        {
            break;
        }
        if (i == len - 1)
        {
            // printf("Empty string\n");
            return;
        }
    }
    // printf("%s\n",command);
    char *temp1 = (char *)malloc((strlen(command)+1) * sizeof(char));
    strcpy(temp1, command);
        // printf("funct : %s\n",temp1);
    char *token = strtok(temp1, ";&");
    int i = 0;
    int dummy = 1;
    while (token)
    {
        char *funct = token;
        // printf("funct : %s\n",token);
        int background = 0;
        i = i + strlen(token);
        if (i < len && dummy == 0)
        {
            i++;
        }
        if (command[i] == '&')
        {
            background = 1;
        }
        // printf("funct : %s\n",funct);
        remove_spaces(funct);
        // printf("funct = %s\n",funct);
        modify_function(funct, background);
        token = strtok(NULL, ";&");
        dummy = 0;
    }
    free(temp1);
}

void remove_spaces(char *str)
{
    for (int i = 0; i < strlen(str); i++)
    {
        if (isalnum(str[i]))
        {
            break;
        }
        if (i == strlen(str) - 1)
        {
            // printf("Empty string\n");
            return;
        }
    }
    if (str == NULL || *str == '\0')
    {
        return;
    }
    char *start = str;
    char *end = str + strlen(str) - 1;
    while (isspace((unsigned char)*start))
    {
        start++;
    }
    while (end > start && isspace((unsigned char)*end))
    {
        end--;
    }
    *(end + 1) = '\0';
    sprintf(str, "%s", start);
}

void modify_function(char *command, int bg)
{
    for (int i = 0; i < strlen(command); i++)
    {
        if (isalnum(command[i]))
        {
            break;
        }
        if (i == strlen(command) - 1)
        {
            // printf("Empty string\n");
            return;
        }
    }
    if (strchr(command, '|'))
    {
        // printf("%s\n",command);
        pipe_handler(command);
        return;
    }
    if (strchr(command, '<') || strchr(command, '>') || strchr(command, '|'))
    {
        redirect_handler(command);
        return;
    }
    int len = strlen(command);
    char *temp = (char *)malloc(sizeof(char) * len);
    strcpy(temp, command);
    char *args[10];
    char *token;
    char *saveptr;
    int number = 0;
    token = strtok_r(temp, " \t", &saveptr);
    while (token)
    {
        args[number] = token;
        number++;
        temp = NULL;
        token = strtok_r(NULL, " \t", &saveptr);
    }
    args[number] = NULL;
    function_handle(args, number, bg);
    free(temp);
}

void function_handle(char *args[], int n, int bg)
{
    char *function_name = args[0];
    if (strcmp(function_name, "log") == 0)
    {
        logs(n, args);
    }
    else if (strcmp(function_name, "hop") == 0)
    {
        hop(n, args);
    }
    else if (strcmp(function_name, "reveal") == 0)
    {
        reveal(n, args);
    }
    else if (strcmp(function_name, "proclore") == 0)
    {
        proclore(n, args);
    }
    else if (strcmp(function_name, "seek") == 0)
    {
        seek(n, args);
    }
    else if (strcmp(function_name, "iMan") == 0)
    {
        iMan(n, args);
    }
    else if (strcmp(function_name, "activities") == 0)
    {
        activities();
    }
    else if (strcmp(function_name, "neonate") == 0)
    {
        neonate(n, args);
    }
    else if (strcmp(function_name, "bg") == 0)
    {
        b_f_ground(n, args);
    }
    else if (strcmp(function_name, "fg") == 0)
    {
        b_f_ground(n, args);
    }
    else if (strcmp(function_name, "exit") == 0)
    {
        exit_terminal();
    }
    else
    {
        // printf("%d\n",bg);
        system_calls(n, args, bg);
    }
}