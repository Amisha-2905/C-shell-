#include "headers.h"

struct termios terminal;

int is_integer_string(const char *s)
{
    if (*s == '\0')
    {
        return 0;
    }
    while (*s)
    {
        if (!isdigit(*s))
        {
            return 0;
        }
        s++;
    }
    return 1;
}

void neonate(int n, char *args[])
{
    if (n != 3 || strcmp(args[1], "-n") != 0 || !is_integer_string(args[2]))
    {
        printf("Invalid command!\n");
        return;
    }
    int t = atoi(args[2]);
    char x;
    enable_raw_mode();
    while (1)
    {
        printf("%d\n", latest_pid());
        fflush(stdout);
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(STDIN_FILENO, &fds);
        struct timeval time;
        time.tv_sec = t;
        time.tv_usec = 0;
        int sel = select(STDIN_FILENO + 1, &fds, NULL, NULL, &time);
        if (sel > 0 && FD_ISSET(STDIN_FILENO, &fds))
        {
            read(STDIN_FILENO, &x, 1);
            if (x == 'x')
            {
                break;
            }
        }
    }
    restore_terminal();
}

void enable_raw_mode()
{

    if (tcgetattr(STDIN_FILENO, &terminal) == -1)
    {
        perror("tcgettattr");
        exit(1);
    }
    atexit(restore_terminal);
    struct termios raw = terminal;
    raw.c_lflag &= ~(ECHO | ICANON);
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1)
    {
        perror("tcsetattr");
        exit(1);
    }
}

void restore_terminal()
{
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &terminal) == -1)
    {
        perror("tcsetattr");
    }
}

int latest_pid()
{
    DIR *dir;
    struct dirent *entry;
    struct stat dir_stat;
    time_t latest_time = 0;
    int latest_pid = -1;
    if ((dir = opendir("/proc")) == NULL)
    {
        perror("OPEN");
        return -1;
    }
    while ((entry = readdir(dir)) != NULL)
    {
        char *process = entry->d_name;
        int pid = atoi(process);
        if (pid > 0)
        {
            char path[256];
            snprintf(path, sizeof(path), "/proc/%d", pid);
            if (stat(path, &dir_stat) == 0)
            {
                if (dir_stat.st_ctime > latest_time)
                {
                    latest_time = dir_stat.st_ctime;
                    latest_pid = pid;
                }
            }
        }
    }
    closedir(dir);
    return latest_pid;
}