#include "headers.h"

void b_f_ground(int n, char *args[])
{
    if (n != 2)
    {
        printf("Invalid Command!\n");
        return;
    }
    int bg;
    if (strcmp(args[0], "fg") == 0)
    {
        bg = 1;
    }
    else if (strcmp(args[0], "bg") == 0)
    {
        bg = 0;
    }
    else
    {
        printf("Invalid Command!\n");
        return;
    }
    int pid = atoi(args[1]);
    Process *process = find_process(pid);
    if (process == NULL)
    {
        printf("Process not found!\n");
        return;
    }
    run_process(bg, pid, process);
}

void run_process(int bg, int pid, Process *process)
{
    if (bg == 1)
    {
        time_t start, end;
        time(&start);
        if (process->state == 1)
        {
            kill(process->pid, SIGCONT);
            process->state = 0;
        }
        int status;
        while (waitpid(process->pid, &status, WNOHANG | WUNTRACED) == 0)
        {
        }
        time(&end);
        fg_time = (int)(end - start);
        if (fg_time > 2)
        {
            strcpy(LAZY_COMMAND, process->command);
        }
    }
    else
    {
        if (process->state == 1)
        {
            kill(process->pid, SIGCONT);
            process->state = 0;
        }
    }
}
