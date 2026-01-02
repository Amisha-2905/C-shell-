#include "headers.h"

void prefix(char *file, char *prefix_directory, int len)
{
    for (int i = 0; i < len; i++)
    {
        prefix_directory[i] = file[i];
    }
    prefix_directory[len] = '\0';
}

void search(const char *directory, const char *search_file, int file_flag, int dir_flag, int e_flag, int *count, char *e_dir)
{
    DIR *dir;
    struct dirent *entry;
    if (!(dir = opendir(directory)))
    {
        return;
    }
    char *prefix_directory = (char *)malloc(1024 * sizeof(char));
    int len = strlen(search_file);
    while ((entry = readdir(dir)) != NULL)
    {
        prefix(entry->d_name, prefix_directory, len);
        if (entry->d_type == DT_DIR)
        {
            char path[MAX_L];
            strcpy(path, directory);
            strcat(path, "/");
            strcat(path, entry->d_name);

            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            {
                continue;
            }

            if (strcmp(prefix_directory, search_file) == 0 && (dir_flag))
            {
                (*count)++;
                if (*count == 1 && (e_flag))
                {
                    strcpy(e_dir, path);
                }

                printf("\033[34m%s/\033[0m\n", path);
            }

            search(path, search_file, file_flag, dir_flag, e_flag, count, e_dir);
        }
        else
        {
            char filePath[MAX_L];
            strcpy(filePath, directory);
            strcat(filePath, "/");
            strcat(filePath, entry->d_name);

            if (strcmp(prefix_directory, search_file) == 0 && file_flag)
            {
                (*count)++;
                if (*count == 1 && (e_flag))
                {
                    strcpy(e_dir, filePath);
                }
                else
                {
                    printf("\033[32m%s\033[0m\n", filePath);
                }
            }
        }
    }
    closedir(dir);
}

void seek(int n, char *args[])
{
    int f_flag = 0, d_flag = 0, e_flag = 0;
    int file_flag = 1;
    int dir_flag = 1;
    char *search_file = NULL;
    char *target_directory = ".";
    int count = 0;
    char e_dir[MAX_L];
    e_dir[0] = '\0';
    if (n == 0)
    {
        printf("Invalid flags!\n");
        return;
    }
    for (int i = 1; i < n; i++)
    {
        if (args[i][0] == '-')
        {
            for (int j = 1; j < strlen(args[i]); j++)
            {
                if (args[i][j] == 'd')
                {
                    d_flag = 1;
                }
                else if (args[i][j] == 'f')
                {
                    f_flag = 1;
                }
                else if (args[i][j] == 'e')
                {
                    e_flag = 1;
                }
            }
        }
        else
        {
            if (search_file == NULL)
            {
                search_file = args[i];
            }
            else
            {
                target_directory = args[i];
                if (target_directory[0] == '.' && target_directory[1] == '/')
                {
                    target_directory = target_directory + 2;
                }
            }
        }
    }
    if (f_flag == 1 && d_flag == 0)
    {
        dir_flag = 0;
    }
    else if (f_flag == 0 && d_flag == 1)
    {
        file_flag = 0;
    }
    else if (f_flag == 1 && d_flag == 1)
    {
        printf("Invalid Flags!\n");
        return;
    }
    search(target_directory, search_file, file_flag, dir_flag, e_flag, &count, e_dir);
    if (count == 1 && (e_flag == 1))
    {
        struct stat st;
        stat(e_dir, &st);

        if (S_ISDIR(st.st_mode))
        {
            go_to_dir(e_dir);
        }
        else
        {
            printf("\033[32m%s\033[0m\n", e_dir);
            FILE *fp = fopen(e_dir, "r");
            if (fp == NULL)
            {
                printf("Missing permissions for task!\n");
                return;
            }

            char line[256];
            while (fgets(line, sizeof(line), fp))
            {
                printf("%s", line);
            }
            fclose(fp);
        }
    }
    else if (count == 0)
    {
        printf("No match found!\n");
    }

    return;
}
