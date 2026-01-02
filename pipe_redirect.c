#include "headers.h"

void pipe_handler(char *cmd)
{
    char *inputs[100];
    char *input;
    int n = 0, p[2], fd_in = 0;
    while (*cmd == ' ')
    {
        cmd++;
    }
    if (*cmd == '|' || cmd[strlen(cmd) - 1] == '|')
    {
        printf("Error: Invalid use of pipe\n");
        return;
    }
    input = strtok(cmd, "|");
    while (input)
    {
        // printf("%s\n",input);
        inputs[n] = input;
        // printf("%s\n",inputs[n]);
        n++;
        input = strtok(NULL, "|");
    }
    inputs[n] = NULL;
    for (int i = 0; i < n; i++)
    {
        pipe(p);
        if (fork() == 0)
        {
            dup2(fd_in, 0);
            if (inputs[i + 1])
            {
                dup2(p[1], 1);
            }
            close(p[0]);
            // printf("%s\n", inputs[i]);
            input_processing(inputs[i]);
            exit(1);
        }
        else
        {
            wait(NULL);
            close(p[1]);
            fd_in = p[0];
        }
    }
}

void redirect_handler(char *comm)
{
    int len = strlen(comm);
    char *input = NULL;
    char *output = NULL;
    char *arg[100];
    int i = 0;
    char *token = strtok(comm, " \t\r\n");
    int append = 0;
    while (token != NULL)
    {
        if (strcmp(token, "<") == 0)
        {
            token = strtok(NULL, " \t\r\n");
            if (token)
            {
                input = strdup(token);
            }
        }
        else if (strcmp(token, ">") == 0)
        {
            append = 0;
            token = strtok(NULL, " \t\r\n");
            if (token)
            {
                output = strdup(token);
            }
        }
        else if (strcmp(token, ">>") == 0)
        {
            append = 1;
            token = strtok(NULL, " \t\r\n");
            if (token)
            {
                output = strdup(token);
            }
        }
        else
        {
            arg[i++] = token;
        }
        token = strtok(NULL, " \t\r\n");
    }
    arg[i] = NULL;
    if (i > 0)
    {
        redirect_execute(arg, input, output, append);
    }
    free(input);
    free(output);
    return;
}

void redirect_execute(char **args, char *input_file, char *output_file, int append_mode)
{
    pid_t pid, wpid;
    int status;
    pid = fork();
    if (pid == 0)
    {
        if (input_file)
        {
            int in = open(input_file, O_RDONLY);
            if (in < 0)
            {
                printf("No such input file found!");
                exit(EXIT_FAILURE);
            }
            dup2(in, STDIN_FILENO);
            close(in);
        }
        if (output_file)
        {
            int out;
            if (append_mode)
            {
                out = open(output_file, O_WRONLY | O_APPEND | O_CREAT, 0644);
            }
            else
            {
                out = open(output_file, O_WRONLY | O_TRUNC | O_CREAT, 0644);
            }
            if (out < 0)
            {
                printf("Error! File can't be opened!\n");
                exit(EXIT_FAILURE);
            }
            dup2(out, STDOUT_FILENO);
            close(out);
        }
        if (execvp(args[0], args) == -1)
        {
            perror("Exec");
        }
        exit(EXIT_FAILURE);
    }
    else if (pid < 0)
    {
        perror("Fork");
        exit (1);
    }
    else
    {
        do
        {
            wpid = waitpid(pid, &status, WUNTRACED);
        } 
        while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}