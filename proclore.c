#include "headers.h"

void proclore(int number, char *args[])
{
    int pid;
    if (number == 1)
    {
        pid = getpid();
    }
    else
    {
        pid = atoi(args[1]);
    }
    // printf("%d\n",pid);
    print_process(pid);
}

void virtual_mem(int pid)
{
    char path[1024];
    char buf[4096];
    FILE *fd;

    sprintf(path, "/proc/%d/status", pid);
    fd = fopen(path, "r");
    if (!fd)
    {
        printf("Failed to open process status\n");
        return;
    }
    long int vm_kb = 0;
    while (fgets(buf, sizeof(buf), fd))
    {
        if (sscanf(buf, "VmSize: %ld kB", &vm_kb) == 1)
        {
            break;
        }
    }
    fclose(fd);
    long int vm_bytes = vm_kb * 1024;
    printf("Virtual Memory: %ld bytes\n", vm_bytes);
}

void print_process(int pid)
{
    char path[4096];
    FILE *file;
    sprintf(path, "/proc/%d/stat", pid);
    file = fopen(path, "r");
    if (file == NULL)
    {
        printf("Fail\n");
        return;
    }
    char buffer[1024];
    if (!fgets(buffer, sizeof(buffer), file))
    {
        printf("Fail\n");
        fclose(file);
        return;
    }
    fclose(file);
    int proc_pid, proc_ppid, proc_pgrp, proc_session, proc_tty_nr, proc_tpgid;
    char proc_comm[MAX_L], proc_state;
    long int proc_vsize;
    sscanf(buffer, "%d (%[^)]) %c %d %d %d %d %d %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %ld", &proc_pid, proc_comm, &proc_state, &proc_ppid, &proc_pgrp, &proc_session, &proc_tty_nr, &proc_tpgid, &proc_vsize);
    sprintf(path, "/proc/%d/cmdline", pid);
    // printf("PID: %d\n", proc_pid);
    char *foreground_background = "";
    if (proc_tpgid == proc_pgrp)
    {
        foreground_background = "+";
    }
    printf("PID: %d\n", proc_pid);
    printf("Status: %c%s\n", proc_state, foreground_background);
    printf("Process Group: %d\n", proc_pgrp);
    virtual_mem(pid);
    sprintf(path, "/proc/%d/exe", pid);
    ssize_t len = readlink(path, buffer, sizeof(buffer) - 1);
    if (len == -1)
    {
        printf("Failed to get executable path\n");
        return;
    }
    buffer[len] = '\0';
    rep(buffer, HOME_DIR, "~");
    printf("Executable Path: %s\n", buffer);
}

void rep(char *str, const char *old, const char *new_str)
{
    char *pos, temp[1000];
    int index = 0;
    int old_len = strlen(old);

    while ((pos = strstr(str, old)) != NULL)
    {
        strcpy(temp, str);
        index = pos - str;
        str[index] = '\0';
        strcat(str, new_str);
        strcat(str, temp + index + old_len);
    }
}