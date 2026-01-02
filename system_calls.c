#include "headers.h"

void compute_address()
{
    snprintf(BACKGROUND_FILE, sizeof(char) * MAX_L, "%s%s", HOME_DIR, "/background.txt");
}

void bg_name_allocation()
{
    for (int i = 0; i < 100; i++)
    {
        bgp_names[i] = (char *)malloc(100 * sizeof(char));
    }
}

void add_process(const char *command, int pid)
{
    Process *new_process = (Process *)malloc(sizeof(Process));
    strcpy(new_process->command, command);
    new_process->pid = pid;
    new_process->state = true;
    new_process->next = process_list;
    process_list = new_process;
    return;
}

void delete_process(int pid)
{
    Process *current = process_list;
    Process *previous = NULL;
    while (current != NULL)
    {
        if (current->pid == pid)
        {
            if (previous)
            {
                previous->next = current->next;
            }
            else
            {
                process_list = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void stopped_process(int pid)
{
    Process *current = process_list;
    while (current != NULL)
    {
        if (current->pid == pid)
        {
            current->state = false;
            return;
        }
        current = current->next;
    }
}

Process *find_process(int pid)
{
    Process *current = process_list;
    while (current != NULL)
    {
        if (current->pid == pid)
        {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void system_calls(int n, char *args[], int bg)
{
    char *command = (char *)malloc(sizeof(char *) * MAX_L);
    strcpy(command, args[0]);
    time_t start, end;
    time(&start);
    int pid = fork();
    if (pid < 0)
    {
        perror("FORK");
        exit(1);
    }
    if (pid == 0)
    {
        if (bg)
        {
            int fd = open(BACKGROUND_FILE, O_WRONLY | O_CREAT | O_APPEND);
            dup2(fd, STDOUT_FILENO);
            dup2(fd, STDERR_FILENO);
            close(fd);
        }
        if (execvp(command, args) == -1)
        {
            printf("ERROR: '%s' is not a valid command!\n", command);
            exit(1);
        }
    }
    else
    {
        add_process(command, pid);
        if (bg)
        {
            printf("[%d]\n", pid);
            bgp_ids[bgp_count] = pid;
            strcpy(bgp_names[bgp_count], command);
            bgp_count++;
        }
        else
        {
            fgp_id = pid;
            int status;
            waitpid(pid, &status, WUNTRACED);
            if (WIFSTOPPED(status))
            {
                add_process(args[0], pid);
                stopped_process(pid);
            }
            fgp_id = -1;
            delete_process(pid);
            time(&end);
            fg_time = (int)(end - start);
            if (fg_time > 2)
            {
                strcpy(LAZY_COMMAND, command);
            }
        }
    }
}

void check_bgp()
{
    char buffer[MAX_L];
    FILE *fd = fopen(BACKGROUND_FILE, "r");
    if (fd)
    {
        while (fgets(buffer, sizeof(buffer), fd))
        {
            printf("%s", buffer);
        }
        fclose(fd);
    }
    remove(BACKGROUND_FILE);
    for (int i = 0; i < bgp_count; i++)
    {
        int status;
        pid_t result = waitpid(bgp_ids[i], &status, WNOHANG);

        if (result != 0)
        {
            if (WIFEXITED(status))
            {
                printf("%s exited normally (%d)\n", bgp_names[i], bgp_ids[i]);
                delete_process(bgp_ids[i]);
            }
            else if (WIFSIGNALED(status))
            {
                printf("%s exited abnormally (%d)\n", bgp_names[i], bgp_ids[i]);
                stopped_process(bgp_ids[i]);
            }
            for (int j = i; j < bgp_count - 1; j++)
            {
                bgp_ids[j] = bgp_ids[j + 1];
                strcpy(bgp_names[j], bgp_names[j + 1]);
            }
            bgp_count--;
            i--;
        }
    }
    Process *current = process_list;

    while (current != NULL)
    {
        int status;
        pid_t result = waitpid(current->pid, &status, WNOHANG);

        if (result != 0)
        {
            if (WIFEXITED(status))
            {
                printf("'%s' exited normally (%d) \n", current->command, current->pid);
                delete_process(current->pid);
            }
            else if (WIFSIGNALED(status))
            {
                printf("'%s' exited abnormally (%d)\n", current->command, current->pid);
                stopped_process(current->pid);
            }
        }
        current = current->next;
    }
}