#include "headers.h"

void make_history_file()
{
    snprintf(HISTORY_FILE, sizeof(char) * MAX_L, "%s%s", HOME_DIR, "/history.txt");
    history_file();
    purge();
}

void history_file()
{
    FILE *file = fopen(HISTORY_FILE, "r");

    if (file == NULL)
    {
        file = fopen(HISTORY_FILE, "w");

        if (file == NULL)
        {
            printf("Error creating the file.\n");
        }
        fclose(file);
    }
    else
    {
        fclose(file);
    }
}

char *last_command()
{
    history_file();
    char *last = (char *)malloc(sizeof(char) * 1024);
    FILE *file = fopen(HISTORY_FILE, "r");
    if (file == NULL)
    {
        perror("fopen");
        free(last);
        return NULL;
    }
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL)
    {
        strcpy(last, buffer);
    }
    fclose(file);
    return last;
}

int count_lines_in_file()
{
    int fd = open(HISTORY_FILE, O_RDONLY);
    if (fd == -1)
    {
        perror("Error opening file\n");
        return -1;
    }
    int num_lines = 0;
    char buffer[1024];
    int bytes_read;
    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0)
    {
        for (int i = 0; i < bytes_read; i++)
        {
            if (buffer[i] == '\n')
            {
                num_lines++;
            }
        }
    }
    if (bytes_read == -1)
    {
        perror("Error reading file\n");
        close(fd);
        return -1;
    }
    close(fd);
    return num_lines;
}

void add_command_to_history(char *command)
{
    if (strstr(command, "log"))
    {
        return;
    }
    history_file();
    char *last = last_command();
    if (last != NULL)
    {
        int len = strlen(last);
        if (len > 0 && last[len - 1] == '\n')
        {
            last[len - 1] = '\0';
        }
        if (strcmp(last, command) == 0)
        {
            free(last);
            // printf("Command already exists!\n");
            return;
        }
    }
    int num_lines = count_lines_in_file();
    char temp[MAX_L];
    snprintf(temp, sizeof(temp), "%s%s", HOME_DIR, "/temp.txt");
    // printf("%s\n",temp);
    if (num_lines >= MAX_COMMANDS)
    {
        FILE *hist = fopen(HISTORY_FILE, "r");
        FILE *temp_file = fopen(temp, "w");
        if (hist == NULL || temp_file == NULL)
        {
            printf("Error opening files\n");
            free (last);
            return;
        }
        int x;
        int dummy = 0;
        while ((x = fgetc(hist)) != EOF)
        {
            if (!dummy)
            {
                if (x == '\n')
                {
                    dummy = 1;
                }
            }
            else
            {
                fputc(x, temp_file);
            }
        }

        fclose(hist);
        fclose(temp_file);
        remove(HISTORY_FILE);
        rename(temp, HISTORY_FILE);
    }
    FILE *fp;
    fp = fopen(HISTORY_FILE, "a");
    if (fp == NULL)
    {
        perror("fopen");
        free (last);
        return;
    }
    fprintf(fp, "%s\n", command);
    fclose(fp);
    free (last);
}

void purge()
{
    int fd = open(HISTORY_FILE, O_TRUNC | O_RDWR, 0644);
    if (fd == -1)
    {
        perror("open");
        return;
    }
    close(fd);
}

void logs(int number, char *args[])
{
    if (number == 1)
    {
        history_file();
        display_commands();
    }
    else if (strcmp(args[1], "purge") == 0)
    {
        purge();
    }
    else if (strcmp(args[1], "execute") == 0)
    {
        int n = atoi(args[2]);
        execute_n_command(n);
    }
}

void display_commands()
{
    FILE *file = fopen(HISTORY_FILE, "r");
    if (file == NULL)
    {
        printf("ERROR opening file!\n");
        return;
    }
    char buffer[MAX_L];
    while (fgets(buffer, sizeof(buffer), file))
    {
        printf("%s", buffer);
    }
    fclose(file);
    return;
}

void execute_n_command(int n)
{
    int count = count_lines_in_file();
    FILE *file = fopen(HISTORY_FILE, "r");
    if (file == NULL)
    {
        printf("ERROR opening the file!\n");
        return;
    }
    if (n > count)
    {
        printf("Invalid line number.\n");
        fclose(file);
        return;
    }
    int line = count - n + 1;
    fseek(file, 0, SEEK_SET);
    char *command = (char *)malloc(sizeof(char) * MAX_L);
    char c;
    for (int i = 1; i < line; i++)
    {
        while (c = fgetc(file) != '\n')
            ;
    }
    fgets(command, MAX_L, file);
    fclose(file);
    input_processing(command);
    free (command);
}