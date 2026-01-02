#include "headers.h"

int Is_Valid(char *path)
{
    int len = strlen(path);
    int position = -1;
    for (int i = 0; i < len; i++)
    {
        if (path[i] == '/')
        {
            position++;
        }
        else
        {
            break;
        }
    }
    path = path + position;
    // printf("%s\n",path);
    struct stat path_stat;
    stat(path, &path_stat);
    // printf("%d",S_ISDIR(path_stat.st_mode));
    return S_ISDIR(path_stat.st_mode);
}

int is_permitted(char *path)
{
    struct stat st;
    stat(path, &st);
    return (st.st_mode & S_IRUSR);
}

void hop(int n, char *args[])
{
    if (n == 1)
    {
        chdir(HOME_DIR);
        strcpy(PREV_DIR, CURR_DIR);
        get_pwd(CURR_DIR);
        get_pwd_to_print(DISPLAY_DIR);
        printf("%s\n", CURR_DIR);
    }
    for (int i = 1; i < n; i++)
    {
        int change = go_to_dir(args[i]);
        get_pwd_to_print(DISPLAY_DIR);
        get_pwd(CURR_DIR);
        if (change == 0)
        {
            printf("%s\n", CURR_DIR);
        }
    }
}

int go_to_dir(char *dir)
{
    if (dir == NULL)
    {
        return 1;
    }
    else if (dir[0] == '~')
    {
        if (strcmp(dir, "~") == 0)
        {
            strcpy(PREV_DIR, CURR_DIR);
            chdir(HOME_DIR);
            return 0;
        }
        if (dir[1] == '/')
        {
            dir = dir + 2;
            char *temp_dir = (char *)malloc(MAX_L * sizeof(char));
            strcpy(temp_dir, HOME_DIR);
            strcat(temp_dir, "/");
            strcat(temp_dir, dir);
            // printf("%s\n",temp_dir);
            if (Is_Valid(temp_dir))
            {
                if (is_permitted(temp_dir))
                {
                    strcpy(PREV_DIR, CURR_DIR);
                    chdir(temp_dir);
                    free(temp_dir);
                    return 0;
                }
                else
                {
                    printf("Permission denied!\n");
                    free(temp_dir);
                    return 1;
                }
            }
            else
            {
                printf("The directory name is invalid\n");
                free(temp_dir);
                return 1;
            }
        }
    }
    else if (strcmp(dir, "..") == 0)
    {
        chdir("..");
        strcpy(PREV_DIR, CURR_DIR);
        return 0;
    }
    else if (strcmp(dir, "-") == 0)
    {
        if (PREV_DIR[0] == '\0')
        {
            printf("No previous directory exists!\n");
            return 1;
        }
        chdir(PREV_DIR);
        char *temp = (char *)malloc(MAX_L * sizeof(char));
        strcpy(temp, CURR_DIR);
        strcpy(CURR_DIR, PREV_DIR);
        strcpy(PREV_DIR, temp);
        free(temp);
        return 0;
    }
    else if (dir[0] == '.')
    {
        if (strcmp(dir, ".") == 0)
        {
            return 0;
        }
        if (dir[1] == '.' && dir[2] == '/')
        {
            dir = dir + 3;
            char *temp_curr = (char *)malloc(sizeof(char) * MAX_L);
            strcpy(temp_curr, CURR_DIR);
            char *temp_prev = (char *)malloc(sizeof(char) * MAX_L);
            strcpy(temp_prev, PREV_DIR);
            chdir("..");
            get_pwd(CURR_DIR);
            int change = go_to_dir(dir);
            if (change == 0)
            {
                strcpy(PREV_DIR, temp_curr);
                return 0;
            }
            if (change == 1)
            {
                chdir(temp_curr);
                strcpy(PREV_DIR, temp_prev);
                return 1;
            }
            free(temp_curr);
            free(temp_prev);
        }
        if (dir[1] == '/')
        {
            dir = dir + 2;
            char *temp_curr = (char *)malloc(sizeof(char) * MAX_L);
            strcpy(temp_curr, CURR_DIR);
            char *temp_prev = (char *)malloc(sizeof(char) * MAX_L);
            strcpy(temp_prev, PREV_DIR);
            int change = go_to_dir(dir);
            if (change == 0)
            {
                strcpy(PREV_DIR, temp_curr);
                return 0;
            }
            if (change == 1)
            {
                chdir(temp_curr);
                strcpy(PREV_DIR, temp_prev);
                return 1;
            }
            free(temp_curr);
            free(temp_prev);
        }
    }
    else if (dir[0] == '/')
    {
        if (Is_Valid(dir))
        {
            if (is_permitted(dir))
            {
                strcpy(PREV_DIR, CURR_DIR);
                chdir(dir);
                return 0;
            }
            else
            {
                printf("Permission Denied!\n");
                return 1;
            }
        }
        else
        {
            printf("Directory does not exist!\n");
            return 1;
        }
    }
    else
    {
        char *temp = (char *)malloc(MAX_L * (sizeof(char)));
        strcpy(temp, CURR_DIR);
        strcat(temp, "/");
        strcat(temp, dir);
        // printf("%s\n", temp);
        if (Is_Valid(temp))
        {
            if (is_permitted(temp))
            {
                strcpy(PREV_DIR, CURR_DIR);
                chdir(temp);
                free (temp);
                return 0;
            }
            else
            {
                printf("Permission Denied!\n");
                free (temp);
                return 1;
            }
        }
        else
        {
            printf("Directory does not exist!\n");
            free (temp);
            return 1;
        }
    }
}